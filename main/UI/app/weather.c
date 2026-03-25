#include "esp_http_client.h"
#include "weather.h"
#include <string.h>
#include "cJSON.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "wifi_manager.h"
#include "lvgl.h"
#include "esp_spiffs.h"
#include "rtos_tasks.h"
#include <ctype.h>

#define TAG "WEATHER"

#define WEATHER_BUFF_LEN 1024

/*
 * 模块主流程
 * 1) 通过 IP 定位接口拿到城市名（city_name）和坐标（city_coord）
 * 2) 先按城市名请求天气
 * 3) 如果城市查询失败，再按坐标重试一次
 * 4) 解析 3 天天气并更新 LVGL 页面
 */

// 私钥
#define WEATHER_PRIVATE_KEY "SJpDz67HzK0tUGuY9" // 这里注意，要改成自己的私钥

// http接收到的数据
static uint8_t weather_data_buff[WEATHER_BUFF_LEN];

// http接收到的数据长度
static int weather_data_size = 0;

// 地理位置城市
static char city_name[48];
// 位置坐标（用于城市查询失败后的兜底）
static char city_coord[32];
static bool city_coord_valid = false;

extern lv_ui guider_ui;

/* =============================================== HTTP ==================================================== */

/**
 * @description: http事件回调函数，处理HTTP请求的事件
 * @param {esp_http_client_event_t} *evt
 * @return {*}
 */
static esp_err_t _weather_http_event_handler(esp_http_client_event_t *evt)
{
    switch (evt->event_id)
    {
    case HTTP_EVENT_ERROR:
        ESP_LOGD(TAG, "HTTP_EVENT_ERROR");
        break;
    case HTTP_EVENT_ON_CONNECTED:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_CONNECTED");
        break;
    case HTTP_EVENT_HEADER_SENT:
        ESP_LOGD(TAG, "HTTP_EVENT_HEADER_SENT");
        break;
    case HTTP_EVENT_ON_HEADER:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_HEADER, key=%s, value=%s", evt->header_key, evt->header_value);
        break;
    case HTTP_EVENT_ON_DATA:
    {
        ESP_LOGI(TAG, "HTTP_EVENT_ON_DATA, len=%d", evt->data_len);
        int copy_len = 0;
        // HTTP_BODY 可能被分片回调多次，这里做“分片拼包”。
        // weather_data_size 记录当前已累计长度，weather_data_buff 保存完整响应。
        // 同时做边界保护，避免数组越界。
        if (evt->data_len > WEATHER_BUFF_LEN - weather_data_size)
        {
            copy_len = WEATHER_BUFF_LEN - weather_data_size;
        }
        else
        {
            copy_len = evt->data_len;
        }
        memcpy(&weather_data_buff[weather_data_size], evt->data, copy_len);
        weather_data_size += copy_len;
        break;
    }
    case HTTP_EVENT_ON_FINISH:
        ESP_LOGD(TAG, "HTTP_EVENT_ON_FINISH");
        break;
    case HTTP_EVENT_DISCONNECTED:
        ESP_LOGI(TAG, "HTTP_EVENT_DISCONNECTED");
        break;
    case HTTP_EVENT_REDIRECT:
        ESP_LOGD(TAG, "HTTP_EVENT_REDIRECT");
        break;
    default:
        break;
    }
    return ESP_OK;
}

/**
 * @brief 去掉城市名末尾的“市”后缀（若存在）。
 * @param city 城市字符串（UTF-8，可原地修改）。
 */
static void trim_city_suffix(char *city)
{
    size_t n = strlen(city);
    // 中文“市”在 UTF-8 下占 3 字节，这里只去掉末尾的“市”，提高城市匹配率。
    if (n >= 3 && strcmp(&city[n - 3], "市") == 0)
    {
        city[n - 3] = '\0';
    }
}

/**
 * @brief 对查询参数做 URL 编码，避免中文或特殊字符导致 HTTP 参数解析失败。
 * @param src 原始字符串。
 * @param dst 编码后输出缓冲区。
 * @param dst_len 输出缓冲区长度。
 * @return 实际写入的字符长度（不含结尾 '\0'）。
 */
static size_t url_encode(const char *src, char *dst, size_t dst_len)
{
    static const char *hex = "0123456789ABCDEF";
    size_t di = 0;

    if (dst_len == 0)
    {
        return 0;
    }

    // 天气接口 URL 参数需要编码：ASCII 保留，中文等字符转 %XX。
    for (size_t i = 0; src[i] != '\0'; ++i)
    {
        unsigned char c = (unsigned char)src[i];
        bool unreserved = (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~');
        if (unreserved)
        {
            if (di + 1 >= dst_len)
                break;
            dst[di++] = (char)c;
        }
        else
        {
            if (di + 3 >= dst_len)
                break;
            dst[di++] = '%';
            dst[di++] = hex[(c >> 4) & 0x0F];
            dst[di++] = hex[c & 0x0F];
        }
    }

    dst[di] = '\0';
    return di;
}

/** 解析返回的JSON格式天气信息
 * @param weather_data
 * @return 错误
 */
static esp_err_t pasre_weather(char *weather_data)
{
    weather_data_pkt_t data[3] = {0};
    char city[48] = {0};
    int parsed_days = 0;
    cJSON *wt_js = cJSON_Parse(weather_data);
    if (!wt_js)
    {
        ESP_LOGI(TAG, "Invaild weather json");
        return ESP_FAIL;
    }
    // 心知天气在异常时常返回：{"status":"...", "status_code":"..."}
    // 这时没有 results，必须当作失败处理。
    cJSON *status_js = cJSON_GetObjectItem(wt_js, "status");
    if (cJSON_IsString(status_js))
    {
        cJSON *status_code_js = cJSON_GetObjectItem(wt_js, "status_code");
        ESP_LOGW(TAG, "weather api status=%s, code=%s",
                 cJSON_GetStringValue(status_js),
                 cJSON_IsString(status_code_js) ? cJSON_GetStringValue(status_code_js) : "N/A");
        cJSON_Delete(wt_js);
        return ESP_FAIL;
    }

    cJSON *result_js = cJSON_GetObjectItem(wt_js, "results");
    if (!cJSON_IsArray(result_js))
    {
        ESP_LOGI(TAG, "Invaild weather results");
        cJSON_Delete(wt_js);
        return ESP_FAIL;
    }

    cJSON *result_child_js = cJSON_GetArrayItem(result_js, 0);
    if (!cJSON_IsObject(result_child_js))
    {
        ESP_LOGI(TAG, "Invaild weather results[0]");
        cJSON_Delete(wt_js);
        return ESP_FAIL;
    }

    cJSON *location_js = cJSON_GetObjectItem(result_child_js, "location");
    cJSON *name_js = cJSON_GetObjectItem(location_js, "name");
    if (cJSON_IsString(name_js) && cJSON_GetStringValue(name_js) != NULL)
    {
        snprintf(city, sizeof(city), "%s", cJSON_GetStringValue(name_js));
    }
    else
    {
        ESP_LOGI(TAG, "Invaild weather location/name");
        cJSON_Delete(wt_js);
        return ESP_FAIL;
    }

    cJSON *daily_js = cJSON_GetObjectItem(result_child_js, "daily");
    if (cJSON_IsArray(daily_js))
    {
        cJSON *daily_child_js = NULL;
        // 只取前三天，和页面 3 个天气卡片一一对应。
        cJSON_ArrayForEach(daily_child_js, daily_js)
        {
            cJSON *high_js = cJSON_GetObjectItem(daily_child_js, "high");
            cJSON *low_js = cJSON_GetObjectItem(daily_child_js, "low");
            cJSON *code_js = cJSON_GetObjectItem(daily_child_js, "code_day");
            if (parsed_days >= 3)
            {
                break;
            }

            if (!cJSON_IsString(high_js) || !cJSON_IsString(low_js) || !cJSON_IsString(code_js) ||
                cJSON_GetStringValue(high_js) == NULL || cJSON_GetStringValue(low_js) == NULL || cJSON_GetStringValue(code_js) == NULL)
            {
                ESP_LOGW(TAG, "daily[%d] has invalid field", parsed_days);
                continue;
            }

            sscanf(cJSON_GetStringValue(high_js), "%d", &data[parsed_days].high_temp);
            sscanf(cJSON_GetStringValue(low_js), "%d", &data[parsed_days].low_temp);
            snprintf(data[parsed_days].code, sizeof(data[parsed_days].code), "%s", cJSON_GetStringValue(code_js));
            ESP_LOGI(TAG, "day[%d]->high temp:%d,low temp:%d,day_code:%s", parsed_days, data[parsed_days].high_temp, data[parsed_days].low_temp, data[parsed_days].code);
            parsed_days++;
        }
    }

    if (parsed_days < 3)
    {
        ESP_LOGW(TAG, "daily data too short: %d", parsed_days);
        cJSON_Delete(wt_js);
        return ESP_FAIL;
    }

    // 该函数运行在任务上下文，更新 LVGL 前必须拿互斥锁，避免和 GUI 线程冲突。
    if (lvgl_mux && pdTRUE == xSemaphoreTake(lvgl_mux, pdMS_TO_TICKS(500)))
    {
        char img_path[32];
        set_weather_city(&guider_ui, city);

        snprintf(img_path, sizeof(img_path), "/img/%s@1x.png", data[0].code);
        set_today_img(&guider_ui, img_path, data[0].low_temp, data[0].high_temp);

        snprintf(img_path, sizeof(img_path), "/img/%s@1x.png", data[1].code);
        set_tomorrow_img(&guider_ui, img_path, data[1].low_temp, data[1].high_temp);

        snprintf(img_path, sizeof(img_path), "/img/%s@1x.png", data[2].code);
        set_after_img(&guider_ui, img_path, data[2].low_temp, data[2].high_temp);
        xSemaphoreGive(lvgl_mux);
    }

    cJSON_Delete(wt_js);
    return ESP_OK;
}

/** 发起获取天气信息的HTTP请求
 * @param weather_data http响应的天气信息数据（JSON格式）
 * @return 错误
 */
static esp_err_t weather_http_connect(void)
{
    // 主路径：按城市名查天气（符合“先定位城市，再查天气”的业务要求）。
    char city_encoded[128] = {0};
    url_encode(city_name, city_encoded, sizeof(city_encoded));

    static char url[256];
    snprintf(url, sizeof(url),
             "http://api.seniverse.com/v3/weather/daily.json?key=%s&location=%s&language=zh-Hans&unit=c&start=0&days=3",
             WEATHER_PRIVATE_KEY, city_encoded);
    esp_http_client_config_t config =
        {
            .url = url,
            .event_handler = _weather_http_event_handler};
    esp_http_client_handle_t client = esp_http_client_init(&config);
    memset(weather_data_buff, 0, WEATHER_BUFF_LEN);
    weather_data_size = 0;
    // 此函数将完成一个完整HTTP请求才返回
    esp_err_t err = esp_http_client_perform(client);
    // 释放掉HTTP资源
    esp_http_client_cleanup(client);
    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "weather http by city failed: %s", esp_err_to_name(err));
        return err;
    }
    if (weather_data_size <= 0)
    {
        ESP_LOGW(TAG, "weather response empty (city)");
        return ESP_FAIL;
    }
    // 返回后解析天气信息
    return pasre_weather((char *)weather_data_buff);
}

/**
 * @brief 按坐标请求天气（城市名请求失败时的兜底路径）。
 * @return ESP_OK 表示请求和解析都成功，其它为失败。
 */
static esp_err_t weather_http_connect_by_coord(void)
{
    // 兜底路径：城市名查不到时，按经纬度查天气，提升成功率。
    static char url[256];
    snprintf(url, sizeof(url),
             "http://api.seniverse.com/v3/weather/daily.json?key=%s&location=%s&language=zh-Hans&unit=c&start=0&days=3",
             WEATHER_PRIVATE_KEY, city_coord);
    esp_http_client_config_t config = {
        .url = url,
        .event_handler = _weather_http_event_handler};
    esp_http_client_handle_t client = esp_http_client_init(&config);
    memset(weather_data_buff, 0, WEATHER_BUFF_LEN);
    weather_data_size = 0;
    esp_err_t err = esp_http_client_perform(client);
    esp_http_client_cleanup(client);
    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "weather http by coord failed: %s", esp_err_to_name(err));
        return err;
    }
    if (weather_data_size <= 0)
    {
        ESP_LOGW(TAG, "weather response empty (coord)");
        return ESP_FAIL;
    }
    return pasre_weather((char *)weather_data_buff);
}

/** 解析位置JSON数据
 * @param location_data http响应的地理位置数据（JSON）格式
 * @return 错误
 */
static esp_err_t pasre_location(char *location_data)
{
    cJSON *location_js = cJSON_Parse(location_data);
    if (!location_js)
    {
        ESP_LOGI(TAG, "Invaild location json");
        return ESP_FAIL;
    }
    cJSON *city_js = cJSON_GetObjectItem(location_js, "city");
    cJSON *region_js = cJSON_GetObjectItem(location_js, "regionName");
    cJSON *lat_js = cJSON_GetObjectItem(location_js, "lat");
    cJSON *lon_js = cJSON_GetObjectItem(location_js, "lon");

    const char *city_raw = cJSON_IsString(city_js) ? cJSON_GetStringValue(city_js) : NULL;
    const char *region_raw = cJSON_IsString(region_js) ? cJSON_GetStringValue(region_js) : NULL;

    // 优先 city，其次 regionName，避免 city 为空导致后续天气查询失败。
    if (city_raw && city_raw[0] != '\0')
    {
        snprintf(city_name, sizeof(city_name), "%s", city_raw);
    }
    else if (region_raw && region_raw[0] != '\0')
    {
        snprintf(city_name, sizeof(city_name), "%s", region_raw);
    }
    else
    {
        ESP_LOGI(TAG, "Invaild location city");
        cJSON_Delete(location_js);
        return ESP_FAIL;
    }

    trim_city_suffix(city_name);

    // 保存坐标用于天气兜底查询。
    city_coord_valid = false;
    if (cJSON_IsNumber(lat_js) && cJSON_IsNumber(lon_js))
    {
        snprintf(city_coord, sizeof(city_coord), "%.4f:%.4f", lat_js->valuedouble, lon_js->valuedouble);
        city_coord_valid = true;
    }

    // 地理位置保存在city_name中
    ESP_LOGI(TAG, "location->city name:%s, coord:%s", city_name, city_coord_valid ? city_coord : "N/A");
    cJSON_Delete(location_js);
    return ESP_OK;
}

/** 发起HTTP请求，获取当前地理位置（城市）
 * @param 无
 * @return 错误
 */
static esp_err_t location_http_connect(void)
{
    // 仅负责“定位请求 + 解析”，不混入天气逻辑，便于排查。
    static char url[256];
    snprintf(url, sizeof(url),
             "http://ip-api.com/json/?lang=zh-CN");
    esp_http_client_config_t config =
        {
            .url = url,
            .event_handler = _weather_http_event_handler};
    esp_http_client_handle_t client = esp_http_client_init(&config);
    memset(weather_data_buff, 0, WEATHER_BUFF_LEN);
    weather_data_size = 0;
    esp_err_t err = esp_http_client_perform(client);
    esp_http_client_cleanup(client);
    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "location http failed: %s", esp_err_to_name(err));
        return err;
    }
    if (weather_data_size <= 0)
    {
        ESP_LOGW(TAG, "location response empty");
        return ESP_FAIL;
    }
    return pasre_location((char *)weather_data_buff);
}

/* =============================================== 设置图片 ==================================================== */

/**
 * @brief 挂载 img 分区到 /img，用于天气图标按文件路径加载。
 */
void img_spiffs_init(void)
{
    // 定义挂载点
    esp_vfs_spiffs_conf_t conf = {
        .base_path = "/img",            // 挂载点
        .partition_label = "img",       // 分区名称
        .max_files = 5,                 // 最大打开的文件数
        .format_if_mount_failed = false // 挂载失败是否执行格式化
    };
    // 挂载spiffs
    ESP_ERROR_CHECK(esp_vfs_spiffs_register(&conf));
}

/**
 * @description: 使原图片缩放至UI中的图片大小（120 * 120）
 * @param {lv_obj_t} *img_obj
 * @param {char} *img_path
 * @return {*}
 */
static void img_set_fit(lv_obj_t *img_obj, const char *img_path)
{
    const lv_coord_t target_w = 120;
    const lv_coord_t target_h = 120;

    lv_image_set_src(img_obj, img_path);
    lv_obj_set_size(img_obj, target_w, target_h);

    lv_image_set_rotation(img_obj, 0);
    lv_image_set_scale(img_obj, LV_SCALE_NONE);
    lv_image_set_pivot(img_obj, 0, 0);
    lv_image_set_inner_align(img_obj, LV_IMAGE_ALIGN_CONTAIN);
}

/**
 * @brief 更新页面上的城市名文本。
 * @param ui GUI 句柄。
 * @param city 城市名字符串。
 */
void set_weather_city(lv_ui *ui, const char *city)
{
    char city_text[64];
    snprintf(city_text, sizeof(city_text), "%s", city);
    lv_label_set_text(ui->screen_weather_weather_label_city, city_text);
}

/**
 * @brief 更新“今天”天气图标和温度区间文本。
 * @param ui GUI 句柄。
 * @param img_path 图标路径（SPIFFS）。
 * @param low 最低温。
 * @param high 最高温。
 */
void set_today_img(lv_ui *ui, const char *img_path, int low, int high)
{
    char temp_text[32];
    img_set_fit(ui->screen_weather_weather_img_today, img_path);
    snprintf(temp_text, sizeof(temp_text), "%d-%d℃", low, high);
    lv_label_set_text(ui->screen_weather_weather_lable_today_num, temp_text);
}

/**
 * @brief 更新“明天”天气图标和温度区间文本。
 * @param ui GUI 句柄。
 * @param img_path 图标路径（SPIFFS）。
 * @param low 最低温。
 * @param high 最高温。
 */
void set_tomorrow_img(lv_ui *ui, const char *img_path, int low, int high)
{
    char temp_text[32];
    img_set_fit(ui->screen_weather_weather_img_tomorrow, img_path);
    snprintf(temp_text, sizeof(temp_text), "%d-%d℃", low, high);
    lv_label_set_text(ui->screen_weather_weather_lable_tomorrow_num, temp_text);
}

/**
 * @brief 更新“后天”天气图标和温度区间文本。
 * @param ui GUI 句柄。
 * @param img_path 图标路径（SPIFFS）。
 * @param low 最低温。
 * @param high 最高温。
 */
void set_after_img(lv_ui *ui, const char *img_path, int low, int high)
{
    char temp_text[32];
    img_set_fit(ui->screen_weather_weather_img_after_tomorrow, img_path);
    snprintf(temp_text, sizeof(temp_text), "%d-%d℃", low, high);
    lv_label_set_text(ui->screen_weather_weather_lable_after_tomorrow_num, temp_text);
}

/**
 * @brief 天气更新入口：先定位，再按城市查天气，失败时按坐标兜底。
 */
void weather_updata(void)
{
    // 步骤1：定位（城市名 + 坐标）
    if (location_http_connect() != ESP_OK)
    {
        ESP_LOGW(TAG, "location query failed");
        return;
    }
    // 步骤2：按城市名查天气（主路径）
    esp_err_t err = weather_http_connect();
    // 步骤3：主路径失败时，按坐标重试（兜底）
    if (err != ESP_OK && city_coord_valid)
    {
        ESP_LOGW(TAG, "city weather failed, retry by coord: %s", city_coord);
        weather_http_connect_by_coord();
    }
}

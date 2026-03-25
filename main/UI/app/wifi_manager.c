#include "wifi_manager.h"
#include <string.h>
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "freertos/FreeRTOS.h"
#include "esp_sntp.h"
#include "datetime.h"

#define TAG "wifi_manager"

cfg_set Set = {
    .screen_light = 100,
    .WiFi_name = {0},
    .WiFi_connect_stauts = false,
    .WiFi_scan_flag = false,
    .WiFi_connect_flag = false,
    .WiFi_req_ssid = {0},
    .WiFi_req_pwd = {0},
};

/* --- 内部常量 --- */
#define MAX_CONNECT_RETRY 3

/* --- 模块内部状态 --- */
static wifi_state_cb_t s_state_cb = NULL;
static volatile bool s_connected = false;
static volatile bool s_manual_disc = true;
static int s_retry_cnt = 0;

static volatile bool s_scan_running = false; /* 扫描进行中 */
static volatile bool s_scan_done = false;
static volatile bool s_auto_scan_enabled = false; /* 扫描结果是否可读：true=有新结果，false=无新结果（未完成或已读） */

/* 扫描结果缓存 */
static wifi_ap_info_t s_ap_list[WIFI_SCAN_MAX_NUM];
static int s_ap_count = 0;

/* ------------------------------------------------------------------
 * WiFi / IP 事件回调（运行在 WiFi 事件任务，Core 0）
 * ------------------------------------------------------------------ */
static void event_handler(void *arg, esp_event_base_t base,
                          int32_t id, void *data)
{
    if (base == WIFI_EVENT)
    {
        switch (id)
        {
        case WIFI_EVENT_STA_START:
            /* 不开启自动连接 */
            break;

        case WIFI_EVENT_STA_CONNECTED:
            ESP_LOGI(TAG, "STA linked AP");
            s_retry_cnt = 0;
            break;

        case WIFI_EVENT_STA_DISCONNECTED:
            if (s_connected)
            {
                s_connected = false;
                if (s_state_cb)
                    s_state_cb(WIFI_STATE_DISCONNECTED);
            }
            if (!s_manual_disc && s_retry_cnt < MAX_CONNECT_RETRY)
            {
                esp_wifi_connect();
                s_retry_cnt++;
                ESP_LOGI(TAG, "retry %d/%d", s_retry_cnt, MAX_CONNECT_RETRY);
            }
            break;

        case WIFI_EVENT_SCAN_DONE:
        {
            uint16_t real = 0;
            esp_wifi_scan_get_ap_num(&real);
            if (real > WIFI_SCAN_MAX_NUM)
                real = WIFI_SCAN_MAX_NUM;

            wifi_ap_record_t records[WIFI_SCAN_MAX_NUM];
            esp_wifi_scan_get_ap_records(&real, records);

            s_ap_count = 0;
            for (int i = 0; i < (int)real; i++)
            {
                if (records[i].ssid[0] == '\0')
                    continue;

                /* 去重：相同 SSID 保留信号最强 */
                bool dup = false;
                for (int j = 0; j < s_ap_count; j++)
                {
                    if (strcmp(s_ap_list[j].ssid, (char *)records[i].ssid) == 0)
                    {
                        if (records[i].rssi > s_ap_list[j].rssi)
                        {
                            s_ap_list[j].rssi = records[i].rssi;
                            s_ap_list[j].authmode = records[i].authmode;
                        }
                        dup = true;
                        break;
                    }
                }
                if (!dup && s_ap_count < WIFI_SCAN_MAX_NUM)
                {
                    snprintf(s_ap_list[s_ap_count].ssid,
                             sizeof(s_ap_list[s_ap_count].ssid),
                             "%s", (char *)records[i].ssid);
                    s_ap_list[s_ap_count].rssi = records[i].rssi;
                    s_ap_list[s_ap_count].authmode = records[i].authmode;
                    s_ap_count++;
                }
            }
            s_scan_running = false;
            s_scan_done = true; /* UI 轮询将读取这批结果 */
            ESP_LOGI(TAG, "scan done, found %d unique APs", s_ap_count);
        }
        break;

        default:
            break;
        }
    }
    else if (base == IP_EVENT)
    {
        if (id == IP_EVENT_STA_GOT_IP)
        {
            s_connected = true;
            s_manual_disc = false;
            if (s_state_cb)
                s_state_cb(WIFI_STATE_CONNECTED);
            my_sntp_init(); /* 获取 IP 立即启动 SNTP，不依赖轮询任务 */
            ESP_LOGI(TAG, "got IP");
        }
    }
}

/* ------------------------------------------------------------------
 * 公共接口
 * ------------------------------------------------------------------ */

/* WIFI初始化 */
void wifi_manager_init(void)
{

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t init_cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&init_cfg));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_FLASH));

    ESP_ERROR_CHECK(esp_event_handler_register(
        WIFI_EVENT, ESP_EVENT_ANY_ID, &event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(
        IP_EVENT, IP_EVENT_STA_GOT_IP, &event_handler, NULL));

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_wifi_set_ps(WIFI_PS_NONE));

    ESP_LOGI(TAG, "wifi_manager_init OK");
}

/* 设置 WiFi 状态变化回调函数，注册回调函数， cb 指向函数地址，调用 s_state_cb 等于调用 cb */
void wifi_manager_set_state_callback(wifi_state_cb_t cb)
{
    s_state_cb = cb;
}

/* WIFI连接请求 */
esp_err_t wifi_manager_connect(const char *ssid, const char *password)
{
    if (!ssid || ssid[0] == '\0')
        return ESP_ERR_INVALID_ARG;

    /* 如果扫描正在进行，先强制停止，否则后续 WiFi 调用会返回 ESP_ERR_WIFI_STATE
     * 注意：esp_wifi_scan_stop 不会触发 WIFI_EVENT_SCAN_DONE，需手动复位标志 */
    if (s_scan_running)
    {
        esp_wifi_scan_stop();
        s_scan_running = false;
        s_scan_done = false;
        ESP_LOGI(TAG, "scan aborted for connect");
    }

    s_retry_cnt = 0;
    s_manual_disc = false;

    wifi_config_t cfg = {0};
    snprintf((char *)cfg.sta.ssid, sizeof(cfg.sta.ssid), "%s", ssid);
    snprintf((char *)cfg.sta.password, sizeof(cfg.sta.password), "%s",
             password ? password : "");
    if (cfg.sta.password[0] != '\0')
    {
        cfg.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;
    }

    /* 不使用 ESP_ERROR_CHECK：任何 WiFi 状态错误只记录日志，不 abort */
    esp_err_t err;

    err = esp_wifi_disconnect();
    if (err != ESP_OK && err != ESP_ERR_WIFI_NOT_CONNECT)
    {
        ESP_LOGW(TAG, "disconnect before connect: %s", esp_err_to_name(err));
    }

    err = esp_wifi_set_config(WIFI_IF_STA, &cfg);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "set_config failed: %s", esp_err_to_name(err));
        return err;
    }

    err = esp_wifi_connect();
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "esp_wifi_connect failed: %s", esp_err_to_name(err));
        return err;
    }

    ESP_LOGI(TAG, "connecting to [%s]", ssid);
    return ESP_OK;
}

/* WIFI断开请求 */
void wifi_manager_disconnect(void)
{
    s_manual_disc = true;
    esp_wifi_disconnect();
}

/* 获取WIFI当前连接状态（是否连接） 通常获取到 IP 就表示 Wi-Fi 已经连上了，并且 DHCP 也成功了 */
bool wifi_manager_connect_state(void)
{
    return s_connected;
}

/* WIFI开始扫描 */
void wifi_manager_scan_start(void)
{
    if (s_scan_running)
        return;
    s_scan_running = true;
    s_scan_done = false;
    esp_err_t err = esp_wifi_scan_start(NULL, false);
    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "scan_start failed: %s", esp_err_to_name(err));
        s_scan_running = false;
        /* 保留 s_scan_done 原值，不破坏已有结果 */
        return;
    }
    ESP_LOGI(TAG, "scan started");
}

void wifi_manager_set_auto_scan(bool enable)
{
    s_auto_scan_enabled = enable;
    if (enable)
    {
        Set.WiFi_scan_flag = true;
        return;
    }

    Set.WiFi_scan_flag = false;
    s_scan_done = false;

    if (s_scan_running)
    {
        esp_err_t err = esp_wifi_scan_stop();
        if (err != ESP_OK && err != ESP_ERR_WIFI_STATE)
        {
            ESP_LOGW(TAG, "scan_stop failed: %s", esp_err_to_name(err));
        }
        s_scan_running = false;
    }
}

/* 扫描结果是否可读：true=有新结果，false=无新结果（未完成或已读） */
bool wifi_manager_is_scan_done(void)
{
    return s_scan_done;
}

/* 读取扫描结果，同时清除 scan_done 标志（允许下次扫描开始） */
int wifi_manager_get_scan_results(wifi_ap_info_t *buf, int max_num)
{
    if (!buf || max_num <= 0)
        return 0;
    int n = (s_ap_count < max_num) ? s_ap_count : max_num;
    for (int i = 0; i < n; i++)
    {
        buf[i] = s_ap_list[i];
    }
    s_scan_done = false; /* 通知 WiFi_update 可以开始下一轮扫描 */
    return n;
}

/* ------------------------------------------------------------------
 * WiFi 周期处理（由 WiFi_task 调用）
 * ------------------------------------------------------------------ */

void WiFi_update(void)
{
    static bool prev_connected_state = false;
    bool cur_connected_state = wifi_manager_connect_state();

    if (Set.WiFi_connect_flag)
    {
        Set.WiFi_connect_flag = false;
        wifi_manager_connect(Set.WiFi_req_ssid, Set.WiFi_req_pwd);
    }

    if (Set.WiFi_scan_flag)
    {
        Set.WiFi_scan_flag = false;
        s_scan_done = false;
    }

    if (s_auto_scan_enabled && !s_scan_running && !s_scan_done)
    {
        wifi_manager_scan_start();
    }

    if (!prev_connected_state && cur_connected_state)
    {
        snprintf(Set.WiFi_name, sizeof(Set.WiFi_name), "%.63s", Set.WiFi_req_ssid);
        ESP_LOGI(TAG, "WiFi connected");
    }
    else if (prev_connected_state && !cur_connected_state)
    {
        memset(Set.WiFi_name, 0, sizeof(Set.WiFi_name));

        if (esp_sntp_enabled())
        {
            esp_sntp_stop();
            ESP_LOGI(TAG, "WiFi disconnected, SNTP stopped");
        }
    }

    prev_connected_state = cur_connected_state;
    Set.WiFi_connect_stauts = cur_connected_state;
}

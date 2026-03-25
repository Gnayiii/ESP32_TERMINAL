#include "xfyun_ai.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "cJSON.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "mbedtls/base64.h"
#include "mbedtls/md.h"
#include "ws_server.h"

/* -------------------- 可配置项（填写讯飞控制台参数） -------------------- */
#define XFYUN_APP_ID        "5ce7fb2a"
#define XFYUN_API_KEY       "ecd0cc77e1884d45a1be5054832b3009"
#define XFYUN_API_SECRET    "ZGEwZTU4MjA2ZmE1ODZlZDE4MDFmYjI1"
#define XFYUN_MODEL_ID      "spark-x"

/*
 * 推理服务 WebSocket 地址：
 * https://www.xfyun.cn/doc/spark/推理服务-websocket.html
 */
#define XFYUN_WS_SCHEME     "wss"
#define XFYUN_WS_HOST       "spark-api.xf-yun.com"
#define XFYUN_WS_PATH       "/x2"

#define TAG                               "xfyun_ai"
#define AI_REQUEST_IDLE_TIMEOUT_MS        30000      /* 单次请求空闲超时(ms)：持续无数据才判定超时 */
#define AI_REQUEST_MAX_TOTAL_MS           180000     /* 单次请求总时长上限(ms)：避免异常场景无限等待 */
#define AI_REQUEST_TASK_STACK             (1024 * 8) /* AI后台任务栈大小(字节)，JSON/日志较多时建议不要过小 */
#define AI_REQUEST_TASK_PRIORITY          2          /* AI后台任务优先级，通常低于UI关键任务，避免抢占过多CPU */
#define AI_REQUEST_TASK_CORE              0          /* AI后台任务绑定CPU核(ESP32-S3: 0或1)，用于控制任务亲和性 */
#define AI_WS_OPEN_RETRY_MAX              2          /* WebSocket连接失败后的最大重试次数 */
#define AI_WS_OPEN_RETRY_DELAY_MS         800        /* 每次重试前的等待时间(ms)，用于网络抖动缓冲 */

#define AI_MAX_ANSWER_LEN                 8192       /* 累计回答缓冲区上限(字节)，过长内容会被截断 */
#define AI_MAX_ERROR_LEN                  192        /* 错误信息缓冲区上限(字节) */
#define AI_MAX_FRAME_LEN                  4096       /* 单次JSON帧拼接缓存上限(字节)，用于处理分片消息 */
#define AI_MAX_AUTH_URL_LEN               1024       /* 鉴权URL最大长度(字节)，需容纳签名和query参数 */

typedef struct
{
    SemaphoreHandle_t lock;
    SemaphoreHandle_t done_sem;

    bool request_running;
    bool stream_done;
    bool has_error;
    xfyun_ai_run_state_t state;

    char answer[AI_MAX_ANSWER_LEN];
    size_t answer_len;

    char error[AI_MAX_ERROR_LEN];

    char frame_buf[AI_MAX_FRAME_LEN];
    size_t frame_len;

    TickType_t request_start_tick;
    TickType_t last_activity_tick;
} xfyun_ai_ctx_t;

/* 全局上下文说明：
 * 1. 所有共享字段都通过 lock 保护，避免 UI 线程与请求线程并发读写冲突。
 * 2. done_sem 只用于“本次请求是否结束”的同步，不承载业务数据。
 * 3. answer/error/frame_buf 是固定长度缓冲区，避免频繁堆分配造成碎片。
 */

static xfyun_ai_ctx_t a_ai = {
    .lock = NULL,
    .done_sem = NULL,
    .request_running = false,
    .stream_done = false,
    .has_error = false,
    .state = XFYUN_AI_STATE_IDLE,
    .answer = {0},
    .answer_len = 0,
    .error = {0},
    .frame_buf = {0},
    .frame_len = 0,
    .request_start_tick = 0,
    .last_activity_tick = 0,
};

/* -------------------- 前置声明 -------------------- */
/* 生成带鉴权参数的完整 WebSocket URL。 */
static bool xfyun_ai_build_auth_url(char *url, size_t url_size);
/* 后台请求任务入口：负责完整执行一次 AI 请求生命周期。 */
static void xfyun_ai_request_task(void *arg);
/* WebSocket 事件回调：把底层网络事件转换为本模块状态更新。 */
static void xfyun_ai_ws_event_cb(const ws_event_t *event, void *user_data);

/* -------------------- 内部工具函数 -------------------- */
/* 在已持锁状态下设置错误信息并切换状态为 ERROR。 */
static void xfyun_ai_set_error_locked(const char *msg)
{
    snprintf(a_ai.error, sizeof(a_ai.error), "%s",
             (msg != NULL && msg[0] != '\0') ? msg : "AI服务错误");
    a_ai.has_error = true;
    a_ai.state = XFYUN_AI_STATE_ERROR;
}

/* 在已持锁状态下发送“本次请求结束”信号（只发送一次）。 */
static void xfyun_ai_signal_done_locked(void)
{
    if (!a_ai.stream_done)
    {
        a_ai.stream_done = true;
        (void)xSemaphoreGive(a_ai.done_sem);
    }
}

/* 在已持锁状态下把当前请求置为失败并结束（仅在请求进行中生效）。 */
static void xfyun_ai_fail_request_locked(const char *msg)
{
    if (a_ai.request_running && !a_ai.stream_done)
    {
        xfyun_ai_set_error_locked(msg);
        xfyun_ai_signal_done_locked();
    }
}

/* 在已持锁状态下刷新“最近一次网络活动时间”。
 * 持续无数据超时，避免长回复被误判。
 */
static void xfyun_ai_touch_activity_locked(void)
{
    a_ai.last_activity_tick = xTaskGetTickCount();
}

/* 准备本次连接参数（鉴权 URL + ws 配置）。 */
/* 在已持锁状态下把本次新增文本追加到 answer 缓冲区。 */
static void xfyun_ai_append_answer_locked(const char *text)
{
    size_t remain;
    size_t copy_len;

    if (text == NULL || text[0] == '\0')
    {
        return;
    }
    if (a_ai.answer_len >= (sizeof(a_ai.answer) - 1))
    {
        return;
    }

    remain = sizeof(a_ai.answer) - 1 - a_ai.answer_len;
    copy_len = strlen(text);
    if (copy_len > remain)
    {
        copy_len = remain;
    }

    memcpy(a_ai.answer + a_ai.answer_len, text, copy_len);
    a_ai.answer_len += copy_len;
    a_ai.answer[a_ai.answer_len] = '\0';
}

/* 生成 RFC1123 格式 GMT 时间串，供 WebSocket 鉴权签名使用。 */
static bool xfyun_ai_make_rfc1123_date(char *out, size_t out_size)
{
    time_t now;
    struct tm tm_utc = {0};
    size_t n;

    if (out == NULL || out_size == 0)
    {
        return false;
    }

    now = time(NULL);
    if (gmtime_r(&now, &tm_utc) == NULL)
    {
        return false;
    }

    n = strftime(out, out_size, "%a, %d %b %Y %H:%M:%S GMT", &tm_utc);
    return (n > 0);
}

/* base64 编码工具。
 * @param in/in_len 输入字节流
 * @param out/out_size 输出字符串缓存
 * @return true 表示编码成功且 out 已以 '\0' 结尾
 */
static bool xfyun_ai_base64_encode(const uint8_t *in, size_t in_len, char *out, size_t out_size)
{
    size_t out_len = 0;
    int ret;

    ret = mbedtls_base64_encode((unsigned char *)out, out_size, &out_len, in, in_len);
    if (ret != 0 || out_len >= out_size)
    {
        return false;
    }

    out[out_len] = '\0';
    return true;
}

/* URL 编码工具。
 * 说明：鉴权参数放进 query 前必须做 URL encode，避免 '+' '/' '=' 等字符破坏 URL。
 */
static bool xfyun_ai_url_encode(const char *src, char *dst, size_t dst_size)
{
    static const char *hex = "0123456789ABCDEF";
    size_t src_len;
    size_t i;
    size_t di = 0;

    if (src == NULL || dst == NULL || dst_size == 0)
    {
        return false;
    }

    src_len = strlen(src);
    for (i = 0; i < src_len; i++)
    {
        unsigned char c = (unsigned char)src[i];
        bool safe = (isalnum((int)c) || c == '-' || c == '_' || c == '.' || c == '~');

        if (safe)
        {
            if (di + 1 >= dst_size)
            {
                return false;
            }
            dst[di++] = (char)c;
        }
        else
        {
            if (di + 3 >= dst_size)
            {
                return false;
            }
            dst[di++] = '%';
            dst[di++] = hex[(c >> 4) & 0x0F];
            dst[di++] = hex[c & 0x0F];
        }
    }

    if (di >= dst_size)
    {
        return false;
    }
    dst[di] = '\0';
    return true;
}

/* 生成带鉴权参数的完整 WebSocket URL，供 websocket_open 直接使用。 */
static bool xfyun_ai_build_auth_url(char *url, size_t url_size)
{
    uint8_t hmac[32] = {0};
    char date[64];
    char sign_src[256];
    char signature_b64[128];
    char auth_origin[320];
    char authorization_b64[512];
    char auth_enc[700];
    char date_enc[160];
    char host_enc[96];
    const mbedtls_md_info_t *md_info;
    int n;
    int ret;

    /* Spark 鉴权 URL 生成流程：
     * 1) 生成 RFC1123 时间（GMT）
     * 2) 按官方格式拼接 sign 原文
     * 3) 用 API_SECRET 做 HMAC-SHA256
     * 4) 签名 base64 -> 生成 authorization 原文 -> 再 base64
     * 5) authorization/date/host 分别 URL encode 后拼接到 wss URL
     */
    if (url == NULL || url_size == 0)
    {
        return false;
    }
    if (!xfyun_ai_make_rfc1123_date(date, sizeof(date)))
    {
        return false;
    }

    n = snprintf(sign_src, sizeof(sign_src),
                 "host: %s\ndate: %s\nGET %s HTTP/1.1",
                 XFYUN_WS_HOST, date, XFYUN_WS_PATH);
    if (n <= 0 || n >= (int)sizeof(sign_src))
    {
        return false;
    }

    md_info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    if (md_info == NULL)
    {
        return false;
    }

    ret = mbedtls_md_hmac(md_info,
                          (const unsigned char *)XFYUN_API_SECRET, strlen(XFYUN_API_SECRET),
                          (const unsigned char *)sign_src, strlen(sign_src),
                          hmac);
    if (ret != 0)
    {
        return false;
    }

    if (!xfyun_ai_base64_encode(hmac, sizeof(hmac), signature_b64, sizeof(signature_b64)))
    {
        return false;
    }

    n = snprintf(auth_origin, sizeof(auth_origin),
                 "api_key=\"%s\", algorithm=\"hmac-sha256\", headers=\"host date request-line\", signature=\"%s\"",
                 XFYUN_API_KEY, signature_b64);
    if (n <= 0 || n >= (int)sizeof(auth_origin))
    {
        return false;
    }

    if (!xfyun_ai_base64_encode((const uint8_t *)auth_origin, strlen(auth_origin),
                                authorization_b64, sizeof(authorization_b64)))
    {
        return false;
    }

    if (!xfyun_ai_url_encode(authorization_b64, auth_enc, sizeof(auth_enc)))
    {
        return false;
    }
    if (!xfyun_ai_url_encode(date, date_enc, sizeof(date_enc)))
    {
        return false;
    }
    if (!xfyun_ai_url_encode(XFYUN_WS_HOST, host_enc, sizeof(host_enc)))
    {
        return false;
    }

    n = snprintf(url, url_size, "%s://%s%s?authorization=%s&date=%s&host=%s",
                 XFYUN_WS_SCHEME, XFYUN_WS_HOST, XFYUN_WS_PATH, auth_enc, date_enc, host_enc);
    return (n > 0 && n < (int)url_size);
}

/* 根据用户问题构造讯飞协议 JSON 请求体，返回 cJSON 分配的字符串。 */
static char *xfyun_ai_build_request_json(const char *question)
{
    cJSON *root = NULL;
    cJSON *header = NULL;
    cJSON *parameter = NULL;
    cJSON *chat = NULL;
    cJSON *payload = NULL;
    cJSON *message = NULL;
    cJSON *text = NULL;
    cJSON *item = NULL;
    char *json_str = NULL;

    /* 请求体结构与官方协议保持一致：
     * header: app_id / uid
     * parameter.chat: 模型域、采样参数
     * payload.message.text: 对话数组（当前仅发送一条 user 消息）
     */
    root = cJSON_CreateObject();
    if (root == NULL)
    {
        return NULL;
    }

    header = cJSON_AddObjectToObject(root, "header");
    parameter = cJSON_AddObjectToObject(root, "parameter");
    payload = cJSON_AddObjectToObject(root, "payload");
    if (header == NULL || parameter == NULL || payload == NULL)
    {
        cJSON_Delete(root);
        return NULL;
    }

    cJSON_AddStringToObject(header, "app_id", XFYUN_APP_ID);
    cJSON_AddStringToObject(header, "uid", "esp32s3");

    chat = cJSON_AddObjectToObject(parameter, "chat");
    if (chat == NULL)
    {
        cJSON_Delete(root);
        return NULL;
    }
    cJSON_AddStringToObject(chat, "domain", XFYUN_MODEL_ID);
    cJSON_AddNumberToObject(chat, "temperature", 0.5);
    cJSON_AddNumberToObject(chat, "top_k", 4);
    cJSON_AddNumberToObject(chat, "max_tokens", 2048);

    message = cJSON_AddObjectToObject(payload, "message");
    if (message == NULL)
    {
        cJSON_Delete(root);
        return NULL;
    }
    text = cJSON_AddArrayToObject(message, "text");
    if (text == NULL)
    {
        cJSON_Delete(root);
        return NULL;
    }

    item = cJSON_CreateObject();
    if (item == NULL)
    {
        cJSON_Delete(root);
        return NULL;
    }
    cJSON_AddStringToObject(item, "role", "user");
    cJSON_AddStringToObject(item, "content", question);
    cJSON_AddItemToArray(text, item);

    json_str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return json_str;
}

/* 在已持锁状态下解析单个响应 JSON，并更新 answer/state/error。 */
static void xfyun_ai_process_response_root_locked(cJSON *root)
{
    cJSON *header;
    cJSON *payload;
    cJSON *choices;
    cJSON *text;
    cJSON *code_item;
    cJSON *msg_item;
    cJSON *status_item;
    int code = 0;
    int header_status = -1;
    int choices_status = -1;

    /* 响应解析策略：
     * 1) 先看 header.code，非 0 直接报错并结束
     * 2) 从 payload.choices.text 逐段提取 content 并追加到 answer
     * 3) 当 header.status 或 choices.status == 2，标记流式结束
     */
    if (root == NULL)
    {
        return;
    }

    header = cJSON_GetObjectItem(root, "header");
    if (cJSON_IsObject(header))
    {
        code_item = cJSON_GetObjectItem(header, "code");
        msg_item = cJSON_GetObjectItem(header, "message");
        status_item = cJSON_GetObjectItem(header, "status");

        if (cJSON_IsNumber(code_item))
        {
            code = code_item->valueint;
        }
        if (cJSON_IsNumber(status_item))
        {
            header_status = status_item->valueint;
        }

        if (code != 0)
        {
            const char *msg = cJSON_IsString(msg_item) ? msg_item->valuestring : "模型返回错误";
            xfyun_ai_set_error_locked(msg);
            xfyun_ai_signal_done_locked();
            return;
        }
    }

    payload = cJSON_GetObjectItem(root, "payload");
    if (cJSON_IsObject(payload))
    {
        choices = cJSON_GetObjectItem(payload, "choices");
        if (cJSON_IsObject(choices))
        {
            cJSON *tmp_status = cJSON_GetObjectItem(choices, "status");
            if (cJSON_IsNumber(tmp_status))
            {
                choices_status = tmp_status->valueint;
            }

            text = cJSON_GetObjectItem(choices, "text");
            if (cJSON_IsArray(text))
            {
                cJSON *entry = NULL;
                cJSON_ArrayForEach(entry, text)
                {
                    cJSON *content = cJSON_GetObjectItem(entry, "content");
                    if (cJSON_IsString(content) && content->valuestring != NULL)
                    {
                        xfyun_ai_append_answer_locked(content->valuestring);
                    }
                }
            }
            else if (cJSON_IsObject(text))
            {
                cJSON *content = cJSON_GetObjectItem(text, "content");
                if (cJSON_IsString(content) && content->valuestring != NULL)
                {
                    xfyun_ai_append_answer_locked(content->valuestring);
                }
            }
        }
    }

    if ((header_status == 2 || choices_status == 2) && !a_ai.has_error)
    {
        a_ai.state = XFYUN_AI_STATE_DONE;
        xfyun_ai_signal_done_locked();
    }
}

/* 在已持锁状态下处理 WS DATA 片段：拼包、解析、更新状态。 */
static void xfyun_ai_handle_ws_data_locked(const char *data, int data_len)
{
    cJSON *root;

    if (data == NULL || data_len <= 0)
    {
        return;
    }

    if ((a_ai.frame_len + (size_t)data_len) >= (sizeof(a_ai.frame_buf) - 1))
    {
        xfyun_ai_set_error_locked("模型响应过长");
        xfyun_ai_signal_done_locked();
        return;
    }

    xfyun_ai_touch_activity_locked();

    /* WebSocket 事件回调可能拿到分片数据。
     * 这里采用“累计字符串 + 尝试 JSON 解析”的方式：
     * - 解析失败：通常是分片未收全，继续累计
     * - 解析成功：处理后清空 frame_buf，等待下一帧
     */
    memcpy(a_ai.frame_buf + a_ai.frame_len, data, (size_t)data_len);
    a_ai.frame_len += (size_t)data_len;
    a_ai.frame_buf[a_ai.frame_len] = '\0';

    root = cJSON_Parse(a_ai.frame_buf);
    if (root == NULL)
    {
        return; /* 可能是分片 */
    }

    a_ai.frame_len = 0;
    a_ai.frame_buf[0] = '\0';
    xfyun_ai_process_response_root_locked(root);
    cJSON_Delete(root);
}

/* -------------------- WebSocket 回调 -------------------- */
/* WebSocket 统一事件回调：仅做轻量状态处理，不执行阻塞逻辑。 */
static void xfyun_ai_ws_event_cb(const ws_event_t *event, void *user_data)
{
    (void)user_data;

    if (event == NULL || a_ai.lock == NULL)
    {
        return;
    }

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(200)) != pdTRUE)
    {
        return;
    }

    /* 事件处理原则：只更新状态/缓存，不做阻塞型重操作。 */
    switch (event->type)
    {
    case WS_EVENT_DATA:
        xfyun_ai_handle_ws_data_locked(event->data, event->data_len);
        break;

    case WS_EVENT_ERROR:
        xfyun_ai_fail_request_locked("连接模型服务失败");
        break;

    case WS_EVENT_DISCONNECTED:
        xfyun_ai_fail_request_locked("连接已断开");
        break;

    case WS_EVENT_CONNECTED:
        xfyun_ai_touch_activity_locked();
    default:
        break;
    }

    xSemaphoreGive(a_ai.lock);
}

static esp_err_t xfyun_ai_ensure_ws_connected(const ws_client_cfg_t *cfg)
{
    esp_err_t err = ESP_FAIL;

    if (cfg == NULL)
    {
        return ESP_ERR_INVALID_ARG;
    }

    for (int i = 0; i < AI_WS_OPEN_RETRY_MAX; i++)
    {
        err = websocket_open(cfg);
        if (err == ESP_OK)
        {
            return ESP_OK;
        }

        ESP_LOGW(TAG, "websocket_open failed (%s), retry %d/%d",
                 esp_err_to_name(err), i + 1, AI_WS_OPEN_RETRY_MAX);
        websocket_close();
        vTaskDelay(pdMS_TO_TICKS(AI_WS_OPEN_RETRY_DELAY_MS));
    }

    return err;
}

/* -------------------- 请求任务 -------------------- */
/* 后台线程主体：建连、发包、等待结束信号、收尾并回收资源。 */
static void xfyun_ai_request_task(void *arg)
{
    char *question = (char *)arg;
    char auth_url[AI_MAX_AUTH_URL_LEN];
    char *request_json = NULL;
    ws_client_cfg_t ws_cfg;
    esp_err_t err;

    /* 后台请求任务完整链路：
     * 1) 生成鉴权 URL
     * 2) 打开 WebSocket（失败重试）
     * 3) 发送请求 JSON
     * 4) 等待 done_sem（收到结束状态或超时）
     * 5) 收尾状态（连接由页面生命周期统一管理）
     */
    if (question == NULL)
    {
        goto EXIT_TASK;
    }

    ESP_LOGI(TAG,
             "heap free=%u, internal=%u, largest_internal=%u",
             (unsigned int)heap_caps_get_free_size(MALLOC_CAP_DEFAULT),
             (unsigned int)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
             (unsigned int)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL));

    if (!xfyun_ai_build_auth_url(auth_url, sizeof(auth_url)))
    {
        if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(500)) == pdTRUE)
        {
            xfyun_ai_set_error_locked("鉴权URL生成失败");
            xSemaphoreGive(a_ai.lock);
        }
        goto FINISH_REQUEST;
    }

    while (xSemaphoreTake(a_ai.done_sem, 0) == pdTRUE)
    {
        /* 清掉历史完成信号 */
    }

    memset(&ws_cfg, 0, sizeof(ws_cfg));
    ws_cfg.url = auth_url;
    ws_cfg.event_cb = xfyun_ai_ws_event_cb;
    ws_cfg.user_data = NULL;
    ws_cfg.connect_timeout_ms = 28000;
    ws_cfg.network_timeout_ms = 22000;

    {
        esp_err_t wifi_err = esp_wifi_scan_stop();
        if (wifi_err == ESP_OK)
        {
            ESP_LOGI(TAG, "wifi scan stopped before tls handshake");
        }
    }

    err = xfyun_ai_ensure_ws_connected(&ws_cfg);

    if (err != ESP_OK)
    {
        if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(500)) == pdTRUE)
        {
            xfyun_ai_set_error_locked("连接AI服务失败");
            xSemaphoreGive(a_ai.lock);
        }
        goto FINISH_REQUEST;
    }

    request_json = xfyun_ai_build_request_json(question);
    if (request_json == NULL)
    {
        if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(500)) == pdTRUE)
        {
            xfyun_ai_set_error_locked("构造请求失败");
            xSemaphoreGive(a_ai.lock);
        }
        goto FINISH_REQUEST;
    }

    err = websocket_send_text(request_json);
    if (err != ESP_OK)
    {
        if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(500)) == pdTRUE)
        {
            xfyun_ai_set_error_locked("请求发送失败");
            xSemaphoreGive(a_ai.lock);
        }
        goto FINISH_REQUEST;
    }

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(200)) == pdTRUE)
    {
        TickType_t now = xTaskGetTickCount();
        a_ai.request_start_tick = now;
        a_ai.last_activity_tick = now;
        xSemaphoreGive(a_ai.lock);
    }

    /* 等待模型流式回复结束信号。
     * 改为“空闲超时”判断：只要持续有分片数据进来，就不会因为总时长长而误超时。
     */
    {
        const TickType_t poll_ticks = pdMS_TO_TICKS(300);
        const TickType_t idle_timeout_ticks = pdMS_TO_TICKS(AI_REQUEST_IDLE_TIMEOUT_MS);
        const TickType_t max_total_ticks = pdMS_TO_TICKS(AI_REQUEST_MAX_TOTAL_MS);

        for (;;)
        {
            if (xSemaphoreTake(a_ai.done_sem, poll_ticks) == pdTRUE)
            {
                break;
            }

            if (!websocket_is_connected())
            {
                if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(200)) == pdTRUE)
                {
                    xfyun_ai_fail_request_locked("连接已断开");
                    xSemaphoreGive(a_ai.lock);
                }
                break;
            }

            if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(200)) == pdTRUE)
            {
                TickType_t now = xTaskGetTickCount();

                if (!a_ai.stream_done && !a_ai.has_error)
                {
                    if ((now - a_ai.last_activity_tick) > idle_timeout_ticks)
                    {
                        xfyun_ai_set_error_locked("AI响应超时");
                        xfyun_ai_signal_done_locked();
                    }
                    else if ((now - a_ai.request_start_tick) > max_total_ticks)
                    {
                        xfyun_ai_set_error_locked("AI响应超时(总时长过长)");
                        xfyun_ai_signal_done_locked();
                    }
                }

                xSemaphoreGive(a_ai.lock);
            }
        }
    }

FINISH_REQUEST:
    websocket_close();

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(500)) == pdTRUE)
    {
        if (!a_ai.has_error)
        {
            if (a_ai.answer_len == 0)
            {
                snprintf(a_ai.answer, sizeof(a_ai.answer), "未收到模型回复");
                a_ai.answer_len = strlen(a_ai.answer);
            }
            if (a_ai.state == XFYUN_AI_STATE_RUNNING)
            {
                a_ai.state = XFYUN_AI_STATE_DONE;
            }
        }
        a_ai.request_running = false;
        xSemaphoreGive(a_ai.lock);
    }

EXIT_TASK:
    if (request_json != NULL)
    {
        cJSON_free(request_json);
    }
    free(question);
    vTaskDelete(NULL);
}

/* -------------------- 对外接口 -------------------- */
/* 初始化 AI 模块运行环境（互斥锁与完成信号量），可重复调用。 */
esp_err_t xfyun_ai_init(void)
{
    if (a_ai.lock == NULL)
    {
        a_ai.lock = xSemaphoreCreateMutex();
        if (a_ai.lock == NULL)
        {
            ESP_LOGE(TAG, "create lock failed");
            return ESP_ERR_NO_MEM;
        }
    }

    if (a_ai.done_sem == NULL)
    {
        a_ai.done_sem = xSemaphoreCreateBinary();
        if (a_ai.done_sem == NULL)
        {
            ESP_LOGE(TAG, "create done sem failed");
            return ESP_ERR_NO_MEM;
        }
    }

    return ESP_OK;
}

/* 检查讯飞接入参数是否完整配置。 */
bool xfyun_ai_has_config(void)
{
    return (XFYUN_APP_ID[0] != '\0' &&
            XFYUN_API_KEY[0] != '\0' &&
            XFYUN_API_SECRET[0] != '\0' &&
            XFYUN_MODEL_ID[0] != '\0');
}

/* 查询当前是否有 AI 请求正在进行。 */
bool xfyun_ai_is_busy(void)
{
    bool busy = false;

    if (a_ai.lock == NULL)
    {
        return false;
    }

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(50)) == pdTRUE)
    {
        busy = a_ai.request_running;
        xSemaphoreGive(a_ai.lock);
    }
    return busy;
}

/* 发起一次异步 AI 请求：参数校验、状态置位、创建后台任务。 */
esp_err_t xfyun_ai_request(const char *question)
{
    char *question_dup;
    size_t qlen;
    BaseType_t ret;
    esp_err_t err;

    /* 输入参数要求：question 必须是非空 UTF-8 文本。 */
    if (question == NULL || question[0] == '\0')
    {
        return ESP_ERR_INVALID_ARG;
    }

    err = xfyun_ai_init();
    if (err != ESP_OK)
    {
        return err;
    }

    if (!xfyun_ai_has_config())
    {
        return ESP_ERR_INVALID_STATE;
    }

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(100)) != pdTRUE)
    {
        return ESP_ERR_TIMEOUT;
    }

    if (a_ai.request_running)
    {
        xSemaphoreGive(a_ai.lock);
        return ESP_ERR_INVALID_STATE;
    }

    a_ai.request_running = true;
    a_ai.stream_done = false;
    a_ai.has_error = false;
    a_ai.state = XFYUN_AI_STATE_RUNNING;
    a_ai.answer_len = 0;
    a_ai.answer[0] = '\0';
    a_ai.error[0] = '\0';
    a_ai.frame_len = 0;
    a_ai.frame_buf[0] = '\0';
    a_ai.request_start_tick = 0;
    a_ai.last_activity_tick = 0;
    xSemaphoreGive(a_ai.lock);

    /* 复制问题到堆内存，避免 UI 缓冲区在异步任务执行期间被改写。 */
    qlen = strlen(question);
    question_dup = (char *)malloc(qlen + 1);
    if (question_dup == NULL)
    {
        if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            a_ai.request_running = false;
            a_ai.state = XFYUN_AI_STATE_ERROR;
            snprintf(a_ai.error, sizeof(a_ai.error), "内存不足");
            xSemaphoreGive(a_ai.lock);
        }
        return ESP_ERR_NO_MEM;
    }
    memcpy(question_dup, question, qlen + 1);

    ret = xTaskCreatePinnedToCore(
        xfyun_ai_request_task,
        "xfyun_ai_req",
        AI_REQUEST_TASK_STACK,
        question_dup,
        AI_REQUEST_TASK_PRIORITY,
        NULL,
        AI_REQUEST_TASK_CORE);

    if (ret != pdPASS)
    {
        free(question_dup);
        if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            a_ai.request_running = false;
            a_ai.state = XFYUN_AI_STATE_ERROR;
            snprintf(a_ai.error, sizeof(a_ai.error), "创建AI任务失败");
            xSemaphoreGive(a_ai.lock);
        }
        return ESP_FAIL;
    }

    return ESP_OK;
}

/* 获取当前运行状态（IDLE/RUNNING/DONE/ERROR）。 */
xfyun_ai_run_state_t xfyun_ai_get_state(void)
{
    xfyun_ai_run_state_t state = XFYUN_AI_STATE_IDLE;

    if (a_ai.lock == NULL)
    {
        return XFYUN_AI_STATE_IDLE;
    }

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(50)) == pdTRUE)
    {
        state = a_ai.state;
        xSemaphoreGive(a_ai.lock);
    }

    return state;
}

/* 读取当前累计回答文本到外部缓冲区（线程安全拷贝）。 */
void xfyun_ai_get_answer(char *buf, size_t buf_size)
{
    /* 调用约定：外部传入可写缓存，本函数负责安全拷贝并保证字符串结尾。 */
    if (buf == NULL || buf_size == 0)
    {
        return;
    }

    buf[0] = '\0';

    if (a_ai.lock == NULL)
    {
        return;
    }

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(50)) == pdTRUE)
    {
        snprintf(buf, buf_size, "%s", a_ai.answer);
        xSemaphoreGive(a_ai.lock);
    }
}

/* 读取当前错误信息到外部缓冲区（线程安全拷贝）。 */
void xfyun_ai_get_error(char *buf, size_t buf_size)
{
    if (buf == NULL || buf_size == 0)
    {
        return;
    }

    buf[0] = '\0';

    if (a_ai.lock == NULL)
    {
        return;
    }

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(50)) == pdTRUE)
    {
        snprintf(buf, buf_size, "%s", a_ai.error);
        xSemaphoreGive(a_ai.lock);
    }
}

/* 重置回答与错误缓存；若当前无请求则状态回到 IDLE。 */
void xfyun_ai_reset(void)
{
    if (a_ai.lock == NULL)
    {
        return;
    }

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(100)) == pdTRUE)
    {
        a_ai.answer_len = 0;
        a_ai.answer[0] = '\0';
        a_ai.error[0] = '\0';
        a_ai.frame_len = 0;
        a_ai.frame_buf[0] = '\0';
        a_ai.has_error = false;
        a_ai.request_start_tick = 0;
        a_ai.last_activity_tick = 0;

        /* 请求未运行时才能回到 IDLE，避免与正在进行的状态机冲突。 */
        if (!a_ai.request_running)
        {
            a_ai.stream_done = false;
            a_ai.state = XFYUN_AI_STATE_IDLE;
        }

        xSemaphoreGive(a_ai.lock);
    }
}

/* 取消当前会话：主动断开连接并通知等待方请求已结束。 */
void xfyun_ai_abort(void)
{
    if (a_ai.lock == NULL)
    {
        return;
    }

    websocket_close();

    if (xSemaphoreTake(a_ai.lock, pdMS_TO_TICKS(100)) == pdTRUE)
    {
        if (a_ai.request_running && !a_ai.stream_done)
        {
            xfyun_ai_set_error_locked("会话已取消");
            xfyun_ai_signal_done_locked();
        }
        else if (!a_ai.request_running)
        {
            a_ai.state = XFYUN_AI_STATE_IDLE;
        }
        xSemaphoreGive(a_ai.lock);
    }
}


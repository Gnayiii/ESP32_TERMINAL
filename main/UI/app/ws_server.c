#include "ws_server.h"

#include <string.h>

#include "esp_log.h"
#include "esp_event.h"
#include "esp_websocket_client.h"
#include "esp_crt_bundle.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

/* 日志标签 */
static const char *TAG = "websocket";

/* 底层 WebSocket 客户端句柄 */
static esp_websocket_client_handle_t a_ws = NULL;

/* 上层注册的回调函数和用户参数 */
static ws_event_cb_t a_event_cb = NULL;
static void *a_user_data = NULL;

/* 连接状态
 * a_opening   = 正在连接
 * a_connected = 已连接
 */
static bool a_opening = false;
static bool a_connected = false;

/* 互斥锁
 * 用来保护打开/关闭流程，避免多任务同时操作底层句柄
 */
static SemaphoreHandle_t a_ws_mutex = NULL;


/* -------------------------------------------------------
 * 内部辅助函数
 * -----------------------------------------------------*/

/* 向上层派发事件
 * 统一封装后，代码更整洁
 */
static void websocket_dispatch_event(ws_event_type_t type, const char *data, int data_len)
{
    if (a_event_cb == NULL) {
        return;
    }

    ws_event_t event = {
        .type = type,
        .data = data,
        .data_len = data_len,
    };

    a_event_cb(&event, a_user_data);
}

/* 底层 WebSocket 事件回调
 * 这是 ESP-IDF 在后台线程里回调给我们的
 *
 * 这里的职责只有两件事：
 * 1. 更新连接状态
 * 2. 把事件转发给上层
 *
 * 不建议在这里写太重的业务逻辑
 */
static void websocket_event_handler(void *handler_args,
                                    esp_event_base_t base,
                                    int32_t event_id,
                                    void *event_data)
{
    (void)handler_args;
    (void)base;

    esp_websocket_event_data_t *data = (esp_websocket_event_data_t *)event_data;

    switch (event_id) {
    case WEBSOCKET_EVENT_CONNECTED:
        ESP_LOGI(TAG, "WebSocket connected");
        a_opening = false;
        a_connected = true;
        websocket_dispatch_event(WS_EVENT_CONNECTED, NULL, 0);
        break;

    case WEBSOCKET_EVENT_DISCONNECTED:
        ESP_LOGW(TAG, "WebSocket disconnected");
        a_opening = false;
        a_connected = false;
        websocket_dispatch_event(WS_EVENT_DISCONNECTED, NULL, 0);
        break;

    case WEBSOCKET_EVENT_DATA:
        /* 收到服务器数据
         * 注意：
         * 这里 data->data_ptr 不是永久有效的缓存
         * 如果上层要长期保存，请在回调里自己复制一份
         */
        if (data && data->data_ptr && data->data_len > 0) {
            websocket_dispatch_event(WS_EVENT_DATA,
                                     (const char *)data->data_ptr,
                                     data->data_len);
        }
        break;

    case WEBSOCKET_EVENT_ERROR:
        ESP_LOGE(TAG, "WebSocket error");
        a_opening = false;
        a_connected = false;
        websocket_dispatch_event(WS_EVENT_ERROR, NULL, 0);
        break;

    default:
        break;
    }
}


/* -------------------------------------------------------
 * 对外接口实现
 * -----------------------------------------------------*/

esp_err_t websocket_init(void)
{
    /* 只初始化一次 */
    if (a_ws_mutex != NULL) {
        return ESP_OK;
    }

    a_ws_mutex = xSemaphoreCreateMutex();
    if (a_ws_mutex == NULL) {
        ESP_LOGE(TAG, "Create mutex failed");
        return ESP_ERR_NO_MEM;
    }

    return ESP_OK;
}

esp_err_t websocket_open(const ws_client_cfg_t *cfg)
{
    esp_err_t err;

    if (cfg == NULL || cfg->url == NULL || cfg->event_cb == NULL) {
        ESP_LOGE(TAG, "Invalid argument");
        return ESP_ERR_INVALID_ARG;
    }

    /* 确保模块已初始化 */
    err = websocket_init();
    if (err != ESP_OK) {
        return err;
    }

    /* 防止多个任务同时 open/close */
    if (xSemaphoreTake(a_ws_mutex, pdMS_TO_TICKS(1000)) != pdTRUE) {
        ESP_LOGE(TAG, "Take mutex timeout");
        return ESP_ERR_TIMEOUT;
    }

    /* 已经连接或正在连接时，不允许重复打开 */
    if (a_connected || a_opening) {
        xSemaphoreGive(a_ws_mutex);
        ESP_LOGW(TAG, "WebSocket is busy");
        return ESP_ERR_INVALID_STATE;
    }

    /* 理论上正常情况下这里应该已经是 NULL
     * 为了稳妥，先清理一下旧句柄
     */
    if (a_ws != NULL) {
        esp_websocket_client_destroy(a_ws);
        a_ws = NULL;
    }

    /* 保存上层回调 */
    a_event_cb = cfg->event_cb;
    a_user_data = cfg->user_data;

    /* 先标记为“正在连接” */
    a_opening = true;
    a_connected = false;

    /* 配置底层客户端
     * 关键参数说明：
     * - uri: 完整 ws/wss 地址（包含鉴权 query）
     * - buffer_size: 单次缓冲区大小，过小会导致频繁分片
     * - disable_auto_reconnect: 关闭自动重连，交由上层按业务控制
     * - network_timeout_ms: 底层网络收发超时
     * - crt_bundle_attach: 使用系统证书包校验证书（仅启用 mbedTLS 证书包时生效）
     * - reconnect_timeout_ms: 仅在自动重连场景有效，这里保留默认安全值
     */
    esp_websocket_client_config_t ws_cfg = {
        .uri = cfg->url,
        .buffer_size = 1024,
        .disable_auto_reconnect = true,
        .network_timeout_ms = (cfg->network_timeout_ms > 0) ? cfg->network_timeout_ms : 10000,
#if CONFIG_MBEDTLS_CERTIFICATE_BUNDLE
        .crt_bundle_attach = esp_crt_bundle_attach,
#endif
        .reconnect_timeout_ms = 10000,   // 关闭自动重连，交给上层控制更清晰
    };

    a_ws = esp_websocket_client_init(&ws_cfg);
    if (a_ws == NULL) {
        a_opening = false;
        xSemaphoreGive(a_ws_mutex);
        ESP_LOGE(TAG, "esp_websocket_client_init failed");
        return ESP_FAIL;
    }

    /* 注册事件后，底层网络线程会异步回调 websocket_event_handler()。
     * 该回调里只做“状态更新+事件转发”，避免执行重业务导致阻塞。 */
    err = esp_websocket_register_events(
        a_ws,
        WEBSOCKET_EVENT_ANY,
        websocket_event_handler,
        NULL
    );
    if (err != ESP_OK) {
        esp_websocket_client_destroy(a_ws);
        a_ws = NULL;
        a_opening = false;
        xSemaphoreGive(a_ws_mutex);
        ESP_LOGE(TAG, "register events failed");
        return err;
    }

    err = esp_websocket_client_start(a_ws);
    if (err != ESP_OK) {
        esp_websocket_client_destroy(a_ws);
        a_ws = NULL;
        a_opening = false;
        xSemaphoreGive(a_ws_mutex);
        ESP_LOGE(TAG, "client start failed");
        return err;
    }

    xSemaphoreGive(a_ws_mutex);

    /* 等待连接完成
     * 为什么要等？
     * 因为很多上层代码会在 open() 成功后立刻 send()
     * 如果这里不等，send 可能发生在真正 connected 之前
     */
    int timeout_ms = (cfg->connect_timeout_ms > 0) ? cfg->connect_timeout_ms : 12000;
    int net_timeout_ms = (cfg->network_timeout_ms > 0) ? cfg->network_timeout_ms : 10000;
    if (timeout_ms <= net_timeout_ms) {
        timeout_ms = net_timeout_ms + 2000;
    }
    int elapsed_ms = 0;

    while (elapsed_ms < timeout_ms) {
        if (a_connected) {
            return ESP_OK;
        }

        /* 如果已经不在 opening 状态，说明连接失败或被断开 */
        if (!a_opening) {
            return ESP_FAIL;
        }

        /* 50ms 轮询一次，兼顾连接响应速度和 CPU 占用。 */
        vTaskDelay(pdMS_TO_TICKS(50));
        elapsed_ms += 50;
    }

    /* 超时后主动关闭，避免残留半开状态 */
    ESP_LOGE(TAG, "connect timeout");
    websocket_close();
    return ESP_ERR_TIMEOUT;
}

esp_err_t websocket_send_text(const char *text)
{
    if (text == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (a_ws == NULL || !a_connected) {
        ESP_LOGW(TAG, "WebSocket not connected");
        return ESP_ERR_INVALID_STATE;
    }

    /* 发送文本帧
     * 返回值 >= 0 表示发送成功（返回发送字节数）
     * 返回值 < 0 表示失败
     */
    int ret = esp_websocket_client_send_text(
        a_ws,
        text,
        strlen(text),
        pdMS_TO_TICKS(3000)
    );

    if (ret < 0) {
        ESP_LOGE(TAG, "send text failed");
        return ESP_FAIL;
    }

    return ESP_OK;
}

esp_err_t websocket_close(void)
{
    esp_err_t ret = ESP_OK;

    if (a_ws_mutex == NULL) {
        return ESP_OK;
    }

    if (xSemaphoreTake(a_ws_mutex, pdMS_TO_TICKS(1000)) != pdTRUE) {
        ESP_LOGE(TAG, "Take mutex timeout");
        return ESP_ERR_TIMEOUT;
    }

    /* 停止并销毁底层客户端
     * 注意：stop/destroy 必须串行执行，避免与 open 并发导致句柄竞争。
     */
    if (a_ws != NULL) {
        esp_websocket_client_stop(a_ws);
        esp_websocket_client_destroy(a_ws);
        a_ws = NULL;
    }

    /* 清状态 */
    a_opening = false;
    a_connected = false;
    a_event_cb = NULL;
    a_user_data = NULL;

    xSemaphoreGive(a_ws_mutex);
    return ret;
}

bool websocket_is_connected(void)
{
    return a_connected;
}

bool websocket_is_busy(void)
{
    return (a_opening || a_connected);
}


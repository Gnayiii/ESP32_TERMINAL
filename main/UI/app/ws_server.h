#ifndef __WEBSOCKET_H__
#define __WEBSOCKET_H__

#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /* WebSocket 对外事件类型
     * 说明：
     * 1. 这些事件由 ws_server 模块在内部收到底层事件后转发给业务层。
     * 2. 业务层通常只需要关注 CONNECTED / DATA / ERROR 三类。
     */
    typedef enum
    {
        WS_EVENT_CONNECTED = 0, /* 连接成功 */
        WS_EVENT_DISCONNECTED,  /* 连接断开 */
        WS_EVENT_DATA,          /* 收到数据 */
        WS_EVENT_ERROR          /* 发生错误 */
    } ws_event_type_t;

    /* WebSocket 事件数据
     * 注意：
     * 1. 只有收到数据时，data 和 data_len 才有效
     * 2. data 指向底层缓冲区，如果要长期保存，请自行复制
     */
    typedef struct
    {
        ws_event_type_t type;
        const char *data;
        int data_len;
    } ws_event_t;

    /* 上层回调函数类型
     * @param event     事件数据，生命周期仅在回调执行期间有效
     * @param user_data websocket_open() 传入的用户私有指针
     */
    typedef void (*ws_event_cb_t)(const ws_event_t *event, void *user_data);

    /* 打开连接时的配置
     * 字段说明：
     * - url: 完整地址，示例 wss://host/path?query=...
     * - event_cb: 事件回调，必须非空
     * - user_data: 回调透传参数，可为空
     * - connect_timeout_ms: open 阻塞等待 connected 的超时；<=0 使用默认值
     * - network_timeout_ms: 网络收发超时；<=0 使用默认值
     */
    typedef struct
    {
        const char *url;        /* 完整 ws/wss 地址 */
        ws_event_cb_t event_cb; /* 事件回调，不能为空 */
        void *user_data;        /* 用户私有参数，可为空 */
        int connect_timeout_ms; /* 连接超时，<=0 用默认值 */
        int network_timeout_ms; /* 网络超时，<=0 用默认值 */
    } ws_client_cfg_t;

    /* 初始化模块
     * 线程安全：可重复调用，重复调用会直接返回 ESP_OK。
     */
    esp_err_t websocket_init(void);

    /* 打开 WebSocket 连接
     * @param cfg 连接参数，不能为空
     * @return
     * - ESP_OK: 连接成功并已进入 connected 状态
     * - ESP_ERR_INVALID_ARG: 参数错误
     * - ESP_ERR_INVALID_STATE: 当前已在连接中或已连接
     * - ESP_ERR_TIMEOUT: 连接等待超时
     * - 其他错误: 由底层组件返回
     */
    esp_err_t websocket_open(const ws_client_cfg_t *cfg);

    /* 发送文本帧
     * @param text UTF-8 文本内容，不能为空
     * @return ESP_OK 表示发送成功，其他表示失败
     */
    esp_err_t websocket_send_text(const char *text);

    /* 关闭连接
     * 行为：幂等，可在任意时刻调用，已关闭时再次调用也安全。
     */
    esp_err_t websocket_close(void);

    /* 查询是否已连接
     * true: 底层已完成握手并可发送
     */
    bool websocket_is_connected(void);

    /* 查询是否忙碌
     * 忙碌 = 正在连接 或 已连接
     */
    bool websocket_is_busy(void);

#ifdef __cplusplus
}
#endif

#endif

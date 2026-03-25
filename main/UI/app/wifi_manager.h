#ifndef _WIFI_MANAGER_H_
#define _WIFI_MANAGER_H_

#include "esp_err.h"
#include "esp_wifi.h"
#include <stdbool.h>

/* ─── 最大扫描结果数量 ─── */
#define WIFI_SCAN_MAX_NUM   20

/* ─── WiFi 连接状态枚举 ─── */
typedef enum {
    WIFI_STATE_CONNECTED,
    WIFI_STATE_DISCONNECTED,
} wifi_state_t;

/* ─── 单个 AP 信息结构体 ─── */
typedef struct {
    char             ssid[33];       /* SSID 字符串，最长 32 字节 + \0 */
    int8_t           rssi;           /* 信号强度，越大越好 */
    wifi_auth_mode_t authmode;       /* 加密方式，WIFI_AUTH_OPEN 表示开放网络 */
} wifi_ap_info_t;

/**
 * @brief 运行时配置结构体
 */
typedef struct {
    /* 屏幕 */
    uint8_t screen_light;           /* 屏幕亮度 0~100 */

    /* WiFi 状态（只读，由 WiFi_task 同步）*/
    char    WiFi_name[64];          /* 当前显示的 SSID */
    bool    WiFi_connect_stauts;    /* 是否已连上 WiFi */

    /* WiFi 请求标志（由 UI 写入，WiFi_update 消费后清零）*/
    bool    WiFi_scan_flag;         /* true = 请求立即扫描 */
    bool    WiFi_connect_flag;      /* true = 请求连接 */
    char    WiFi_req_ssid[33];      /* 待连接 SSID */
    char    WiFi_req_pwd[65];       /* 待连接密码 */
} cfg_set;

extern cfg_set Set;

/* ─── WiFi 状态变化回调函数类型 ─── */
/* 定义了一个函数指针类型 wifi_state_cb_t，它指向“参数为 wifi_state_t、返回值为 void”的函数 */
typedef void (*wifi_state_cb_t)(wifi_state_t state);

/** 初始化 WiFi（STA 模式），注册事件
 * @param cb  连接状态变化时的回调（可传 NULL）
 */
void wifi_manager_init(void);

/** 注册 WiFi 状态切换回调（连接/断开时各触发一次） */
void wifi_manager_set_state_callback(wifi_state_cb_t cb);

/** 连接到指定 AP */
esp_err_t wifi_manager_connect(const char *ssid, const char *password);

/** 断开当前连接，不再自动重连 */
void wifi_manager_disconnect(void);

/** 查询当前是否已获取 IP 通常获取到 IP 就表示 Wi-Fi 已经连上了，并且 DHCP 也成功了 */
bool wifi_manager_connect_state(void);

/** 发起异步 WiFi 扫描（非阻塞） */
void wifi_manager_scan_start(void);
void wifi_manager_set_auto_scan(bool enable);

/** 查询上一次扫描是否已完成（结果待读取） */
bool wifi_manager_is_scan_done(void);

/** 读取扫描结果，同时清除 scan_done 标志（允许下次扫描开始）
 * @param buf     由调用方提供的结果数组
 * @param max_num buf 的容量
 * @return        实际写入 buf 的 AP 数量
 */
int wifi_manager_get_scan_results(wifi_ap_info_t *buf, int max_num);

/**
 * @brief WiFi 周期处理：读取 Set 结构体标志，触发扫描/连接
 *        由 WiFi_task 每个 tick 调用
 */
void WiFi_update(void);

#endif 

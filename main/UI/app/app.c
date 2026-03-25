#include "lvgl.h"
#include "gui_guider.h"
#include "lv_100ask_2048.h"
#include "game.h"
#include "app.h"
#include "wifi_manager.h"
#include "rtos_tasks.h"
#include "weather.h"
#include "music.h"
#include "serial_port.h"
#include "xfyun_ai.h"
#include "widgets_init.h"
#include "esp_log.h"
#include "esp_heap_caps.h"
#include <stdint.h>
#include <string.h>

#define AI_RSP_POLL_PERIOD_MS 150 /* AI响应轮询周期(ms)：降低高频轮询带来的UI负载 */
#define AI_TEXT_BUF_SIZE 4096    /* AI回复文本缓存上限(字节)：用于显示累计回答内容 */
#define AI_ERR_BUF_SIZE 192      /* AI错误信息缓存上限(字节)：用于显示失败原因 */

static const char *TAG = "app_ui";
static lv_obj_t *g_2048 = NULL;
static lv_obj_t *night_mask = NULL; /* 全局夜间遮罩 */

/* 防重复创建轮询 timer */
static lv_timer_t *g_create_2048_poll_timer = NULL;
static lv_timer_t *s_bind_setting_poll_timer = NULL; /* setting 页控件绑定轮询 */
static lv_timer_t *m_bind_music_poll_timer = NULL;   /* music 页控件绑定轮询 */
static lv_timer_t *s_wifi_list_timer = NULL;         /* WiFi 列表刷新定时器 */
static lv_timer_t *s_bind_serial_poll_timer = NULL;  /* serial 页控件绑定轮询 */
static lv_timer_t *s_serial_rx_timer = NULL;         /* serial 接收轮询定时器 */
static lv_timer_t *a_bind_ai_poll_timer = NULL;      /* ai 控件绑定轮询 */
static lv_timer_t *a_ai_rsp_timer = NULL;            /* ai 响应轮询定时器 */
#define UI_POLL_TIMER_PERIOD_MS 33                   /* 轮询周期 */
#define WIFI_LIST_POLL_PERIOD_MS 1000                /* WiFi 列表刷新周期（同时决定自动扫描节奏） */
#define SERIAL_RX_POLL_PERIOD_MS 40                  /* serial 轮询周期 */
#define SERIAL_RX_TMP_BUF_SIZE 128                   /* serial 临时接收块 */
#define SERIAL_RX_TEXT_KEEP_MAX 2800                 /* 接收区保留字符上限 */
#define SERIAL_RX_MAX_BATCH_PER_TICK 4               /* 单次轮询最多处理批次数，避免阻塞渲染 */

/* 当前选中的 SSID，密码对话框展示和连接时使用 */
static char s_selected_ssid[33] = {0};

/* WiFi SSID 缓存（存储最近一次扫描结果的纯净 SSID，供列表点击使用）*/
static char s_ssid_cache[WIFI_SCAN_MAX_NUM][33];

/* AI 相关缓冲区 */
static char a_ai_last_text[AI_TEXT_BUF_SIZE] = {0};
static char a_ai_text_buf[AI_TEXT_BUF_SIZE] = {0};
static char a_ai_err_buf[AI_ERR_BUF_SIZE] = {0};

/* =============================================== home ==================================================== */

/* Home页右上角WiFi图标：只在连接状态切换时更新一次，不做轮询。 */
static void home_wifi_icon_set(bool connected)
{
    lv_obj_t *wifi_img = guider_ui.screen_home_screen_home_wifi;

    if (wifi_img == NULL)
        return;

    if (connected)
    {
        lv_image_set_src(wifi_img, &_wifi_RGB565A8_30x30);
    }
    else
    {
        lv_image_set_src(wifi_img, &_wifi_off_RGB565A8_30x30);
    }
}

/* Home页WiFi状态变化回调函数 */
static void home_wifi_state_cb(wifi_state_t state)
{
    bool connected = (state == WIFI_STATE_CONNECTED);

    if (lvgl_mux == NULL)
    {
        home_wifi_icon_set(connected);
        return;
    }

    if (xSemaphoreTake(lvgl_mux, pdMS_TO_TICKS(100)) == pdTRUE)
    {
        home_wifi_icon_set(connected);
        xSemaphoreGive(lvgl_mux);
    }
}

/* 绑定 WiFi 状态到 Home 页，注册回调函数 */
void app_bind_wifi_state(lv_ui *ui)
{
    (void)ui;
    wifi_manager_set_state_callback(home_wifi_state_cb);
    home_wifi_icon_set(wifi_manager_connect_state());
}

/* =============================================== 2048游戏 ==================================================== */

/* 刷新2048游戏分数显示 */
static void game_2048_refresh_score_ui(lv_ui *ui, lv_obj_t *game_obj)
{
    uint32_t current_score;
    uint32_t best_score;
    bool updated = false;

    if (ui == NULL || game_obj == NULL)
        return;
    if (ui->screen_game_game_label_score_num == NULL || ui->screen_game_game_label_best_num == NULL)
        return;

    /* 当前分数来自 2048 组件状态（UI 层只读，不维护分数算法）。 */
    current_score = (uint32_t)lv_100ask_2048_get_score(game_obj);
    lv_label_set_text_fmt(ui->screen_game_game_label_score_num, "%lu", (unsigned long)current_score);

    /* 最高分更新逻辑放在 game.c：
     * - current > best 时：更新 best，并写入 Flash 空槽
     * - 否则：不写 Flash，仅返回现有 best */
    if (game_try_update_best_score(current_score, &best_score, &updated) != ESP_OK)
    {
        /* 发生异常时兜底：使用缓存中的 best，避免 UI 显示空值。 */
        best_score = game_get_best_score();
    }

    lv_label_set_text_fmt(ui->screen_game_game_label_best_num, "%lu", (unsigned long)best_score);
}

/* 分数变化事件回调 */
static void game_2048_score_changed_cb(lv_event_t *e)
{
    /* 参数来源：
     * target    = 触发事件的 2048 对象
     * user_data = 绑定回调时传入的 ui 指针 */
    lv_obj_t *game_obj = lv_event_get_target(e);
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    game_2048_refresh_score_ui(ui, game_obj);
}

/* 新游戏按钮回调 */
static void game_2048_newgame_btn_cb(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);

    if (ui == NULL || g_2048 == NULL)
        return;

    /* 新开局后组件会把 score 置 0 并重建棋盘。 */
    lv_100ask_2048_set_new_game(g_2048);
    /* 主动刷新一次，保证按钮按下后数字立即更新。 */
    game_2048_refresh_score_ui(ui, g_2048);
}

/**
 * @description: 创建2048游戏的轮询回调，检查条件满足后创建游戏界面，并且创建成功后删除定时器
 * @param {lv_timer_t} *t
 * @return {*}
 */
static void create_2048_poll_cb(lv_timer_t *t)
{
    lv_ui *ui = (lv_ui *)lv_timer_get_user_data(t);

    /* 等待 screen_game 和 容器都创建完，并且当前屏幕就是 screen_game */
    if (ui == NULL)
        return;
    if (ui->screen_game == NULL)
        return;
    if (ui->screen_game_game_cont_game == NULL)
        return;
    if (ui->screen_game_game_cont_best == NULL)
        return;
    if (ui->screen_game_game_cont_score == NULL)
        return;
    if (ui->screen_game_game_btn_newgame == NULL)
        return;
    if (lv_scr_act() != ui->screen_game)
        return;

    if (g_2048 == NULL)
    {
        lv_obj_t *host = ui->screen_game_game_cont_game;

        g_2048 = lv_100ask_2048_create(host);

        /* 关键：铺满容器 */
        lv_obj_set_size(g_2048, lv_obj_get_width(host), lv_obj_get_height(host));
        lv_obj_align(g_2048, LV_ALIGN_CENTER, 0, 0);
        lv_obj_move_foreground(g_2048);

        /* 绑定分数变化事件：
         * 2048 组件内部在“有效移动”与“新开局”后会发送 LV_EVENT_VALUE_CHANGED。 */
        lv_obj_remove_event_cb(g_2048, game_2048_score_changed_cb);
        lv_obj_add_event_cb(g_2048, game_2048_score_changed_cb, LV_EVENT_VALUE_CHANGED, ui);

        /* 初始化分数业务层，并立即刷新一次 UI 文本。 */
        if (game_score_init() != ESP_OK)
        {
            ESP_LOGW(TAG, "game score storage init failed");
        }
        game_2048_refresh_score_ui(ui, g_2048);

        /* 新游戏按钮：重开一局并把当前分数清零（清零由 2048 组件内部完成）。 */
        lv_obj_remove_event_cb(ui->screen_game_game_btn_newgame, game_2048_newgame_btn_cb);
        lv_obj_add_event_cb(ui->screen_game_game_btn_newgame,
                            game_2048_newgame_btn_cb,
                            LV_EVENT_CLICKED,
                            ui);

        if (t == g_create_2048_poll_timer)
        {
            g_create_2048_poll_timer = NULL;
        }
    }

    lv_timer_delete(t); /* 创建成功就停止轮询 */
}

/**
 * @description: 处理进入游戏按钮点击事件，点击进入游戏后才开始不断轮询
 * @param {lv_event_t} *e
 * @return {*}
 */
void on_enter_game_clicked(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);

    /* 防止重复创建 */
    if (g_create_2048_poll_timer == NULL)
    {
        g_create_2048_poll_timer = lv_timer_create(create_2048_poll_cb, UI_POLL_TIMER_PERIOD_MS, ui);
    }
}

/* =============================================== 夜间模式 ==================================================== */

/**
 * @description: 在 display top layer 创建夜间遮罩
 *   top layer 永远浮在所有屏幕上方，切屏时完全不受影响，无需任何迁移
 * @return {*}
 */
void night_mask_create_on_active_screen(void)
{
    /* 已经创建过就不重复创建 */
    if (night_mask != NULL)
    {
        return;
    }

    /* 创建在 top layer ，而非某个屏幕对象 */
    lv_obj_t *top = lv_display_get_layer_top(lv_display_get_default());
    night_mask = lv_obj_create(top);

    /* 去掉默认边框、阴影、圆角等样式 */
    lv_obj_remove_style_all(night_mask);

    /* 铺满整个页面 */
    lv_obj_set_size(night_mask, LV_PCT(100), LV_PCT(100));
    lv_obj_set_pos(night_mask, 0, 0);

    /* 纯黑背景 */
    lv_obj_set_style_bg_color(night_mask, lv_color_black(), 0);

    /* 初始完全透明：相当于不变暗 */
    lv_obj_set_style_bg_opa(night_mask, LV_OPA_0, 0);

    /* 不要拦截点击和滚动 */
    lv_obj_clear_flag(night_mask, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_clear_flag(night_mask, LV_OBJ_FLAG_SCROLLABLE);

    /* 放到最上层 */
    lv_obj_move_foreground(night_mask);
}

/**
 * @description: 设置夜间遮罩的黑暗程度
 * @param {uint8_t} percent
 * @return {*}
 */
void night_mask_set_dark_percent(uint8_t percent)
{
    if (night_mask == NULL)
    {
        return;
    }

    if (percent > 100)
    {
        percent = 100;
    }

    /*
     * 把 0~100 映射到 0~180
     * 不直接到255，不然太黑
     */
    lv_opa_t opa = (lv_opa_t)(percent * 200 / 100);

    lv_obj_set_style_bg_opa(night_mask, opa, 0);

    /* 每次改完再放到最上层，防止被别的对象盖住 */
    lv_obj_move_foreground(night_mask);
}

/**
 * @description: 处理夜间模式滑条事件的回调函数
 * @param {lv_event_t *} e
 * @return {*}
 */
static void setting_slider_light_event_cb(lv_event_t *e)
{
    lv_obj_t *slider = lv_event_get_target(e);
    int value = lv_slider_get_value(slider); /* 0~100 */

    Set.screen_light = (uint8_t)value;

    /* 亮度值越大，暗度越小 */
    night_mask_set_dark_percent((uint8_t)(100 - Set.screen_light));
}

/* =============================================== WIFI ==================================================== */

/**
 * @description: 返回 WiFi 认证模式的可读字符串
 * @param {wifi_auth_mode_t} auth
 * @return {const char *}
 */
static const char *authmode_str(wifi_auth_mode_t auth)
{
    switch (auth)
    {
    case WIFI_AUTH_OPEN:
        return "Open";
    case WIFI_AUTH_WEP:
        return "WEP";
    case WIFI_AUTH_WPA_PSK:
        return "WPA";
    case WIFI_AUTH_WPA2_PSK:
        return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK:
        return "WPA/2";
    case WIFI_AUTH_WPA3_PSK:
        return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK:
        return "WPA2/3";
    case WIFI_AUTH_WPA3_ENT_192:
        return "WPA3-E";
    default:
        return "?";
    }
}

/**
 * @description: 对动态添加的列表项设置统一样式（字体、边框、背景）
 * @param {lv_obj_t} *btn  lv_list_add_button 返回的按鈕对象
 * @return {*}
 */
static void style_wifi_list_btn(lv_obj_t *btn)
{
    lv_obj_set_style_text_font(btn, &lv_customer_font_ZiTiQuanWeiJunHeiW22_20,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(btn, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(btn, lv_color_hex(0x2fdaff),
                                  LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(btn, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
}

/**
 * @description: WiFi 列表项点击事件回调
 *   记录选中的 SSID，展示密码对话框
 * @param {lv_event_t} *e
 * @return {*}
 */
static void wifi_list_item_cb(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    lv_obj_t *btn = lv_event_get_target(e);
    if (!ui || !btn)
        return;

    /* 从 user_data 获取纯净 SSID（按鈕显示文字含信号/安全信息）*/
    const char *ssid = (const char *)lv_obj_get_user_data(btn);
    if (!ssid || ssid[0] == '\0')
        return;

    snprintf(s_selected_ssid, sizeof(s_selected_ssid), "%.32s", ssid);
    /* 不在此处修改 Set.WiFi_name，必须真正连上后才更新 */

    /* 展示密码输入对话框，同时更新其标题 */
    lv_label_set_text(ui->screen_setting_password_wifi_id, ssid);
    lv_textarea_set_text(ui->screen_setting_ta_password_input, "");
    lv_obj_remove_flag(ui->screen_setting_cont_pwd_mask, LV_OBJ_FLAG_HIDDEN);
}

/**
 * @description: 密码对话框中「连  接」按鈕事件
 *   读取密码输入框内容，调用 wifi_manager_connect()
 * @param {lv_event_t} *e
 * @return {*}
 */
static void wifi_connect_btn_cb(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    if (!ui)
        return;

    const char *pwd = lv_textarea_get_text(ui->screen_setting_ta_password_input);

    /* 异步连接：将 SSID/密码写入 Set，由 WiFi_task 执行
     * 注意：Set.WiFi_name 不在此处更新，等 WiFi_task 检测到真正连上后才写入 */
    snprintf(Set.WiFi_req_ssid, sizeof(Set.WiFi_req_ssid), "%.32s", s_selected_ssid);
    snprintf(Set.WiFi_req_pwd, sizeof(Set.WiFi_req_pwd), "%.64s", pwd ? pwd : "");
    Set.WiFi_connect_flag = true;

    /* 隐藏密码遮罩 */
    lv_obj_add_flag(ui->screen_setting_cont_pwd_mask, LV_OBJ_FLAG_HIDDEN);
}

/**
 * @description: 「断开」按鈕事件回调
 * @param {lv_event_t} *e
 * @return {*}
 */
static void wifi_disconnect_btn_cb(lv_event_t *e)
{
    (void)e;
    wifi_manager_disconnect();
    /* WiFi_task 会在下一个 tick 检测到断开，清空 Set.WiFi_name 并更新 Set.WiFi_connect_stauts */
}

/**
 * @description: WiFi 扫描结果列表刷新轮询回调
 *   每 500 ms 执行一次：
 *   - 检查扫描是否完成 → 刷新列表
 *   - 同步更新已连接 WiFi 标签
 * @param {lv_timer_t} *t
 * @return {*}
 */
static void wifi_list_poll_cb(lv_timer_t *t)
{
    lv_ui *ui = (lv_ui *)lv_timer_get_user_data(t);
    if (!ui || !ui->screen_setting)
        return;

    /* 只在设置页激活时处理 */
    if (lv_scr_act() != ui->screen_setting)
        return;

    /* —— 更新「已连接 WIFI」标签 —— */
    if (Set.WiFi_connect_stauts)
    {
        lv_label_set_text(ui->screen_setting_setting_label_wifi_link, Set.WiFi_name);
    }
    else
    {
        lv_label_set_text(ui->screen_setting_setting_label_wifi_link, "未连接");
    }

    /* —— 如果扫描完成，刷新列表 —— */
    if (!wifi_manager_is_scan_done())
        return;

    wifi_ap_info_t aps[WIFI_SCAN_MAX_NUM];
    int count = wifi_manager_get_scan_results(aps, WIFI_SCAN_MAX_NUM);
    if (count <= 0)
        return;

    /* 清空旧列表（同时将 lv_ui 中的引用置空，避免悬没指针）*/
    lv_obj_clean(ui->screen_setting_setting_list_wifi);

    /* 显示扫描到的每个 AP */
    int btn_idx = 0;
    for (int i = 0; i < count; i++)
    {
        /* 跳过隐藏 SSID */
        if (aps[i].ssid[0] == '\0')
            continue;
        if (btn_idx >= WIFI_SCAN_MAX_NUM)
            break;

        /* 和安全模式字符串 */
        const char *auth_str = authmode_str(aps[i].authmode);

        /* 纯文字显示：SSID  -65dBm  WPA2 */
        char display_text[80];
        snprintf(display_text, sizeof(display_text),
                 "%.32s  %ddBm  %s", aps[i].ssid, aps[i].rssi, auth_str);

        /* 缓存纯净 SSID，供点击回调使用 */
        snprintf(s_ssid_cache[btn_idx], sizeof(s_ssid_cache[0]),
                 "%.32s", aps[i].ssid);

        lv_obj_t *btn = lv_list_add_button(
            ui->screen_setting_setting_list_wifi, LV_SYMBOL_WIFI, display_text);

        /* 纯净 SSID 存入 user_data */
        lv_obj_set_user_data(btn, s_ssid_cache[btn_idx]);

        style_wifi_list_btn(btn);
        lv_obj_add_event_cb(btn, wifi_list_item_cb, LV_EVENT_CLICKED, ui);

        btn_idx++;
    }
}

/**
 * @description: 刷新按鈕回调：立即发起一次 WiFi 扫描
 * @param {lv_event_t} *e
 * @return {*}
 */
static void wifi_scan_btn_cb(lv_event_t *e)
{
    (void)e;
    Set.WiFi_scan_flag = true; /* WiFi_task 下个 tick 会立即扫描 */
}

/**
 * @description: setting 页卸载回调：退出页面时删除定时器与
 *   WiFi 底层（wifi_manager）保持运行，连接状态不受影响
 * @param {lv_event_t} *e
 * @return {*}
 */
static void on_setting_screen_unload_cb(lv_event_t *e)
{
    (void)e;
    wifi_manager_set_auto_scan(false);
    /* 删除 WiFi 列表刷新定时器 */
    if (s_wifi_list_timer != NULL)
    {
        lv_timer_delete(s_wifi_list_timer);
        s_wifi_list_timer = NULL;
    }
    /* 删除控件绑定轮询定时器（多次进入应重新绑定）*/
    if (s_bind_setting_poll_timer != NULL)
    {
        lv_timer_delete(s_bind_setting_poll_timer);
        s_bind_setting_poll_timer = NULL;
    }
}

/**
 * @description: setting 页所有控件绑定轮询回调
 *   轮询到所有监听的控件就绪后自删除
 * @param {lv_timer_t} *t
 * @return {*}
 */
static void bind_setting_controls_poll_cb(lv_timer_t *t)
{
    lv_ui *ui = (lv_ui *)lv_timer_get_user_data(t);
    if (!ui || !ui->screen_setting)
        return;
    if (!ui->screen_setting_setting_slider_light)
        return;
    if (!ui->screen_setting_setting_list_wifi)
        return;
    if (!ui->screen_setting_btn_password_link)
        return;
    if (!ui->screen_setting_setting_btn_wifi_break)
        return;
    if (!ui->screen_setting_setting_btn_wifi_scan)
        return;
    if (lv_scr_act() != ui->screen_setting)
        return;

    /* —— 亮度滑条 —— */
    lv_slider_set_range(ui->screen_setting_setting_slider_light, 0, 100);
    lv_slider_set_value(ui->screen_setting_setting_slider_light,
                        Set.screen_light, LV_ANIM_OFF);
    lv_obj_add_event_cb(ui->screen_setting_setting_slider_light,
                        setting_slider_light_event_cb,
                        LV_EVENT_VALUE_CHANGED, NULL);

    /* —— WiFi 连接按鈕 —— */
    lv_obj_remove_event_cb(ui->screen_setting_btn_password_link, wifi_connect_btn_cb);
    lv_obj_add_event_cb(ui->screen_setting_btn_password_link,
                        wifi_connect_btn_cb, LV_EVENT_CLICKED, ui);

    /* —— WiFi 断开按鈕 —— */
    lv_obj_remove_event_cb(ui->screen_setting_setting_btn_wifi_break, wifi_disconnect_btn_cb);
    lv_obj_add_event_cb(ui->screen_setting_setting_btn_wifi_break,
                        wifi_disconnect_btn_cb, LV_EVENT_CLICKED, NULL);

    /* —— WiFi 刷新按鈕 —— */
    lv_obj_remove_event_cb(ui->screen_setting_setting_btn_wifi_scan, wifi_scan_btn_cb);
    lv_obj_add_event_cb(ui->screen_setting_setting_btn_wifi_scan,
                        wifi_scan_btn_cb, LV_EVENT_CLICKED, NULL);

    /* —— 退出页面时自动清理（每次进入重新注册，防止重复）—— */
    lv_obj_remove_event_cb(ui->screen_setting, on_setting_screen_unload_cb);
    lv_obj_add_event_cb(ui->screen_setting,
                        on_setting_screen_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);

    /* 强制 WiFi 列表“仅纵向滚动”，并把滚动条模式改成 AUTO，这样底部横向滑条就不会出现 */
    lv_obj_set_scroll_dir(ui->screen_setting_setting_list_wifi, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(ui->screen_setting_setting_list_wifi, LV_SCROLLBAR_MODE_AUTO);

    /* 绑定完成，自删除定时器 */
    lv_timer_delete(t);
    s_bind_setting_poll_timer = NULL;
}

/**
 * @description: 进入设置页时的入口回调
 *   1. 创建 WiFi 任务（首次进入时）
 *   2. 请求立即扫描
 *   3. 启动控件绑定轮询（包括滑条、所有按鈕）
 *   4. 启动 WiFi 列表刷新定时器
 * @param {lv_event_t *} e
 * @return {*}
 */
void on_enter_setting_clicked(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);

    ESP_LOGI("mem", "DMA free=%u largest=%u",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
             (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));

    /* 1. 进入 setting 后开启自动扫描（并立即触发首轮扫描） */
    wifi_manager_set_auto_scan(true);

    /* 2. 启动 setting 页所有控件绑定轮询（需要等控件创建完成）*/
    if (s_bind_setting_poll_timer == NULL)
    {
        s_bind_setting_poll_timer = lv_timer_create(
            bind_setting_controls_poll_cb, UI_POLL_TIMER_PERIOD_MS, ui);
    }

    /* 3. 启动 WiFi 列表刷新定时器（防止重复创建）*/
    if (s_wifi_list_timer == NULL)
    {
        s_wifi_list_timer = lv_timer_create(
            wifi_list_poll_cb, WIFI_LIST_POLL_PERIOD_MS, ui);
    }
}

/* =============================================== 天气 ==================================================== */

/**
 * @description: weather 页卸载回调：退出页面时仅关闭天气轮询，不销毁任务
 * @param {lv_event_t} *e
 * @return {*}
 */
static void on_weather_screen_unload_cb(lv_event_t *e)
{
    (void)e;

    /* 常驻任务模式：离开页面只禁用，避免反复创建/删除带来的竞态。 */
    weather_task_set_enable(false);
}

/**
 * @description: 进入天气页时的入口回调：启用天气轮询并立即触发一次刷新
 * @param {lv_event_t *} e
 * @return {*}
 */
void on_enter_weather_clicked(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);

    /* 常驻任务在系统启动阶段创建，这里只做开关控制。 */
    weather_task_set_enable(true);
    weather_task_trigger();

    /* —— 退出页面时自动清理（每次进入重新注册，防止重复）—— */
    lv_obj_remove_event_cb(ui->screen_weather, on_weather_screen_unload_cb);
    lv_obj_add_event_cb(ui->screen_weather,
                        on_weather_screen_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}

/* =============================================== 音乐 ==================================================== */

static void on_music_screen_unload_cb(lv_event_t *e);

/* 音乐列表项统一样式：和 WiFi 列表保持一致的视觉风格。 */
static void style_music_list_btn(lv_obj_t *btn)
{
    lv_obj_set_style_text_font(btn, &lv_customer_font_ZiTiQuanWeiJunHeiW22_20,
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(btn, 2, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(btn, lv_color_hex(0x2fdaff),
                                  LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(btn, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0xffffff),
                              LV_PART_MAIN | LV_STATE_DEFAULT);
}

/* 更新“当前播放”标题文本。name 为空时显示“未播放”。 */
static void music_update_title(lv_ui *ui, const char *name)
{
    if ((ui == NULL) || (ui->screen_music_music_label_now_name == NULL))
    {
        return;
    }

    if ((name == NULL) || (name[0] == '\0'))
    {
        lv_label_set_text(ui->screen_music_music_label_now_name, "未播放");
    }
    else
    {
        lv_label_set_text(ui->screen_music_music_label_now_name, name);
    }
}

/*
 * 列表点击回调：
 * - 从 user_data 中取歌曲索引 token
 * - 发起播放请求
 * - 立即更新标题
 */
static void music_list_item_cb(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    lv_obj_t *obj = lv_event_get_current_target(e);
    lv_obj_t *btn = obj;
    uint32_t token = 0;
    uint16_t index;
    const char *name;

    if ((ui == NULL) || (obj == NULL))
    {
        return;
    }

    /* child 点击时可能先拿到子对象，向上取父对象上的 token。 */
    token = (uint32_t)(uintptr_t)lv_obj_get_user_data(obj);
    if ((token == 0U) && (lv_obj_get_parent(obj) != NULL))
    {
        btn = lv_obj_get_parent(obj);
        token = (uint32_t)(uintptr_t)lv_obj_get_user_data(btn);
    }
    if (token == 0U)
    {
        return;
    }

    /* token 设计为 index+1，这里还原回真实索引。 */
    index = (uint16_t)(token - 1U);
    if (index >= music_get_count())
    {
        return;
    }

    name = music_get_name(index);
    if (name == NULL)
    {
        return;
    }

    ESP_LOGI(TAG, "music item clicked: idx=%u, name=%s", (unsigned int)index, name);
    music_request_play(index);
    music_update_title(ui, name);
}

/*
 * 刷新音乐列表：
 * 1) 扫描文件
 * 2) 重建列表项并绑定点击事件
 * 3) 同步当前播放标题
 */
static void music_refresh_list(lv_ui *ui)
{
    uint16_t count;
    uint16_t i;
    const char *current_name;

    if ((ui == NULL) || (ui->screen_music_music_list == NULL))
    {
        return;
    }

    /* 重新扫描文件系统中的 MP3。 */
    count = music_scan_files();
    lv_obj_clean(ui->screen_music_music_list);

    for (i = 0; i < count && i < MUSIC_MAX_FILES; i++)
    {
        /* 每个列表按钮代表一首歌，user_data 保存其逻辑索引。 */
        const char *name = music_get_name(i);
        lv_obj_t *btn = lv_list_add_button(ui->screen_music_music_list,
                                           LV_SYMBOL_AUDIO,
                                           (name != NULL) ? name : "unknown");
        if (btn == NULL)
        {
            continue;
        }

        /* token = i + 1，0 作为“无效值”保留。 */
        lv_obj_set_user_data(btn, (void *)(uintptr_t)(i + 1U));
        style_music_list_btn(btn);
        {
            /*
             * LVGL 的 list 按钮内部会有图标/文本等子对象：
             * 子对象也绑定事件，确保点图标或文字都能触发同一回调。
             */
            uint32_t child_cnt = lv_obj_get_child_count(btn);
            uint32_t j;
            lv_coord_t text_width = lv_obj_get_width(ui->screen_music_music_list) - 110;
            for (j = 0; j < child_cnt; j++)
            {
                lv_obj_t *child = lv_obj_get_child(btn, (int32_t)j);
                if (child == NULL)
                {
                    continue;
                }
                /* 子对象也绑定回调，提升点击命中率。 */
                lv_obj_set_user_data(child, (void *)(uintptr_t)(i + 1U));
                lv_obj_add_event_cb(child, music_list_item_cb, LV_EVENT_CLICKED, ui);

                if (lv_obj_check_type(child, &lv_label_class))
                {
                    const char *txt = lv_label_get_text(child);
                    if ((txt != NULL) &&
                        (strcmp(txt, LV_SYMBOL_FILE) != 0) &&
                        (strcmp(txt, LV_SYMBOL_WARNING) != 0))
                    {
                        if (text_width < 120)
                        {
                            text_width = 120;
                        }
                        /* 去掉循环滚动动画，降低列表页持续渲染压力。 */
                        lv_obj_set_width(child, text_width);
                        lv_label_set_long_mode(child, LV_LABEL_LONG_DOT);
                    }
                }
            }
        }
        lv_obj_add_event_cb(btn, music_list_item_cb, LV_EVENT_CLICKED, ui);
    }

    /* 无文件时放一个不可点击的占位提示。 */
    if (count == 0)
    {
        lv_obj_t *btn = lv_list_add_button(ui->screen_music_music_list,
                                           LV_SYMBOL_WARNING,
                                           "未找到 MP3");
        if (btn != NULL)
        {
            style_music_list_btn(btn);
            lv_obj_clear_flag(btn, LV_OBJ_FLAG_CLICKABLE);
        }
    }

    current_name = music_get_current_name();
    music_update_title(ui, current_name);
}

/* 扫描按钮回调 */
static void music_scan_btn_cb(lv_event_t *e)
{
    /* “扫描”按钮只做一次列表重建。 */
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    music_refresh_list(ui);
}

/* 暂停按钮回调 */
static void music_pause_btn_cb(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    int16_t current_index = music_get_current_index();

    /*
     * “开始/暂停”按钮行为：
     * - 未播放且有歌曲：从第 0 首开始
     * - 播放中：切换暂停状态
     * - 非播放态但有当前索引：按当前索引重新播放
     */
    if (current_index < 0)
    {
        if (music_get_count() > 0)
        {
            music_request_play(0);
            music_update_title(ui, music_get_name(0));
        }
        return;
    }

    if (music_is_playing())
    {
        /* 正在播时，按键语义是“暂停/继续”。 */
        music_toggle_pause();
    }
    else
    {
        /* 非播放态时，按键语义是“按当前索引重新开始播放”。 */
        music_request_play((uint16_t)current_index);
    }

    music_update_title(ui, music_get_name((uint16_t)current_index));
}

/* 音量滑条事件回调 */
static void music_volume_slider_event_cb(lv_event_t *e)
{
    lv_obj_t *slider = lv_event_get_target(e);
    int value;

    if (slider == NULL)
    {
        return;
    }

    value = lv_slider_get_value(slider);
    music_set_volume((uint8_t)value);
}

/* 绑定音乐控件 */
static void music_bind_controls(lv_ui *ui)
{
    lv_slider_set_range(ui->screen_music_music_slider, 0, 100);
    lv_slider_set_value(ui->screen_music_music_slider,
                        music_get_volume(), LV_ANIM_OFF);

    lv_obj_remove_event_cb(ui->screen_music_music_slider, music_volume_slider_event_cb);
    lv_obj_add_event_cb(ui->screen_music_music_slider,
                        music_volume_slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

    /* 音乐列表仅允许纵向滚动，避免横向滚动条影响观感。 */
    lv_obj_set_scroll_dir(ui->screen_music_music_list, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(ui->screen_music_music_list, LV_SCROLLBAR_MODE_AUTO);

    /* 先 remove 再 add，避免重复进入页面时回调叠加。 */
    lv_obj_remove_event_cb(ui->screen_music_music_btn_scan, music_scan_btn_cb);
    lv_obj_add_event_cb(ui->screen_music_music_btn_scan,
                        music_scan_btn_cb, LV_EVENT_CLICKED, ui);

    lv_obj_remove_event_cb(ui->screen_music_music_btn_start, music_pause_btn_cb);
    lv_obj_add_event_cb(ui->screen_music_music_btn_start,
                        music_pause_btn_cb, LV_EVENT_CLICKED, ui);

    lv_obj_remove_event_cb(ui->screen_music, on_music_screen_unload_cb);
    /* 页面卸载时统一做停止与 timer 清理，避免离开页面后后台还在刷新 UI。 */
    lv_obj_add_event_cb(ui->screen_music,
                        on_music_screen_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
}

/* 绑定音乐控件轮询回调 */
static void bind_music_controls_poll_cb(lv_timer_t *t)
{
    lv_ui *ui = (lv_ui *)lv_timer_get_user_data(t);

    /* 等所有控件创建完成后再绑定，避免空指针。 */
    /*
     * 这一组 if 是“控件就绪屏障”：
     * 代码生成页面有创建时序，过早绑定会出现空指针。
     */
    if ((ui == NULL) || (ui->screen_music == NULL))
    {
        return;
    }
    if (ui->screen_music_music_list == NULL)
    {
        return;
    }
    if (ui->screen_music_music_btn_scan == NULL)
    {
        return;
    }
    if (ui->screen_music_music_btn_start == NULL)
    {
        return;
    }
    if (ui->screen_music_music_slider == NULL)
    {
        return;
    }
    if (ui->screen_music_music_label_now_name == NULL)
    {
        return;
    }
    music_bind_controls(ui);
    music_refresh_list(ui);

    /* 一次性轮询：绑定成功后删除 timer。 */
    lv_timer_delete(t);
    m_bind_music_poll_timer = NULL;
}

/**
 * @description: music 页面卸载回调：退出页面时停止播放（音乐任务常驻）
 * @param {lv_event_t} *e
 * @return {*}
 */
static void on_music_screen_unload_cb(lv_event_t *e)
{
    (void)e;

    /* 页面离开即请求停止，避免继续占用 I2S 与喇叭。 */
    music_task_stop();

    if (m_bind_music_poll_timer != NULL)
    {
        lv_timer_delete(m_bind_music_poll_timer);
        m_bind_music_poll_timer = NULL;
    }
}

/**
 * @description: 进入 music 页面：绑定控件并扫描 MP3 列表
 * @param {lv_event_t *} e
 * @return {*}
 */
void on_enter_music_clicked(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);

    ESP_LOGI(TAG, "enter music page");
    music_task_start();

    if ((ui != NULL) && (ui->screen_music != NULL))
    {
        lv_obj_remove_event_cb(ui->screen_music, on_music_screen_unload_cb);
        lv_obj_add_event_cb(ui->screen_music,
                            on_music_screen_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);
    }

    if ((ui == NULL) || (m_bind_music_poll_timer != NULL))
    {
        /* 已有轮询在跑时不重复创建，避免重复绑定。 */
        return;
    }

    m_bind_music_poll_timer = lv_timer_create(
        bind_music_controls_poll_cb, UI_POLL_TIMER_PERIOD_MS, ui);
}

/* =============================================== 串口 ==================================================== */


/* 接收区仅支持纵向滑动浏览，不参与点击输入。 */
static void textarea_set_scroll_only(lv_obj_t *ta)
{
    if (ta == NULL)
    {
        return;
    }

    lv_obj_add_flag(ta, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(ta, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(ta, LV_OBJ_FLAG_CLICK_FOCUSABLE);
    lv_obj_set_scroll_dir(ta, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(ta, LV_SCROLLBAR_MODE_AUTO);
    lv_textarea_set_cursor_click_pos(ta, false);

#if LV_USE_KEYBOARD
    lv_obj_remove_event_cb(ta, ta_event_cb);
#endif
}

/*
 * serial 页面卸载时的资源清理：
 * - 停止接收轮询，避免离开页面后还在刷 UI
 * - 停止控件绑定轮询，避免重复进入时状态混乱
 */
static void on_serial_screen_unload_cb(lv_event_t *e)
{
    (void)e;

    if (s_serial_rx_timer != NULL)
    {
        lv_timer_delete(s_serial_rx_timer);
        s_serial_rx_timer = NULL;
    }

    if (s_bind_serial_poll_timer != NULL)
    {
        lv_timer_delete(s_bind_serial_poll_timer);
        s_bind_serial_poll_timer = NULL;
    }
}

/*
 * 接收区长度保护：
 * 长时间串口打印会不断追加文本，限制保留长度可避免 LVGL 文本过大导致卡顿。
 */
static void serial_trim_rx_text(lv_obj_t *ta)
{
    const char *txt;
    size_t len;

    if (ta == NULL)
    {
        return;
    }

    txt = lv_textarea_get_text(ta);
    if (txt == NULL)
    {
        return;
    }

    len = strlen(txt);
    if (len <= SERIAL_RX_TEXT_KEEP_MAX)
    {
        return;
    }

    lv_textarea_set_text(ta, txt + (len - SERIAL_RX_TEXT_KEEP_MAX));
}

/*
 * 发送按钮回调：
 * 从 TX 输入框取文本并直接发到 UART。
 * 当前保持“原样发送”，不自动追加 \r\n，便于兼容不同上位机协议。
 */
static void serial_send_btn_cb(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    const char *txt;
    size_t len;

    if ((ui == NULL) || (ui->screen_serial_serial_ta_tx == NULL))
    {
        return;
    }

    txt = lv_textarea_get_text(ui->screen_serial_serial_ta_tx);
    if (txt == NULL)
    {
        return;
    }

    len = strlen(txt);
    if (len == 0)
    {
        return;
    }

    (void)serial_port_write((const uint8_t *)txt, len);
}

/* 清空 RX 接收框，便于重新观察实时数据。 */
static void serial_clear_btn_cb(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    if ((ui == NULL) || (ui->screen_serial_serial_ta_rx == NULL))
    {
        return;
    }
    lv_textarea_set_text(ui->screen_serial_serial_ta_rx, "");
}

/*
 * 串口接收轮询：
 * - 仅在 serial 页面激活时读取 UART
 * - 每次读取一小块并追加到 RX 文本框
 * - while 循环用于“吃空”驱动缓冲区，减少界面显示延迟
 */
static void serial_rx_poll_cb(lv_timer_t *t)
{
    lv_ui *ui = (lv_ui *)lv_timer_get_user_data(t);
    uint8_t buf[SERIAL_RX_TMP_BUF_SIZE + 1];
    int n;
    int batch = 0;

    if ((ui == NULL) || (ui->screen_serial == NULL) ||
        (ui->screen_serial_serial_ta_rx == NULL))
    {
        return;
    }

    if (lv_scr_act() != ui->screen_serial)
    {
        return;
    }

    n = serial_port_read(buf, SERIAL_RX_TMP_BUF_SIZE, 0);
    while (n > 0 && batch < SERIAL_RX_MAX_BATCH_PER_TICK)
    {
        /* read 返回的是字节流，这里补 '\0' 以便按字符串追加到文本框 */
        buf[n] = '\0';
        lv_textarea_add_text(ui->screen_serial_serial_ta_rx, (const char *)buf);
        serial_trim_rx_text(ui->screen_serial_serial_ta_rx);
        batch++;
        n = serial_port_read(buf, SERIAL_RX_TMP_BUF_SIZE, 0);
    }
}

/*
 * serial 页面控件绑定轮询：
 * GUI 代码是异步创建的，进入页面后先轮询“控件都已就绪”，再统一绑定回调。
 */
static void bind_serial_controls_poll_cb(lv_timer_t *t)
{
    lv_ui *ui = (lv_ui *)lv_timer_get_user_data(t);

    if ((ui == NULL) || (ui->screen_serial == NULL))
    {
        return;
    }
    if (ui->screen_serial_serial_btn_sent == NULL)
    {
        return;
    }
    if (ui->screen_serial_serial_btn_clear == NULL)
    {
        return;
    }
    if (ui->screen_serial_serial_ta_rx == NULL)
    {
        return;
    }
    if (ui->screen_serial_serial_ta_tx == NULL)
    {
        return;
    }
    if (lv_scr_act() != ui->screen_serial)
    {
        return;
    }

    /* 接收框最大长度与裁剪阈值配套，避免无限增长。 */
    lv_textarea_set_max_length(ui->screen_serial_serial_ta_rx, 3000);
    textarea_set_scroll_only(ui->screen_serial_serial_ta_rx);

    /* remove + add 的模式可避免重复进入页面时事件回调叠加。 */
    lv_obj_remove_event_cb(ui->screen_serial_serial_btn_sent, serial_send_btn_cb);
    lv_obj_add_event_cb(ui->screen_serial_serial_btn_sent,
                        serial_send_btn_cb, LV_EVENT_CLICKED, ui);

    lv_obj_remove_event_cb(ui->screen_serial_serial_btn_clear, serial_clear_btn_cb);
    lv_obj_add_event_cb(ui->screen_serial_serial_btn_clear,
                        serial_clear_btn_cb, LV_EVENT_CLICKED, ui);

    lv_obj_remove_event_cb(ui->screen_serial, on_serial_screen_unload_cb);
    lv_obj_add_event_cb(ui->screen_serial,
                        on_serial_screen_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);

    /* 创建串口接收轮询定时器（仅创建一次）。 */
    if (s_serial_rx_timer == NULL)
    {
        s_serial_rx_timer = lv_timer_create(serial_rx_poll_cb,
                                            SERIAL_RX_POLL_PERIOD_MS, ui);
    }

    lv_timer_delete(t);
    s_bind_serial_poll_timer = NULL;
}

/*
 * 进入 serial 页面入口：
 * 1) 初始化 UART（幂等，失败直接返回）
 * 2) 启动控件绑定轮询
 */
void on_enter_serial_clicked(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);

    /* 串口初始化放在页面入口，避免系统启动时占用不必要资源。 */
    if (!serial_port_init())
    {
        ESP_LOGE(TAG, "serial init failed");
        return;
    }

    if ((ui == NULL) || (s_bind_serial_poll_timer != NULL))
    {
        return;
    }

    s_bind_serial_poll_timer = lv_timer_create(
        bind_serial_controls_poll_cb, UI_POLL_TIMER_PERIOD_MS, ui);
}

/* =============================================== AI ==================================================== */

/* AI 页面卸载回调：
 * 1) 删除 AI 页面相关定时器，防止切页后继续访问已销毁控件
 * 2) 若有进行中的请求则主动取消
 * 3) 清空 UI 侧缓存，避免下次进入页面显示旧内容
 */
static void on_ai_screen_unload_cb(lv_event_t *e)
{
    (void)e;

    if (a_ai_rsp_timer != NULL)
    {
        lv_timer_delete(a_ai_rsp_timer);
        a_ai_rsp_timer = NULL;
    }

    if (a_bind_ai_poll_timer != NULL)
    {
        lv_timer_delete(a_bind_ai_poll_timer);
        a_bind_ai_poll_timer = NULL;
    }

    if (xfyun_ai_is_busy())
    {
        xfyun_ai_abort();
    }
    xfyun_ai_reset();
    a_ai_last_text[0] = '\0';
    a_ai_text_buf[0] = '\0';
    a_ai_err_buf[0] = '\0';
}

static void ai_send_btn_cb(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    const char *question;
    esp_err_t err;

    if ((ui == NULL) || (ui->screen_ai_ai_ta_tx == NULL) || (ui->screen_ai_ai_ta_rx == NULL))
    {
        return;
    }

    /* 从输入框读取问题文本（LVGL 返回的是内部字符串指针，函数内立即使用即可）。 */
    question = lv_textarea_get_text(ui->screen_ai_ai_ta_tx);
    if ((question == NULL) || (question[0] == '\0'))
    {
        lv_textarea_set_text(ui->screen_ai_ai_ta_rx, "请输入问题");
        return;
    }

    /* 讯飞模型为云端服务，必须先联网。 */
    if (!wifi_manager_connect_state())
    {
        lv_textarea_set_text(ui->screen_ai_ai_ta_rx, "无法连接Internet");
        return;
    }

    /* 配置检查：避免把“鉴权缺失”误判成网络问题。 */
    if (!xfyun_ai_has_config())
    {
        lv_textarea_set_text(ui->screen_ai_ai_ta_rx,
                             "请先在xfyun_ai.c填写APPID/APIKey/APISecret/ModelID");
        return;
    }

    if (xfyun_ai_is_busy())
    {
        lv_textarea_set_text(ui->screen_ai_ai_ta_rx, "请等待上一条回复完成");
        return;
    }

    /* 异步发起请求：这里仅负责启动任务，实际网络交互在 xfyun_ai.c 后台任务中进行。 */
    err = xfyun_ai_request(question);
    if (err != ESP_OK)
    {
        lv_textarea_set_text(ui->screen_ai_ai_ta_rx, "启动AI请求失败");
        return;
    }

    lv_textarea_set_text(ui->screen_ai_ai_ta_rx, "思考中...");
    snprintf(a_ai_last_text, sizeof(a_ai_last_text), "%s", "思考中...");
}

/* 清除按钮回调函数 */
static void ai_clear_btn_cb(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);

    if ((ui == NULL) || (ui->screen_ai_ai_ta_tx == NULL) || (ui->screen_ai_ai_ta_rx == NULL))
    {
        return;
    }

    if (xfyun_ai_is_busy())
    {
        lv_textarea_set_text(ui->screen_ai_ai_ta_rx, "请等待上一条回复完成");
        return;
    }

    /* 清除输出文本，并重置 AI 模块缓存与状态显示。 */
    lv_textarea_set_text(ui->screen_ai_ai_ta_rx, "");
    xfyun_ai_reset();
    a_ai_last_text[0] = '\0';
    a_ai_text_buf[0] = '\0';
    a_ai_err_buf[0] = '\0';
}

/* AI 响应轮询回调函数 */
static void ai_rsp_poll_cb(lv_timer_t *t)
{
    lv_ui *ui = (lv_ui *)lv_timer_get_user_data(t);
    xfyun_ai_run_state_t state;

    if ((ui == NULL) || (ui->screen_ai == NULL) || (ui->screen_ai_ai_ta_rx == NULL))
    {
        return;
    }
    if (lv_scr_act() != ui->screen_ai)
    {
        return;
    }

    /* 定时轮询状态机：
     * RUNNING/DONE 时刷新累计回复文本；
     * ERROR 时显示错误信息。
     */
    state = xfyun_ai_get_state();

    if ((state == XFYUN_AI_STATE_RUNNING) || (state == XFYUN_AI_STATE_DONE))
    {
        /* 参数说明：
         * - a_ai_text_buf: UI 侧临时接收缓冲
         * - sizeof(a_ai_text_buf): 缓冲区容量，防止拷贝越界
         */
        xfyun_ai_get_answer(a_ai_text_buf, sizeof(a_ai_text_buf));
        if ((a_ai_text_buf[0] != '\0') && (strcmp(a_ai_text_buf, a_ai_last_text) != 0))
        {
            size_t old_len = strlen(a_ai_last_text);
            if (old_len > 0 && strncmp(a_ai_text_buf, a_ai_last_text, old_len) == 0)
            {
                /* 增量追加，避免每次整段 set_text 带来大文本重排 */
                lv_textarea_add_text(ui->screen_ai_ai_ta_rx, a_ai_text_buf + old_len);
            }
            else
            {
                /* 非连续返回（重试/回退）时再整段刷新 */
                lv_textarea_set_text(ui->screen_ai_ai_ta_rx, a_ai_text_buf);
            }
            snprintf(a_ai_last_text, sizeof(a_ai_last_text), "%s", a_ai_text_buf);
        }
    }
    else if (state == XFYUN_AI_STATE_ERROR)
    {
        xfyun_ai_get_error(a_ai_err_buf, sizeof(a_ai_err_buf));
        if (a_ai_err_buf[0] == '\0')
        {
            snprintf(a_ai_err_buf, sizeof(a_ai_err_buf), "%s", "AI服务错误");
        }

        if (strcmp(a_ai_err_buf, a_ai_last_text) != 0)
        {
            lv_textarea_set_text(ui->screen_ai_ai_ta_rx, a_ai_err_buf);
            snprintf(a_ai_last_text, sizeof(a_ai_last_text), "%s", a_ai_err_buf);
        }
    }
}

/* 绑定 AI 控件事件回调函数 */
static void bind_ai_controls_poll_cb(lv_timer_t *t)
{
    lv_ui *ui = (lv_ui *)lv_timer_get_user_data(t);

    if ((ui == NULL) || (ui->screen_ai == NULL))
    {
        return;
    }
    if ((ui->screen_ai_ai_btn_sent == NULL) || (ui->screen_ai_ai_btn_clear == NULL))
    {
        return;
    }
    if ((ui->screen_ai_ai_ta_tx == NULL) || (ui->screen_ai_ai_ta_rx == NULL))
    {
        return;
    }
    if (lv_scr_act() != ui->screen_ai)
    {
        return;
    }

    /* 先 remove 再 add，避免重复进入页面造成同一按钮绑定多个回调。 */
    lv_obj_remove_event_cb(ui->screen_ai_ai_btn_sent, ai_send_btn_cb);
    lv_obj_add_event_cb(ui->screen_ai_ai_btn_sent, ai_send_btn_cb, LV_EVENT_CLICKED, ui);

    lv_obj_remove_event_cb(ui->screen_ai_ai_btn_clear, ai_clear_btn_cb);
    lv_obj_add_event_cb(ui->screen_ai_ai_btn_clear, ai_clear_btn_cb, LV_EVENT_CLICKED, ui);

    lv_obj_remove_event_cb(ui->screen_ai, on_ai_screen_unload_cb);
    lv_obj_add_event_cb(ui->screen_ai, on_ai_screen_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);

    /* 输出框最大长度与 AI 缓冲保持一致，预留 1 字节给 '\0'。 */
    lv_textarea_set_max_length(ui->screen_ai_ai_ta_rx, AI_TEXT_BUF_SIZE - 1);
    textarea_set_scroll_only(ui->screen_ai_ai_ta_rx);

    if (a_ai_rsp_timer == NULL)
    {
        /* 响应轮询定时器：周期越短 UI 越实时，但会增加少量 CPU 开销。 */
        a_ai_rsp_timer = lv_timer_create(ai_rsp_poll_cb, AI_RSP_POLL_PERIOD_MS, ui);
    }

    lv_timer_delete(t);
    a_bind_ai_poll_timer = NULL;
}

/* AI 页面进入回调函数 */
void on_enter_ai_clicked(lv_event_t *e)
{
    lv_ui *ui = (lv_ui *)lv_event_get_user_data(e);
    esp_err_t err;

    if (ui == NULL)
    {
        return;
    }

    /* 进入 AI 页面时关闭自动扫描，减少 WiFi 扫描对 TLS 握手和网络时延的干扰。 */
    wifi_manager_set_auto_scan(false);

    err = xfyun_ai_init();
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "xfyun ai init failed");
        return;
    }

    a_ai_last_text[0] = '\0';
    a_ai_text_buf[0] = '\0';
    a_ai_err_buf[0] = '\0';

    if (a_bind_ai_poll_timer == NULL)
    {
        /* 轮询等待 AI 页面控件创建完成后再绑定事件，避免空指针。 */
        a_bind_ai_poll_timer = lv_timer_create(
            bind_ai_controls_poll_cb, UI_POLL_TIMER_PERIOD_MS, ui);
    }
}

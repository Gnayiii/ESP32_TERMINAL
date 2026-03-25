/*
 * Copyright 2024 NXP
 * NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
 * accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
 * activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
 * terms, then you may not retain, install, activate or otherwise use the software.
 */

/*********************
 *      INCLUDES
 *********************/
#include <stdio.h>
#include "lvgl.h"
#include "custom.h"
#include "lv_conf_ext.h"
#include "lv_100ask_2048.h"
#include "gui_guider.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**
 * Create a demo application
 */

#include "app.h"
#include "datetime.h"
#include "rtos_tasks.h"

/**
 * @description: 初始化自定义功能
 * @param {lv_ui} *ui
 * @return {*}
 */
void custom_init(lv_ui *ui)
{
    /* 1. 创建夜间遮罩 */
    night_mask_create_on_active_screen();

    /* 2. 启动时同步日期缓存与日历默认高亮 */
    datetime_bootstrap(ui);

    /* 3. 默认亮度 100%，也就是暗度 0% */
    night_mask_set_dark_percent(0);

    /* 4. Home页WiFi图标切换：连接/断开事件触发，非轮询。 */
    app_bind_wifi_state(ui);

    /* 5. setting页进入设置页按钮 */
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_setting,
                        on_enter_setting_clicked,
                        LV_EVENT_CLICKED,
                        ui);

    /* 6. home页进入游戏按钮 */
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_game,
                        on_enter_game_clicked,
                        LV_EVENT_CLICKED,
                        ui);

    /* 7. home页进入天气页按钮 */
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_weather,
                        on_enter_weather_clicked,
                        LV_EVENT_CLICKED,
                        ui);

    /* 8. home页进入音乐页按钮 */
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_music,
                        on_enter_music_clicked,
                        LV_EVENT_CLICKED,
                        ui);

    /* 9. home页进入串口页按钮 */
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_serial,
                        on_enter_serial_clicked,
                        LV_EVENT_CLICKED,
                        ui);

    /* 10. home页进入AI页按钮 */
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_ai,
                        on_enter_ai_clicked,
                        LV_EVENT_CLICKED,
                        ui);
}

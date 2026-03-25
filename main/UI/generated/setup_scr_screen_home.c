/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"



int screen_home_screen_home_clock_min_value = 59;
int screen_home_screen_home_clock_hour_value = 23;
int screen_home_screen_home_clock_sec_value = 45;
void setup_scr_screen_home(lv_ui *ui)
{
    //Write codes screen_home
    ui->screen_home = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_home, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_home, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_home, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_home, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_home, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_clock
    static bool screen_home_screen_home_clock_timer_enabled = false;
    ui->screen_home_screen_home_clock = lv_label_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_screen_home_clock, 40, 70);
    lv_obj_set_size(ui->screen_home_screen_home_clock, 720, 120);
    lv_label_set_text(ui->screen_home_screen_home_clock, "23:59:45");
    if (!screen_home_screen_home_clock_timer_enabled) {
        lv_timer_create(screen_home_screen_home_clock_timer, 1000, NULL);
        screen_home_screen_home_clock_timer_enabled = true;
    }

    //Write style for screen_home_screen_home_clock, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_radius(ui->screen_home_screen_home_clock, 40, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_clock, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_clock, &lv_font_ZiTiQuanWeiJunHeiW22_100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_clock, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_clock, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_clock, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_clock, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_home_screen_home_clock, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_home_screen_home_clock, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_clock, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_clock, 18, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_clock, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_color(ui->screen_home_screen_home_clock, lv_color_hex(0x67bbff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_opa(ui->screen_home_screen_home_clock, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_spread(ui->screen_home_screen_home_clock, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_x(ui->screen_home_screen_home_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_offset_y(ui->screen_home_screen_home_clock, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_date
    ui->screen_home_screen_home_date = lv_label_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_screen_home_date, 496, 80);
    lv_obj_set_size(ui->screen_home_screen_home_date, 250, 50);
    lv_label_set_text(ui->screen_home_screen_home_date, "2024/04/22");
    lv_obj_set_style_text_align(ui->screen_home_screen_home_date, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_flag(ui->screen_home_screen_home_date, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(ui->screen_home_screen_home_date, screen_home_screen_home_date_event_handler, LV_EVENT_ALL, NULL);

    //Write style for screen_home_screen_home_date, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_home_screen_home_date, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_date, &lv_font_ZiTiQuanWeiJunHeiW22_40, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_date, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_date, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_date, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_home_screen_home_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_date, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_date, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_week
    ui->screen_home_screen_home_week = lv_label_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_screen_home_week, 546, 139);
    lv_obj_set_size(ui->screen_home_screen_home_week, 150, 40);
    lv_label_set_text(ui->screen_home_screen_home_week, "星期一");
    lv_label_set_long_mode(ui->screen_home_screen_home_week, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_week, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_week, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_week, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_week, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_week, &lv_customer_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_week, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_week, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_week, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_week, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_week, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_week, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_week, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_week, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_week, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_week, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_title
    ui->screen_home_screen_home_title = lv_label_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_screen_home_title, 0, 5);
    lv_obj_set_size(ui->screen_home_screen_home_title, 800, 45);
    lv_label_set_text(ui->screen_home_screen_home_title, " 欢迎来到ESP32S3智能终端系统");
    lv_label_set_long_mode(ui->screen_home_screen_home_title, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_title, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_home_screen_home_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_home_screen_home_title, lv_color_hex(0x67bbff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_home_screen_home_title, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_title, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_title, lv_color_hex(0xfa3756), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_title, &lv_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_title, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_title, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_wifi
    ui->screen_home_screen_home_wifi = lv_image_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_screen_home_wifi, 750, 11);
    lv_obj_set_size(ui->screen_home_screen_home_wifi, 30, 30);
    lv_obj_add_flag(ui->screen_home_screen_home_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_home_screen_home_wifi, &_wifi_off_RGB565A8_30x30);
    lv_image_set_pivot(ui->screen_home_screen_home_wifi, 50,50);
    lv_image_set_rotation(ui->screen_home_screen_home_wifi, 0);

    //Write style for screen_home_screen_home_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_home_screen_home_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_home_screen_home_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_tileview
    ui->screen_home_screen_home_tileview = lv_tileview_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_screen_home_tileview, 50, 232);
    lv_obj_set_size(ui->screen_home_screen_home_tileview, 700, 200);
    lv_obj_set_scrollbar_mode(ui->screen_home_screen_home_tileview, LV_SCROLLBAR_MODE_ON);
    ui->screen_home_screen_home_tileview_tile_1 = lv_tileview_add_tile(ui->screen_home_screen_home_tileview, 0, 0, LV_DIR_BOTTOM);
    ui->screen_home_screen_home_tileview_tile_2 = lv_tileview_add_tile(ui->screen_home_screen_home_tileview, 0, 1, LV_DIR_TOP);

    //Write style for screen_home_screen_home_tileview, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_tileview, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_home_screen_home_tileview, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_home_screen_home_tileview, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_tileview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_tileview, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_home_screen_home_tileview, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_tileview, 91, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_home_screen_home_tileview, lv_color_hex(0x868686), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_home_screen_home_tileview, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_tileview, 100, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);



    //Write codes screen_home_screen_home_label_setting
    ui->screen_home_screen_home_label_setting = lv_label_create(ui->screen_home_screen_home_tileview_tile_1);
    lv_obj_set_pos(ui->screen_home_screen_home_label_setting, 36, 122);
    lv_obj_set_size(ui->screen_home_screen_home_label_setting, 100, 30);
    lv_label_set_text(ui->screen_home_screen_home_label_setting, "设置");
    lv_label_set_long_mode(ui->screen_home_screen_home_label_setting, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_label_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_label_setting, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_label_setting, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_label_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_label_setting, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_label_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_btn_setting
    ui->screen_home_screen_home_btn_setting = lv_button_create(ui->screen_home_screen_home_tileview_tile_1);
    lv_obj_set_pos(ui->screen_home_screen_home_btn_setting, 36, 22);
    lv_obj_set_size(ui->screen_home_screen_home_btn_setting, 100, 100);
    ui->screen_home_screen_home_btn_setting_label = lv_label_create(ui->screen_home_screen_home_btn_setting);
    lv_label_set_text(ui->screen_home_screen_home_btn_setting_label, "");
    lv_label_set_long_mode(ui->screen_home_screen_home_btn_setting_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_home_screen_home_btn_setting_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_home_screen_home_btn_setting, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_home_screen_home_btn_setting_label, LV_PCT(100));

    //Write style for screen_home_screen_home_btn_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_btn_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_home_screen_home_btn_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_btn_setting, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_btn_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_home_screen_home_btn_setting, &_settings_RGB565A8_100x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_home_screen_home_btn_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_home_screen_home_btn_setting, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_btn_setting, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_btn_setting, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_btn_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_btn_setting, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_label_weather
    ui->screen_home_screen_home_label_weather = lv_label_create(ui->screen_home_screen_home_tileview_tile_1);
    lv_obj_set_pos(ui->screen_home_screen_home_label_weather, 212, 126);
    lv_obj_set_size(ui->screen_home_screen_home_label_weather, 100, 30);
    lv_label_set_text(ui->screen_home_screen_home_label_weather, "天气");
    lv_label_set_long_mode(ui->screen_home_screen_home_label_weather, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_label_weather, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_label_weather, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_label_weather, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_label_weather, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_label_weather, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_label_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_btn_weather
    ui->screen_home_screen_home_btn_weather = lv_button_create(ui->screen_home_screen_home_tileview_tile_1);
    lv_obj_set_pos(ui->screen_home_screen_home_btn_weather, 212, 22);
    lv_obj_set_size(ui->screen_home_screen_home_btn_weather, 100, 100);
    ui->screen_home_screen_home_btn_weather_label = lv_label_create(ui->screen_home_screen_home_btn_weather);
    lv_label_set_text(ui->screen_home_screen_home_btn_weather_label, "");
    lv_label_set_long_mode(ui->screen_home_screen_home_btn_weather_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_home_screen_home_btn_weather_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_home_screen_home_btn_weather, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_home_screen_home_btn_weather_label, LV_PCT(100));

    //Write style for screen_home_screen_home_btn_weather, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_btn_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_home_screen_home_btn_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_btn_weather, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_btn_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_home_screen_home_btn_weather, &_weather_RGB565A8_100x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_home_screen_home_btn_weather, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_home_screen_home_btn_weather, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_btn_weather, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_btn_weather, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_btn_weather, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_btn_weather, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_label_calendar
    ui->screen_home_screen_home_label_calendar = lv_label_create(ui->screen_home_screen_home_tileview_tile_1);
    lv_obj_set_pos(ui->screen_home_screen_home_label_calendar, 388, 126);
    lv_obj_set_size(ui->screen_home_screen_home_label_calendar, 100, 30);
    lv_label_set_text(ui->screen_home_screen_home_label_calendar, "日历");
    lv_label_set_long_mode(ui->screen_home_screen_home_label_calendar, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_label_calendar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_label_calendar, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_label_calendar, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_label_calendar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_label_calendar, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_label_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_btn_calendar
    ui->screen_home_screen_home_btn_calendar = lv_button_create(ui->screen_home_screen_home_tileview_tile_1);
    lv_obj_set_pos(ui->screen_home_screen_home_btn_calendar, 388, 22);
    lv_obj_set_size(ui->screen_home_screen_home_btn_calendar, 100, 100);
    ui->screen_home_screen_home_btn_calendar_label = lv_label_create(ui->screen_home_screen_home_btn_calendar);
    lv_label_set_text(ui->screen_home_screen_home_btn_calendar_label, "");
    lv_label_set_long_mode(ui->screen_home_screen_home_btn_calendar_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_home_screen_home_btn_calendar_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_home_screen_home_btn_calendar, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_home_screen_home_btn_calendar_label, LV_PCT(100));

    //Write style for screen_home_screen_home_btn_calendar, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_btn_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_home_screen_home_btn_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_btn_calendar, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_btn_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_home_screen_home_btn_calendar, &_calendar_RGB565A8_100x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_home_screen_home_btn_calendar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_home_screen_home_btn_calendar, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_btn_calendar, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_btn_calendar, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_btn_calendar, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_btn_calendar, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_label_music
    ui->screen_home_screen_home_label_music = lv_label_create(ui->screen_home_screen_home_tileview_tile_1);
    lv_obj_set_pos(ui->screen_home_screen_home_label_music, 564, 126);
    lv_obj_set_size(ui->screen_home_screen_home_label_music, 100, 30);
    lv_label_set_text(ui->screen_home_screen_home_label_music, "音乐");
    lv_label_set_long_mode(ui->screen_home_screen_home_label_music, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_label_music, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_label_music, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_label_music, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_label_music, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_label_music, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_label_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_btn_music
    ui->screen_home_screen_home_btn_music = lv_button_create(ui->screen_home_screen_home_tileview_tile_1);
    lv_obj_set_pos(ui->screen_home_screen_home_btn_music, 564, 22);
    lv_obj_set_size(ui->screen_home_screen_home_btn_music, 100, 100);
    ui->screen_home_screen_home_btn_music_label = lv_label_create(ui->screen_home_screen_home_btn_music);
    lv_label_set_text(ui->screen_home_screen_home_btn_music_label, "");
    lv_label_set_long_mode(ui->screen_home_screen_home_btn_music_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_home_screen_home_btn_music_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_home_screen_home_btn_music, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_home_screen_home_btn_music_label, LV_PCT(100));

    //Write style for screen_home_screen_home_btn_music, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_btn_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_home_screen_home_btn_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_btn_music, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_btn_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_home_screen_home_btn_music, &_musical_RGB565A8_100x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_home_screen_home_btn_music, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_home_screen_home_btn_music, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_btn_music, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_btn_music, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_btn_music, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_btn_music, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);



    //Write codes screen_home_screen_home_label_serial
    ui->screen_home_screen_home_label_serial = lv_label_create(ui->screen_home_screen_home_tileview_tile_2);
    lv_obj_set_pos(ui->screen_home_screen_home_label_serial, 36, 122);
    lv_obj_set_size(ui->screen_home_screen_home_label_serial, 100, 30);
    lv_label_set_text(ui->screen_home_screen_home_label_serial, "串口");
    lv_label_set_long_mode(ui->screen_home_screen_home_label_serial, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_label_serial, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_label_serial, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_label_serial, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_label_serial, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_label_serial, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_label_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_btn_serial
    ui->screen_home_screen_home_btn_serial = lv_button_create(ui->screen_home_screen_home_tileview_tile_2);
    lv_obj_set_pos(ui->screen_home_screen_home_btn_serial, 36, 22);
    lv_obj_set_size(ui->screen_home_screen_home_btn_serial, 100, 100);
    ui->screen_home_screen_home_btn_serial_label = lv_label_create(ui->screen_home_screen_home_btn_serial);
    lv_label_set_text(ui->screen_home_screen_home_btn_serial_label, "");
    lv_label_set_long_mode(ui->screen_home_screen_home_btn_serial_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_home_screen_home_btn_serial_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_home_screen_home_btn_serial, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_home_screen_home_btn_serial_label, LV_PCT(100));

    //Write style for screen_home_screen_home_btn_serial, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_btn_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_home_screen_home_btn_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_btn_serial, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_btn_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_home_screen_home_btn_serial, &_usb_RGB565A8_100x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_home_screen_home_btn_serial, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_home_screen_home_btn_serial, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_btn_serial, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_btn_serial, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_btn_serial, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_btn_serial, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_label_ai
    ui->screen_home_screen_home_label_ai = lv_label_create(ui->screen_home_screen_home_tileview_tile_2);
    lv_obj_set_pos(ui->screen_home_screen_home_label_ai, 212, 122);
    lv_obj_set_size(ui->screen_home_screen_home_label_ai, 100, 30);
    lv_label_set_text(ui->screen_home_screen_home_label_ai, "AI");
    lv_label_set_long_mode(ui->screen_home_screen_home_label_ai, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_label_ai, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_label_ai, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_label_ai, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_label_ai, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_label_ai, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_label_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_btn_ai
    ui->screen_home_screen_home_btn_ai = lv_button_create(ui->screen_home_screen_home_tileview_tile_2);
    lv_obj_set_pos(ui->screen_home_screen_home_btn_ai, 212, 22);
    lv_obj_set_size(ui->screen_home_screen_home_btn_ai, 100, 100);
    ui->screen_home_screen_home_btn_ai_label = lv_label_create(ui->screen_home_screen_home_btn_ai);
    lv_label_set_text(ui->screen_home_screen_home_btn_ai_label, "");
    lv_label_set_long_mode(ui->screen_home_screen_home_btn_ai_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_home_screen_home_btn_ai_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_home_screen_home_btn_ai, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_home_screen_home_btn_ai_label, LV_PCT(100));

    //Write style for screen_home_screen_home_btn_ai, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_btn_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_home_screen_home_btn_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_btn_ai, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_btn_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_home_screen_home_btn_ai, &_chatgpt_RGB565A8_100x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_home_screen_home_btn_ai, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_home_screen_home_btn_ai, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_btn_ai, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_btn_ai, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_btn_ai, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_btn_ai, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_lable_game
    ui->screen_home_screen_home_lable_game = lv_label_create(ui->screen_home_screen_home_tileview_tile_2);
    lv_obj_set_pos(ui->screen_home_screen_home_lable_game, 388, 122);
    lv_obj_set_size(ui->screen_home_screen_home_lable_game, 100, 30);
    lv_label_set_text(ui->screen_home_screen_home_lable_game, "游戏");
    lv_label_set_long_mode(ui->screen_home_screen_home_lable_game, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_lable_game, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_lable_game, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_lable_game, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_lable_game, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_lable_game, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_lable_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_btn_game
    ui->screen_home_screen_home_btn_game = lv_button_create(ui->screen_home_screen_home_tileview_tile_2);
    lv_obj_set_pos(ui->screen_home_screen_home_btn_game, 388, 22);
    lv_obj_set_size(ui->screen_home_screen_home_btn_game, 100, 100);
    ui->screen_home_screen_home_btn_game_label = lv_label_create(ui->screen_home_screen_home_btn_game);
    lv_label_set_text(ui->screen_home_screen_home_btn_game_label, "");
    lv_label_set_long_mode(ui->screen_home_screen_home_btn_game_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_home_screen_home_btn_game_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_home_screen_home_btn_game, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_home_screen_home_btn_game_label, LV_PCT(100));

    //Write style for screen_home_screen_home_btn_game, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_btn_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_home_screen_home_btn_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_btn_game, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_btn_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_home_screen_home_btn_game, &_game_RGB565A8_100x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_home_screen_home_btn_game, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_home_screen_home_btn_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_btn_game, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_btn_game, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_btn_game, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_btn_game, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_label_about
    ui->screen_home_screen_home_label_about = lv_label_create(ui->screen_home_screen_home_tileview_tile_2);
    lv_obj_set_pos(ui->screen_home_screen_home_label_about, 564, 122);
    lv_obj_set_size(ui->screen_home_screen_home_label_about, 100, 30);
    lv_label_set_text(ui->screen_home_screen_home_label_about, "关于");
    lv_label_set_long_mode(ui->screen_home_screen_home_label_about, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_label_about, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_label_about, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_label_about, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_label_about, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_label_about, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_label_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_btn_about
    ui->screen_home_screen_home_btn_about = lv_button_create(ui->screen_home_screen_home_tileview_tile_2);
    lv_obj_set_pos(ui->screen_home_screen_home_btn_about, 564, 22);
    lv_obj_set_size(ui->screen_home_screen_home_btn_about, 100, 100);
    ui->screen_home_screen_home_btn_about_label = lv_label_create(ui->screen_home_screen_home_btn_about);
    lv_label_set_text(ui->screen_home_screen_home_btn_about_label, "");
    lv_label_set_long_mode(ui->screen_home_screen_home_btn_about_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_home_screen_home_btn_about_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_home_screen_home_btn_about, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_home_screen_home_btn_about_label, LV_PCT(100));

    //Write style for screen_home_screen_home_btn_about, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_btn_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_home_screen_home_btn_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_btn_about, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_btn_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_home_screen_home_btn_about, &_account_RGB565A8_100x100, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_home_screen_home_btn_about, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_home_screen_home_btn_about, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_btn_about, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_btn_about, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_btn_about, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_btn_about, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_home_screen_home_tips
    ui->screen_home_screen_home_tips = lv_label_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_screen_home_tips, 50, 442);
    lv_obj_set_size(ui->screen_home_screen_home_tips, 700, 20);
    lv_label_set_text(ui->screen_home_screen_home_tips, "——————下滑更多——————");
    lv_label_set_long_mode(ui->screen_home_screen_home_tips, LV_LABEL_LONG_WRAP);

    //Write style for screen_home_screen_home_tips, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_screen_home_tips, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_screen_home_tips, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_screen_home_tips, lv_color_hex(0x5cdeff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_screen_home_tips, &lv_font_ZiTiQuanWeiJunHeiW22_15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_screen_home_tips, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_screen_home_tips, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_screen_home_tips, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_screen_home_tips, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_screen_home_tips, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_home_screen_home_tips, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_home_screen_home_tips, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_screen_home_tips, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_screen_home_tips, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_screen_home_tips, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_screen_home_tips, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_screen_home_tips, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_home.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_home);

    //Init events for screen.
    events_init_screen_home(ui);
}

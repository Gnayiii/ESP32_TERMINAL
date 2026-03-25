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



void setup_scr_screen_setting(lv_ui *ui)
{
    //Write codes screen_setting
    ui->screen_setting = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_setting, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_setting, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_setting, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_setting, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_setting_slider_light
    ui->screen_setting_setting_slider_light = lv_slider_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_setting_slider_light, 150, 88);
    lv_obj_set_size(ui->screen_setting_setting_slider_light, 500, 15);
    lv_slider_set_range(ui->screen_setting_setting_slider_light, 0, 100);
    lv_slider_set_mode(ui->screen_setting_setting_slider_light, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->screen_setting_setting_slider_light, 50, LV_ANIM_OFF);

    //Write style for screen_setting_setting_slider_light, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_setting_setting_slider_light, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting_setting_slider_light, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting_setting_slider_light, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_setting_slider_light, 15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->screen_setting_setting_slider_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_setting_slider_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_setting_setting_slider_light, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_setting_setting_slider_light, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting_setting_slider_light, lv_color_hex(0xfd49b2), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting_setting_slider_light, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_setting_slider_light, 50, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for screen_setting_setting_slider_light, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_setting_setting_slider_light, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting_setting_slider_light, lv_color_hex(0xb400ff), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting_setting_slider_light, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_setting_slider_light, 50, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes screen_setting_setting_lable_light
    ui->screen_setting_setting_lable_light = lv_label_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_setting_lable_light, 24, 80);
    lv_obj_set_size(ui->screen_setting_setting_lable_light, 100, 32);
    lv_label_set_text(ui->screen_setting_setting_lable_light, "夜间模式");
    lv_label_set_long_mode(ui->screen_setting_setting_lable_light, LV_LABEL_LONG_WRAP);

    //Write style for screen_setting_setting_lable_light, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_setting_setting_lable_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_setting_lable_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_setting_setting_lable_light, lv_color_hex(0xff0027), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_setting_setting_lable_light, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_setting_setting_lable_light, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_setting_setting_lable_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_setting_setting_lable_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_setting_setting_lable_light, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_setting_setting_lable_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_setting_setting_lable_light, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_setting_setting_lable_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_setting_setting_lable_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_setting_setting_lable_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_setting_lable_light, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_setting_btn_return
    ui->screen_setting_setting_btn_return = lv_button_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_setting_btn_return, 0, 0);
    lv_obj_set_size(ui->screen_setting_setting_btn_return, 50, 50);
    ui->screen_setting_setting_btn_return_label = lv_label_create(ui->screen_setting_setting_btn_return);
    lv_label_set_text(ui->screen_setting_setting_btn_return_label, "");
    lv_label_set_long_mode(ui->screen_setting_setting_btn_return_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_setting_setting_btn_return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_setting_setting_btn_return, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_setting_setting_btn_return_label, LV_PCT(100));

    //Write style for screen_setting_setting_btn_return, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_setting_setting_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_setting_setting_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_setting_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_setting_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_setting_setting_btn_return, &_return_RGB565A8_50x50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_setting_setting_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_setting_setting_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_setting_setting_btn_return, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_setting_setting_btn_return, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_setting_setting_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_setting_setting_btn_return, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_setting_lable_wifi
    ui->screen_setting_setting_lable_wifi = lv_label_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_setting_lable_wifi, 24, 143);
    lv_obj_set_size(ui->screen_setting_setting_lable_wifi, 128, 32);
    lv_label_set_text(ui->screen_setting_setting_lable_wifi, "已连接WIFI");
    lv_label_set_long_mode(ui->screen_setting_setting_lable_wifi, LV_LABEL_LONG_WRAP);

    //Write style for screen_setting_setting_lable_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_setting_setting_lable_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_setting_lable_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_setting_setting_lable_wifi, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_setting_setting_lable_wifi, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_setting_setting_lable_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_setting_setting_lable_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_setting_setting_lable_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_setting_setting_lable_wifi, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_setting_setting_lable_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_setting_setting_lable_wifi, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_setting_setting_lable_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_setting_setting_lable_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_setting_setting_lable_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_setting_lable_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_setting_img_wifi
    ui->screen_setting_setting_img_wifi = lv_image_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_setting_img_wifi, 158, 143);
    lv_obj_set_size(ui->screen_setting_setting_img_wifi, 32, 32);
    lv_obj_add_flag(ui->screen_setting_setting_img_wifi, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_setting_setting_img_wifi, &_wifi_RGB565A8_32x32);
    lv_image_set_pivot(ui->screen_setting_setting_img_wifi, 50,50);
    lv_image_set_rotation(ui->screen_setting_setting_img_wifi, 0);

    //Write style for screen_setting_setting_img_wifi, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_setting_setting_img_wifi, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_setting_setting_img_wifi, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_setting_label_wifi_link
    ui->screen_setting_setting_label_wifi_link = lv_label_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_setting_label_wifi_link, 200, 143);
    lv_obj_set_size(ui->screen_setting_setting_label_wifi_link, 400, 32);
    lv_label_set_text(ui->screen_setting_setting_label_wifi_link, "未连接");
    lv_label_set_long_mode(ui->screen_setting_setting_label_wifi_link, LV_LABEL_LONG_WRAP);

    //Write style for screen_setting_setting_label_wifi_link, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_setting_setting_label_wifi_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_setting_label_wifi_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_setting_setting_label_wifi_link, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_setting_setting_label_wifi_link, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_setting_setting_label_wifi_link, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_setting_setting_label_wifi_link, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_setting_setting_label_wifi_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_setting_setting_label_wifi_link, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_setting_setting_label_wifi_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_setting_setting_label_wifi_link, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_setting_setting_label_wifi_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_setting_setting_label_wifi_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_setting_setting_label_wifi_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_setting_label_wifi_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_setting_list_wifi
    ui->screen_setting_setting_list_wifi = lv_list_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_setting_list_wifi, 45, 205);
    lv_obj_set_size(ui->screen_setting_setting_list_wifi, 700, 250);
    lv_obj_set_scrollbar_mode(ui->screen_setting_setting_list_wifi, LV_SCROLLBAR_MODE_ON);

    //Write style state: LV_STATE_DEFAULT for &style_screen_setting_setting_list_wifi_main_main_default
    static lv_style_t style_screen_setting_setting_list_wifi_main_main_default;
    ui_init_style(&style_screen_setting_setting_list_wifi_main_main_default);

    lv_style_set_pad_top(&style_screen_setting_setting_list_wifi_main_main_default, 5);
    lv_style_set_pad_left(&style_screen_setting_setting_list_wifi_main_main_default, 5);
    lv_style_set_pad_right(&style_screen_setting_setting_list_wifi_main_main_default, 5);
    lv_style_set_pad_bottom(&style_screen_setting_setting_list_wifi_main_main_default, 5);
    lv_style_set_bg_opa(&style_screen_setting_setting_list_wifi_main_main_default, 255);
    lv_style_set_bg_color(&style_screen_setting_setting_list_wifi_main_main_default, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_dir(&style_screen_setting_setting_list_wifi_main_main_default, LV_GRAD_DIR_NONE);
    lv_style_set_border_width(&style_screen_setting_setting_list_wifi_main_main_default, 3);
    lv_style_set_border_opa(&style_screen_setting_setting_list_wifi_main_main_default, 255);
    lv_style_set_border_color(&style_screen_setting_setting_list_wifi_main_main_default, lv_color_hex(0x4497ff));
    lv_style_set_border_side(&style_screen_setting_setting_list_wifi_main_main_default, LV_BORDER_SIDE_FULL);
    lv_style_set_radius(&style_screen_setting_setting_list_wifi_main_main_default, 15);
    lv_style_set_shadow_width(&style_screen_setting_setting_list_wifi_main_main_default, 0);
    lv_obj_add_style(ui->screen_setting_setting_list_wifi, &style_screen_setting_setting_list_wifi_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_DEFAULT for &style_screen_setting_setting_list_wifi_main_scrollbar_default
    static lv_style_t style_screen_setting_setting_list_wifi_main_scrollbar_default;
    ui_init_style(&style_screen_setting_setting_list_wifi_main_scrollbar_default);

    lv_style_set_radius(&style_screen_setting_setting_list_wifi_main_scrollbar_default, 100);
    lv_style_set_bg_opa(&style_screen_setting_setting_list_wifi_main_scrollbar_default, 91);
    lv_style_set_bg_color(&style_screen_setting_setting_list_wifi_main_scrollbar_default, lv_color_hex(0x868686));
    lv_style_set_bg_grad_dir(&style_screen_setting_setting_list_wifi_main_scrollbar_default, LV_GRAD_DIR_NONE);
    lv_obj_add_style(ui->screen_setting_setting_list_wifi, &style_screen_setting_setting_list_wifi_main_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_DEFAULT for &style_screen_setting_setting_list_wifi_extra_btns_main_default
    static lv_style_t style_screen_setting_setting_list_wifi_extra_btns_main_default;
    ui_init_style(&style_screen_setting_setting_list_wifi_extra_btns_main_default);

    lv_style_set_pad_top(&style_screen_setting_setting_list_wifi_extra_btns_main_default, 5);
    lv_style_set_pad_left(&style_screen_setting_setting_list_wifi_extra_btns_main_default, 5);
    lv_style_set_pad_right(&style_screen_setting_setting_list_wifi_extra_btns_main_default, 5);
    lv_style_set_pad_bottom(&style_screen_setting_setting_list_wifi_extra_btns_main_default, 5);
    lv_style_set_border_width(&style_screen_setting_setting_list_wifi_extra_btns_main_default, 2);
    lv_style_set_border_opa(&style_screen_setting_setting_list_wifi_extra_btns_main_default, 255);
    lv_style_set_border_color(&style_screen_setting_setting_list_wifi_extra_btns_main_default, lv_color_hex(0x2fdaff));
    lv_style_set_border_side(&style_screen_setting_setting_list_wifi_extra_btns_main_default, LV_BORDER_SIDE_FULL);
    lv_style_set_text_color(&style_screen_setting_setting_list_wifi_extra_btns_main_default, lv_color_hex(0x000000));
    lv_style_set_text_font(&style_screen_setting_setting_list_wifi_extra_btns_main_default, &lv_font_ZiTiQuanWeiJunHeiW22_20);
    lv_style_set_text_opa(&style_screen_setting_setting_list_wifi_extra_btns_main_default, 255);
    lv_style_set_radius(&style_screen_setting_setting_list_wifi_extra_btns_main_default, 7);
    lv_style_set_bg_opa(&style_screen_setting_setting_list_wifi_extra_btns_main_default, 255);
    lv_style_set_bg_color(&style_screen_setting_setting_list_wifi_extra_btns_main_default, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_dir(&style_screen_setting_setting_list_wifi_extra_btns_main_default, LV_GRAD_DIR_NONE);

    //Write style state: LV_STATE_DEFAULT for &style_screen_setting_setting_list_wifi_extra_texts_main_default
    static lv_style_t style_screen_setting_setting_list_wifi_extra_texts_main_default;
    ui_init_style(&style_screen_setting_setting_list_wifi_extra_texts_main_default);

    lv_style_set_pad_top(&style_screen_setting_setting_list_wifi_extra_texts_main_default, 5);
    lv_style_set_pad_left(&style_screen_setting_setting_list_wifi_extra_texts_main_default, 5);
    lv_style_set_pad_right(&style_screen_setting_setting_list_wifi_extra_texts_main_default, 5);
    lv_style_set_pad_bottom(&style_screen_setting_setting_list_wifi_extra_texts_main_default, 5);
    lv_style_set_border_width(&style_screen_setting_setting_list_wifi_extra_texts_main_default, 0);
    lv_style_set_text_color(&style_screen_setting_setting_list_wifi_extra_texts_main_default, lv_color_hex(0x000000));
    lv_style_set_text_font(&style_screen_setting_setting_list_wifi_extra_texts_main_default, &lv_font_ZiTiQuanWeiJunHeiW22_20);
    lv_style_set_text_opa(&style_screen_setting_setting_list_wifi_extra_texts_main_default, 255);
    lv_style_set_radius(&style_screen_setting_setting_list_wifi_extra_texts_main_default, 3);
    lv_style_set_transform_width(&style_screen_setting_setting_list_wifi_extra_texts_main_default, 0);
    lv_style_set_bg_opa(&style_screen_setting_setting_list_wifi_extra_texts_main_default, 255);
    lv_style_set_bg_color(&style_screen_setting_setting_list_wifi_extra_texts_main_default, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_dir(&style_screen_setting_setting_list_wifi_extra_texts_main_default, LV_GRAD_DIR_NONE);

    //Write codes screen_setting_setting_btn_wifi_scan
    ui->screen_setting_setting_btn_wifi_scan = lv_button_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_setting_btn_wifi_scan, 740, 5);
    lv_obj_set_size(ui->screen_setting_setting_btn_wifi_scan, 50, 50);
    ui->screen_setting_setting_btn_wifi_scan_label = lv_label_create(ui->screen_setting_setting_btn_wifi_scan);
    lv_label_set_text(ui->screen_setting_setting_btn_wifi_scan_label, "刷新");
    lv_label_set_long_mode(ui->screen_setting_setting_btn_wifi_scan_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_setting_setting_btn_wifi_scan_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_setting_setting_btn_wifi_scan, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_setting_setting_btn_wifi_scan_label, LV_PCT(100));

    //Write style for screen_setting_setting_btn_wifi_scan, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_setting_setting_btn_wifi_scan, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_setting_setting_btn_wifi_scan, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_setting_btn_wifi_scan, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_setting_btn_wifi_scan, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_setting_setting_btn_wifi_scan, &_replay_RGB565A8_50x50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_setting_setting_btn_wifi_scan, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_setting_setting_btn_wifi_scan, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_setting_setting_btn_wifi_scan, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_setting_setting_btn_wifi_scan, &lv_font_ZiTiQuanWeiJunHeiW22_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_setting_setting_btn_wifi_scan, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_setting_setting_btn_wifi_scan, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_setting_btn_wifi_break
    ui->screen_setting_setting_btn_wifi_break = lv_button_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_setting_btn_wifi_break, 660, 139);
    lv_obj_set_size(ui->screen_setting_setting_btn_wifi_break, 100, 40);
    ui->screen_setting_setting_btn_wifi_break_label = lv_label_create(ui->screen_setting_setting_btn_wifi_break);
    lv_label_set_text(ui->screen_setting_setting_btn_wifi_break_label, "断开");
    lv_label_set_long_mode(ui->screen_setting_setting_btn_wifi_break_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_setting_setting_btn_wifi_break_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_setting_setting_btn_wifi_break, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_setting_setting_btn_wifi_break_label, LV_PCT(100));

    //Write style for screen_setting_setting_btn_wifi_break, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_setting_setting_btn_wifi_break, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting_setting_btn_wifi_break, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting_setting_btn_wifi_break, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_setting_setting_btn_wifi_break, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_setting_setting_btn_wifi_break, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_setting_setting_btn_wifi_break, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_setting_setting_btn_wifi_break, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_setting_btn_wifi_break, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_setting_btn_wifi_break, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_setting_setting_btn_wifi_break, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_setting_setting_btn_wifi_break, &lv_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_setting_setting_btn_wifi_break, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_setting_setting_btn_wifi_break, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_cont_pwd_mask
    ui->screen_setting_cont_pwd_mask = lv_obj_create(ui->screen_setting);
    lv_obj_set_pos(ui->screen_setting_cont_pwd_mask, 0, 0);
    lv_obj_set_size(ui->screen_setting_cont_pwd_mask, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_setting_cont_pwd_mask, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_flag(ui->screen_setting_cont_pwd_mask, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ui->screen_setting_cont_pwd_mask, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ui->screen_setting_cont_pwd_mask, LV_OBJ_FLAG_CLICKABLE);

    //Write style for screen_setting_cont_pwd_mask, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_setting_cont_pwd_mask, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_cont_pwd_mask, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_setting_cont_pwd_mask, 129, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting_cont_pwd_mask, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting_cont_pwd_mask, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_setting_cont_pwd_mask, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_setting_cont_pwd_mask, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_setting_cont_pwd_mask, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_setting_cont_pwd_mask, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_cont_pwd_mask, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_cont_password
    ui->screen_setting_cont_password = lv_obj_create(ui->screen_setting_cont_pwd_mask);
    lv_obj_set_pos(ui->screen_setting_cont_password, 198, 40);
    lv_obj_set_size(ui->screen_setting_cont_password, 400, 200);
    lv_obj_set_scrollbar_mode(ui->screen_setting_cont_password, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_setting_cont_password, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_setting_cont_password, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_setting_cont_password, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_setting_cont_password, lv_color_hex(0x454545), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_setting_cont_password, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_cont_password, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_setting_cont_password, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting_cont_password, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting_cont_password, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_setting_cont_password, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_setting_cont_password, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_setting_cont_password, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_setting_cont_password, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_cont_password, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_ta_password_input
    ui->screen_setting_ta_password_input = lv_textarea_create(ui->screen_setting_cont_password);
    lv_obj_set_pos(ui->screen_setting_ta_password_input, 22, 86);
    lv_obj_set_size(ui->screen_setting_ta_password_input, 340, 40);
    lv_textarea_set_text(ui->screen_setting_ta_password_input, "");
    lv_textarea_set_placeholder_text(ui->screen_setting_ta_password_input, "请输入密码");
    lv_textarea_set_password_bullet(ui->screen_setting_ta_password_input, "*");
    lv_textarea_set_password_mode(ui->screen_setting_ta_password_input, false);
    lv_textarea_set_one_line(ui->screen_setting_ta_password_input, false);
    lv_textarea_set_accepted_chars(ui->screen_setting_ta_password_input, "");
    lv_textarea_set_max_length(ui->screen_setting_ta_password_input, 50);
#if LV_USE_KEYBOARD
    lv_obj_add_event_cb(ui->screen_setting_ta_password_input, ta_event_cb, LV_EVENT_ALL, ui->g_kb_top_layer);
#endif

    //Write style for screen_setting_ta_password_input, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_setting_ta_password_input, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_setting_ta_password_input, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_setting_ta_password_input, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_setting_ta_password_input, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_setting_ta_password_input, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_setting_ta_password_input, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting_ta_password_input, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting_ta_password_input, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_setting_ta_password_input, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_setting_ta_password_input, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_setting_ta_password_input, lv_color_hex(0x5da9ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_setting_ta_password_input, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_ta_password_input, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_setting_ta_password_input, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_setting_ta_password_input, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_setting_ta_password_input, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_ta_password_input, 4, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_setting_ta_password_input, Part: LV_PART_TEXTAREA_PLACEHOLDER, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_font(ui->screen_setting_ta_password_input, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_TEXTAREA_PLACEHOLDER|LV_STATE_DEFAULT);

    //Write style for screen_setting_ta_password_input, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_setting_ta_password_input, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting_ta_password_input, lv_color_hex(0x2195f6), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting_ta_password_input, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_ta_password_input, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

    //Write codes screen_setting_password_wifi_id
    ui->screen_setting_password_wifi_id = lv_label_create(ui->screen_setting_cont_password);
    lv_obj_set_pos(ui->screen_setting_password_wifi_id, 0, 26);
    lv_obj_set_size(ui->screen_setting_password_wifi_id, 390, 40);
    lv_label_set_text(ui->screen_setting_password_wifi_id, "wifi名称");
    lv_label_set_long_mode(ui->screen_setting_password_wifi_id, LV_LABEL_LONG_WRAP);

    //Write style for screen_setting_password_wifi_id, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_setting_password_wifi_id, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_setting_password_wifi_id, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_setting_password_wifi_id, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_setting_password_wifi_id, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_password_wifi_id, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_setting_btn_password_link
    ui->screen_setting_btn_password_link = lv_button_create(ui->screen_setting_cont_password);
    lv_obj_set_pos(ui->screen_setting_btn_password_link, 117, 140);
    lv_obj_set_size(ui->screen_setting_btn_password_link, 150, 40);
    ui->screen_setting_btn_password_link_label = lv_label_create(ui->screen_setting_btn_password_link);
    lv_label_set_text(ui->screen_setting_btn_password_link_label, "连  接");
    lv_label_set_long_mode(ui->screen_setting_btn_password_link_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_setting_btn_password_link_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_setting_btn_password_link, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_setting_btn_password_link_label, LV_PCT(100));

    //Write style for screen_setting_btn_password_link, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_setting_btn_password_link, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_setting_btn_password_link, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_setting_btn_password_link, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_setting_btn_password_link, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_setting_btn_password_link, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_setting_btn_password_link, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_setting_btn_password_link, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_setting_btn_password_link, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_setting_btn_password_link, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_setting_btn_password_link, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_setting_btn_password_link, &lv_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_setting_btn_password_link, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_setting_btn_password_link, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_setting.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_setting);

    //Init events for screen.
    events_init_screen_setting(ui);
}

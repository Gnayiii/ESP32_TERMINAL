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



void setup_scr_screen_music(lv_ui *ui)
{
    //Write codes screen_music
    ui->screen_music = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_music, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_music, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_music, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_music, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_music, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_music, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_music_music_btn_return
    ui->screen_music_music_btn_return = lv_button_create(ui->screen_music);
    lv_obj_set_pos(ui->screen_music_music_btn_return, 0, 0);
    lv_obj_set_size(ui->screen_music_music_btn_return, 50, 50);
    ui->screen_music_music_btn_return_label = lv_label_create(ui->screen_music_music_btn_return);
    lv_label_set_text(ui->screen_music_music_btn_return_label, "");
    lv_label_set_long_mode(ui->screen_music_music_btn_return_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_music_music_btn_return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_music_music_btn_return, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_music_music_btn_return_label, LV_PCT(100));

    //Write style for screen_music_music_btn_return, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_music_music_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_music_music_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_music_music_btn_return, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_music_music_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_music_music_btn_return, &_return_RGB565A8_50x50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_music_music_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_music_music_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_music_music_btn_return, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_music_music_btn_return, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_music_music_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_music_music_btn_return, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_music_music_slider
    ui->screen_music_music_slider = lv_slider_create(ui->screen_music);
    lv_obj_set_pos(ui->screen_music_music_slider, 73, 64);
    lv_obj_set_size(ui->screen_music_music_slider, 15, 300);
    lv_slider_set_range(ui->screen_music_music_slider, 0, 100);
    lv_slider_set_mode(ui->screen_music_music_slider, LV_SLIDER_MODE_NORMAL);
    lv_slider_set_value(ui->screen_music_music_slider, 50, LV_ANIM_OFF);

    //Write style for screen_music_music_slider, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_music_music_slider, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_music_music_slider, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_music_music_slider, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_music_music_slider, 15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_outline_width(ui->screen_music_music_slider, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_music_music_slider, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_music_music_slider, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_music_music_slider, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_music_music_slider, lv_color_hex(0x4dcfe6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_music_music_slider, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_music_music_slider, 50, LV_PART_INDICATOR|LV_STATE_DEFAULT);

    //Write style for screen_music_music_slider, Part: LV_PART_KNOB, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_music_music_slider, 255, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_music_music_slider, lv_color_hex(0x4d7ce6), LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_music_music_slider, LV_GRAD_DIR_NONE, LV_PART_KNOB|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_music_music_slider, 50, LV_PART_KNOB|LV_STATE_DEFAULT);

    //Write codes screen_music_music_volume
    ui->screen_music_music_volume = lv_label_create(ui->screen_music);
    lv_obj_set_pos(ui->screen_music_music_volume, 30, 390);
    lv_obj_set_size(ui->screen_music_music_volume, 100, 32);
    lv_label_set_text(ui->screen_music_music_volume, "音量");
    lv_label_set_long_mode(ui->screen_music_music_volume, LV_LABEL_LONG_WRAP);

    //Write style for screen_music_music_volume, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_music_music_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_music_music_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_music_music_volume, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_music_music_volume, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_music_music_volume, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_music_music_volume, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_music_music_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_music_music_volume, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_music_music_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_music_music_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_music_music_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_music_music_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_music_music_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_music_music_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_music_music_list
    ui->screen_music_music_list = lv_list_create(ui->screen_music);
    lv_obj_set_pos(ui->screen_music_music_list, 135, 89);
    lv_obj_set_size(ui->screen_music_music_list, 600, 300);
    lv_obj_set_scrollbar_mode(ui->screen_music_music_list, LV_SCROLLBAR_MODE_ON);

    //Write style state: LV_STATE_DEFAULT for &style_screen_music_music_list_main_main_default
    static lv_style_t style_screen_music_music_list_main_main_default;
    ui_init_style(&style_screen_music_music_list_main_main_default);

    lv_style_set_pad_top(&style_screen_music_music_list_main_main_default, 5);
    lv_style_set_pad_left(&style_screen_music_music_list_main_main_default, 5);
    lv_style_set_pad_right(&style_screen_music_music_list_main_main_default, 5);
    lv_style_set_pad_bottom(&style_screen_music_music_list_main_main_default, 5);
    lv_style_set_bg_opa(&style_screen_music_music_list_main_main_default, 255);
    lv_style_set_bg_color(&style_screen_music_music_list_main_main_default, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_dir(&style_screen_music_music_list_main_main_default, LV_GRAD_DIR_NONE);
    lv_style_set_border_width(&style_screen_music_music_list_main_main_default, 4);
    lv_style_set_border_opa(&style_screen_music_music_list_main_main_default, 255);
    lv_style_set_border_color(&style_screen_music_music_list_main_main_default, lv_color_hex(0x4497ff));
    lv_style_set_border_side(&style_screen_music_music_list_main_main_default, LV_BORDER_SIDE_FULL);
    lv_style_set_radius(&style_screen_music_music_list_main_main_default, 15);
    lv_style_set_shadow_width(&style_screen_music_music_list_main_main_default, 0);
    lv_obj_add_style(ui->screen_music_music_list, &style_screen_music_music_list_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_DEFAULT for &style_screen_music_music_list_main_scrollbar_default
    static lv_style_t style_screen_music_music_list_main_scrollbar_default;
    ui_init_style(&style_screen_music_music_list_main_scrollbar_default);

    lv_style_set_radius(&style_screen_music_music_list_main_scrollbar_default, 100);
    lv_style_set_bg_opa(&style_screen_music_music_list_main_scrollbar_default, 91);
    lv_style_set_bg_color(&style_screen_music_music_list_main_scrollbar_default, lv_color_hex(0x868686));
    lv_style_set_bg_grad_dir(&style_screen_music_music_list_main_scrollbar_default, LV_GRAD_DIR_NONE);
    lv_obj_add_style(ui->screen_music_music_list, &style_screen_music_music_list_main_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

    //Write style state: LV_STATE_DEFAULT for &style_screen_music_music_list_extra_btns_main_default
    static lv_style_t style_screen_music_music_list_extra_btns_main_default;
    ui_init_style(&style_screen_music_music_list_extra_btns_main_default);

    lv_style_set_pad_top(&style_screen_music_music_list_extra_btns_main_default, 5);
    lv_style_set_pad_left(&style_screen_music_music_list_extra_btns_main_default, 5);
    lv_style_set_pad_right(&style_screen_music_music_list_extra_btns_main_default, 5);
    lv_style_set_pad_bottom(&style_screen_music_music_list_extra_btns_main_default, 5);
    lv_style_set_border_width(&style_screen_music_music_list_extra_btns_main_default, 2);
    lv_style_set_border_opa(&style_screen_music_music_list_extra_btns_main_default, 255);
    lv_style_set_border_color(&style_screen_music_music_list_extra_btns_main_default, lv_color_hex(0x2fdaff));
    lv_style_set_border_side(&style_screen_music_music_list_extra_btns_main_default, LV_BORDER_SIDE_FULL);
    lv_style_set_text_color(&style_screen_music_music_list_extra_btns_main_default, lv_color_hex(0x000000));
    lv_style_set_text_font(&style_screen_music_music_list_extra_btns_main_default, &lv_font_ZiTiQuanWeiJunHeiW22_20);
    lv_style_set_text_opa(&style_screen_music_music_list_extra_btns_main_default, 255);
    lv_style_set_radius(&style_screen_music_music_list_extra_btns_main_default, 7);
    lv_style_set_bg_opa(&style_screen_music_music_list_extra_btns_main_default, 255);
    lv_style_set_bg_color(&style_screen_music_music_list_extra_btns_main_default, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_dir(&style_screen_music_music_list_extra_btns_main_default, LV_GRAD_DIR_NONE);

    //Write style state: LV_STATE_DEFAULT for &style_screen_music_music_list_extra_texts_main_default
    static lv_style_t style_screen_music_music_list_extra_texts_main_default;
    ui_init_style(&style_screen_music_music_list_extra_texts_main_default);

    lv_style_set_pad_top(&style_screen_music_music_list_extra_texts_main_default, 5);
    lv_style_set_pad_left(&style_screen_music_music_list_extra_texts_main_default, 5);
    lv_style_set_pad_right(&style_screen_music_music_list_extra_texts_main_default, 5);
    lv_style_set_pad_bottom(&style_screen_music_music_list_extra_texts_main_default, 5);
    lv_style_set_border_width(&style_screen_music_music_list_extra_texts_main_default, 0);
    lv_style_set_text_color(&style_screen_music_music_list_extra_texts_main_default, lv_color_hex(0x000000));
    lv_style_set_text_font(&style_screen_music_music_list_extra_texts_main_default, &lv_font_ZiTiQuanWeiJunHeiW22_20);
    lv_style_set_text_opa(&style_screen_music_music_list_extra_texts_main_default, 255);
    lv_style_set_radius(&style_screen_music_music_list_extra_texts_main_default, 3);
    lv_style_set_transform_width(&style_screen_music_music_list_extra_texts_main_default, 0);
    lv_style_set_bg_opa(&style_screen_music_music_list_extra_texts_main_default, 255);
    lv_style_set_bg_color(&style_screen_music_music_list_extra_texts_main_default, lv_color_hex(0xffffff));
    lv_style_set_bg_grad_dir(&style_screen_music_music_list_extra_texts_main_default, LV_GRAD_DIR_NONE);

    //Write codes screen_music_music_label_now_name
    ui->screen_music_music_label_now_name = lv_label_create(ui->screen_music);
    lv_obj_set_pos(ui->screen_music_music_label_now_name, 135, 40);
    lv_obj_set_size(ui->screen_music_music_label_now_name, 600, 50);
    lv_label_set_text(ui->screen_music_music_label_now_name, "未播放");
    lv_label_set_long_mode(ui->screen_music_music_label_now_name, LV_LABEL_LONG_WRAP);

    //Write style for screen_music_music_label_now_name, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_music_music_label_now_name, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_music_music_label_now_name, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_music_music_label_now_name, lv_color_hex(0x4497ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_music_music_label_now_name, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_music_music_label_now_name, 15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_music_music_label_now_name, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_music_music_label_now_name, &lv_customer_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_music_music_label_now_name, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_music_music_label_now_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_music_music_label_now_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_music_music_label_now_name, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_music_music_label_now_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_music_music_label_now_name, 7, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_music_music_label_now_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_music_music_label_now_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_music_music_label_now_name, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_music_music_label_now_name, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_music_music_cont
    ui->screen_music_music_cont = lv_obj_create(ui->screen_music);
    lv_obj_set_pos(ui->screen_music_music_cont, 360, 387);
    lv_obj_set_size(ui->screen_music_music_cont, 150, 60);
    lv_obj_set_scrollbar_mode(ui->screen_music_music_cont, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_music_music_cont, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_music_music_cont, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_music_music_cont, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_music_music_cont, lv_color_hex(0x476bff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_music_music_cont, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_music_music_cont, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_music_music_cont, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_music_music_cont, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_music_music_cont, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_music_music_cont, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_music_music_cont, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_music_music_cont, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_music_music_cont, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_music_music_cont, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_music_music_btn_scan
    ui->screen_music_music_btn_scan = lv_button_create(ui->screen_music_music_cont);
    lv_obj_set_pos(ui->screen_music_music_btn_scan, 10, 2);
    lv_obj_set_size(ui->screen_music_music_btn_scan, 50, 50);
    ui->screen_music_music_btn_scan_label = lv_label_create(ui->screen_music_music_btn_scan);
    lv_label_set_text(ui->screen_music_music_btn_scan_label, "刷新");
    lv_label_set_long_mode(ui->screen_music_music_btn_scan_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_music_music_btn_scan_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_music_music_btn_scan, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_music_music_btn_scan_label, LV_PCT(100));

    //Write style for screen_music_music_btn_scan, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_music_music_btn_scan, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_music_music_btn_scan, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_music_music_btn_scan, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_music_music_btn_scan, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_music_music_btn_scan, &_replay_RGB565A8_50x50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_music_music_btn_scan, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_music_music_btn_scan, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_music_music_btn_scan, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_music_music_btn_scan, &lv_font_ZiTiQuanWeiJunHeiW22_12, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_music_music_btn_scan, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_music_music_btn_scan, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_music_music_btn_start
    ui->screen_music_music_btn_start = lv_button_create(ui->screen_music_music_cont);
    lv_obj_set_pos(ui->screen_music_music_btn_start, 90, 2);
    lv_obj_set_size(ui->screen_music_music_btn_start, 50, 50);
    ui->screen_music_music_btn_start_label = lv_label_create(ui->screen_music_music_btn_start);
    lv_label_set_text(ui->screen_music_music_btn_start_label, "");
    lv_label_set_long_mode(ui->screen_music_music_btn_start_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_music_music_btn_start_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_music_music_btn_start, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_music_music_btn_start_label, LV_PCT(100));

    //Write style for screen_music_music_btn_start, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_music_music_btn_start, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_music_music_btn_start, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_music_music_btn_start, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_music_music_btn_start, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_music_music_btn_start, &_play_RGB565A8_50x50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_music_music_btn_start, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_music_music_btn_start, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_music_music_btn_start, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_music_music_btn_start, &lv_font_ZiTiQuanWeiJunHeiW22_11, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_music_music_btn_start, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_music_music_btn_start, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_music.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_music);

    //Init events for screen.
    events_init_screen_music(ui);
}

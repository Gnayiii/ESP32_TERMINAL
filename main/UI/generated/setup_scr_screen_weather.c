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



void setup_scr_screen_weather(lv_ui *ui)
{
    //Write codes screen_weather
    ui->screen_weather = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_weather, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_weather, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_weather, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_weather, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_weather, lv_color_hex(0xf9f5d5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_weather, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_lable_today_num
    ui->screen_weather_weather_lable_today_num = lv_label_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_lable_today_num, 30, 400);
    lv_obj_set_size(ui->screen_weather_weather_lable_today_num, 140, 40);
    lv_label_set_text(ui->screen_weather_weather_lable_today_num, "24~30°C");
    lv_label_set_long_mode(ui->screen_weather_weather_lable_today_num, LV_LABEL_LONG_WRAP);

    //Write style for screen_weather_weather_lable_today_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_weather_weather_lable_today_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_weather_weather_lable_today_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_weather_weather_lable_today_num, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_weather_weather_lable_today_num, &lv_customer_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_weather_weather_lable_today_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_weather_weather_lable_today_num, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_weather_weather_lable_today_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_weather_weather_lable_today_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_weather_weather_lable_today_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_weather_weather_lable_today_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_weather_weather_lable_today_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_weather_weather_lable_today_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_weather_weather_lable_today_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_weather_weather_lable_today_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_lable_today
    ui->screen_weather_weather_lable_today = lv_label_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_lable_today, 30, 190);
    lv_obj_set_size(ui->screen_weather_weather_lable_today, 140, 40);
    lv_label_set_text(ui->screen_weather_weather_lable_today, "今 日");
    lv_label_set_long_mode(ui->screen_weather_weather_lable_today, LV_LABEL_LONG_WRAP);

    //Write style for screen_weather_weather_lable_today, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_weather_weather_lable_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_weather_weather_lable_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_weather_weather_lable_today, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_weather_weather_lable_today, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_weather_weather_lable_today, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_weather_weather_lable_today, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_weather_weather_lable_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_weather_weather_lable_today, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_weather_weather_lable_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_weather_weather_lable_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_weather_weather_lable_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_weather_weather_lable_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_weather_weather_lable_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_weather_weather_lable_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_img_today
    ui->screen_weather_weather_img_today = lv_image_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_img_today, 40, 250);
    lv_obj_set_size(ui->screen_weather_weather_img_today, 120, 120);
    lv_obj_add_flag(ui->screen_weather_weather_img_today, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_weather_weather_img_today, &_sun_RGB565A8_120x120);
    lv_image_set_pivot(ui->screen_weather_weather_img_today, 50,50);
    lv_image_set_rotation(ui->screen_weather_weather_img_today, 0);

    //Write style for screen_weather_weather_img_today, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_weather_weather_img_today, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_weather_weather_img_today, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_lable_tomorrow_num
    ui->screen_weather_weather_lable_tomorrow_num = lv_label_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_lable_tomorrow_num, 340, 400);
    lv_obj_set_size(ui->screen_weather_weather_lable_tomorrow_num, 140, 40);
    lv_label_set_text(ui->screen_weather_weather_lable_tomorrow_num, "15~20°C");
    lv_label_set_long_mode(ui->screen_weather_weather_lable_tomorrow_num, LV_LABEL_LONG_WRAP);

    //Write style for screen_weather_weather_lable_tomorrow_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_weather_weather_lable_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_weather_weather_lable_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_weather_weather_lable_tomorrow_num, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_weather_weather_lable_tomorrow_num, &lv_customer_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_weather_weather_lable_tomorrow_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_weather_weather_lable_tomorrow_num, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_weather_weather_lable_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_weather_weather_lable_tomorrow_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_weather_weather_lable_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_weather_weather_lable_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_weather_weather_lable_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_weather_weather_lable_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_weather_weather_lable_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_weather_weather_lable_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_lable_tomorrow
    ui->screen_weather_weather_lable_tomorrow = lv_label_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_lable_tomorrow, 340, 190);
    lv_obj_set_size(ui->screen_weather_weather_lable_tomorrow, 140, 40);
    lv_label_set_text(ui->screen_weather_weather_lable_tomorrow, "明 日");
    lv_label_set_long_mode(ui->screen_weather_weather_lable_tomorrow, LV_LABEL_LONG_WRAP);

    //Write style for screen_weather_weather_lable_tomorrow, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_weather_weather_lable_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_weather_weather_lable_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_weather_weather_lable_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_weather_weather_lable_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_weather_weather_lable_tomorrow, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_weather_weather_lable_tomorrow, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_weather_weather_lable_tomorrow, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_weather_weather_lable_tomorrow, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_weather_weather_lable_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_weather_weather_lable_tomorrow, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_weather_weather_lable_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_weather_weather_lable_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_weather_weather_lable_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_weather_weather_lable_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_img_tomorrow
    ui->screen_weather_weather_img_tomorrow = lv_image_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_img_tomorrow, 350, 250);
    lv_obj_set_size(ui->screen_weather_weather_img_tomorrow, 120, 120);
    lv_obj_add_flag(ui->screen_weather_weather_img_tomorrow, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_weather_weather_img_tomorrow, &_rain_RGB565A8_120x120);
    lv_image_set_pivot(ui->screen_weather_weather_img_tomorrow, 50,50);
    lv_image_set_rotation(ui->screen_weather_weather_img_tomorrow, 0);

    //Write style for screen_weather_weather_img_tomorrow, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_weather_weather_img_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_weather_weather_img_tomorrow, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_lable_after_tomorrow_num
    ui->screen_weather_weather_lable_after_tomorrow_num = lv_label_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_lable_after_tomorrow_num, 650, 400);
    lv_obj_set_size(ui->screen_weather_weather_lable_after_tomorrow_num, 140, 40);
    lv_label_set_text(ui->screen_weather_weather_lable_after_tomorrow_num, "20~25°C");
    lv_label_set_long_mode(ui->screen_weather_weather_lable_after_tomorrow_num, LV_LABEL_LONG_WRAP);

    //Write style for screen_weather_weather_lable_after_tomorrow_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_weather_weather_lable_after_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_weather_weather_lable_after_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_weather_weather_lable_after_tomorrow_num, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_weather_weather_lable_after_tomorrow_num, &lv_customer_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_weather_weather_lable_after_tomorrow_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_weather_weather_lable_after_tomorrow_num, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_weather_weather_lable_after_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_weather_weather_lable_after_tomorrow_num, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_weather_weather_lable_after_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_weather_weather_lable_after_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_weather_weather_lable_after_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_weather_weather_lable_after_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_weather_weather_lable_after_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_weather_weather_lable_after_tomorrow_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_lable_after_tomorrow
    ui->screen_weather_weather_lable_after_tomorrow = lv_label_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_lable_after_tomorrow, 650, 190);
    lv_obj_set_size(ui->screen_weather_weather_lable_after_tomorrow, 140, 40);
    lv_label_set_text(ui->screen_weather_weather_lable_after_tomorrow, "后 日");
    lv_label_set_long_mode(ui->screen_weather_weather_lable_after_tomorrow, LV_LABEL_LONG_WRAP);

    //Write style for screen_weather_weather_lable_after_tomorrow, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_weather_weather_lable_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_weather_weather_lable_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_weather_weather_lable_after_tomorrow, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_weather_weather_lable_after_tomorrow, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_weather_weather_lable_after_tomorrow, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_weather_weather_lable_after_tomorrow, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_weather_weather_lable_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_weather_weather_lable_after_tomorrow, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_weather_weather_lable_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_weather_weather_lable_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_weather_weather_lable_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_weather_weather_lable_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_weather_weather_lable_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_weather_weather_lable_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_img_after_tomorrow
    ui->screen_weather_weather_img_after_tomorrow = lv_image_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_img_after_tomorrow, 660, 250);
    lv_obj_set_size(ui->screen_weather_weather_img_after_tomorrow, 120, 120);
    lv_obj_add_flag(ui->screen_weather_weather_img_after_tomorrow, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_weather_weather_img_after_tomorrow, &_clouds_RGB565A8_120x120);
    lv_image_set_pivot(ui->screen_weather_weather_img_after_tomorrow, 50,50);
    lv_image_set_rotation(ui->screen_weather_weather_img_after_tomorrow, 0);

    //Write style for screen_weather_weather_img_after_tomorrow, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_weather_weather_img_after_tomorrow, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_weather_weather_img_after_tomorrow, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_title
    ui->screen_weather_weather_title = lv_label_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_title, 5, 70);
    lv_obj_set_size(ui->screen_weather_weather_title, 790, 70);
    lv_label_set_text(ui->screen_weather_weather_title, "天气预报");
    lv_label_set_long_mode(ui->screen_weather_weather_title, LV_LABEL_LONG_WRAP);

    //Write style for screen_weather_weather_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_weather_weather_title, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_weather_weather_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_weather_weather_title, lv_color_hex(0x67bbff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_weather_weather_title, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_weather_weather_title, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_weather_weather_title, lv_color_hex(0xfa68ba), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_weather_weather_title, &lv_font_ZiTiQuanWeiJunHeiW22_50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_weather_weather_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_weather_weather_title, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_weather_weather_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_weather_weather_title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_weather_weather_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_weather_weather_title, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_weather_weather_title, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_weather_weather_title, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_weather_weather_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_weather_weather_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_weather_weather_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_weather_weather_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_btn_return
    ui->screen_weather_weather_btn_return = lv_button_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_btn_return, 0, 0);
    lv_obj_set_size(ui->screen_weather_weather_btn_return, 50, 50);
    ui->screen_weather_weather_btn_return_label = lv_label_create(ui->screen_weather_weather_btn_return);
    lv_label_set_text(ui->screen_weather_weather_btn_return_label, "");
    lv_label_set_long_mode(ui->screen_weather_weather_btn_return_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_weather_weather_btn_return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_weather_weather_btn_return, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_weather_weather_btn_return_label, LV_PCT(100));

    //Write style for screen_weather_weather_btn_return, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_weather_weather_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_weather_weather_btn_return, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_weather_weather_btn_return, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_weather_weather_btn_return, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_weather_weather_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_weather_weather_btn_return, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_weather_weather_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_weather_weather_btn_return, &_return_RGB565A8_50x50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_weather_weather_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_weather_weather_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_weather_weather_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_weather_weather_label_city
    ui->screen_weather_weather_label_city = lv_label_create(ui->screen_weather);
    lv_obj_set_pos(ui->screen_weather_weather_label_city, 685, 10);
    lv_obj_set_size(ui->screen_weather_weather_label_city, 110, 40);
    lv_label_set_text(ui->screen_weather_weather_label_city, "未知");
    lv_label_set_long_mode(ui->screen_weather_weather_label_city, LV_LABEL_LONG_WRAP);

    //Write style for screen_weather_weather_label_city, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_weather_weather_label_city, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_weather_weather_label_city, &lv_customer_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_weather_weather_label_city, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_weather_weather_label_city, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_weather_weather_label_city, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_weather.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_weather);

    //Init events for screen.
    events_init_screen_weather(ui);
}

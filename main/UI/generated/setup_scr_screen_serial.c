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



void setup_scr_screen_serial(lv_ui *ui)
{
    //Write codes screen_serial
    ui->screen_serial = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_serial, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_serial, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_serial, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_serial, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_serial, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_serial, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_serial_serial_btn_return
    ui->screen_serial_serial_btn_return = lv_button_create(ui->screen_serial);
    lv_obj_set_pos(ui->screen_serial_serial_btn_return, 0, 0);
    lv_obj_set_size(ui->screen_serial_serial_btn_return, 50, 50);
    ui->screen_serial_serial_btn_return_label = lv_label_create(ui->screen_serial_serial_btn_return);
    lv_label_set_text(ui->screen_serial_serial_btn_return_label, "");
    lv_label_set_long_mode(ui->screen_serial_serial_btn_return_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_serial_serial_btn_return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_serial_serial_btn_return, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_serial_serial_btn_return_label, LV_PCT(100));

    //Write style for screen_serial_serial_btn_return, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_serial_serial_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_serial_serial_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_serial_serial_btn_return, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_serial_serial_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_serial_serial_btn_return, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_serial_serial_btn_return, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_serial_serial_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_serial_serial_btn_return, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_serial_serial_btn_return, &_return_RGB565A8_50x50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_serial_serial_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_serial_serial_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_serial_serial_ta_tx
    ui->screen_serial_serial_ta_tx = lv_textarea_create(ui->screen_serial);
    lv_obj_set_pos(ui->screen_serial_serial_ta_tx, 74, 16);
    lv_obj_set_size(ui->screen_serial_serial_ta_tx, 556, 140);
    lv_textarea_set_text(ui->screen_serial_serial_ta_tx, "");
    lv_textarea_set_placeholder_text(ui->screen_serial_serial_ta_tx, "输入区");
    lv_textarea_set_password_bullet(ui->screen_serial_serial_ta_tx, "*");
    lv_textarea_set_password_mode(ui->screen_serial_serial_ta_tx, false);
    lv_textarea_set_one_line(ui->screen_serial_serial_ta_tx, false);
    lv_textarea_set_accepted_chars(ui->screen_serial_serial_ta_tx, "");
    lv_textarea_set_max_length(ui->screen_serial_serial_ta_tx, 1000);
#if LV_USE_KEYBOARD
    lv_obj_add_event_cb(ui->screen_serial_serial_ta_tx, ta_event_cb, LV_EVENT_ALL, ui->g_kb_top_layer);
#endif

    //Write style for screen_serial_serial_ta_tx, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_serial_serial_ta_tx, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_serial_serial_ta_tx, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_serial_serial_ta_tx, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_serial_serial_ta_tx, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_serial_serial_ta_tx, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_serial_serial_ta_tx, lv_color_hex(0xff559d), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_serial_serial_ta_tx, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_serial_serial_ta_tx, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_serial_serial_ta_tx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_serial_serial_ta_tx, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_serial_serial_ta_tx, &lv_customer_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_serial_serial_ta_tx, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_serial_serial_ta_tx, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_serial_serial_ta_tx, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_serial_serial_ta_tx, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_serial_serial_ta_tx, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_serial_serial_ta_tx, 4, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_serial_serial_ta_tx, Part: LV_PART_TEXTAREA_PLACEHOLDER, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_font(ui->screen_serial_serial_ta_tx, &lv_customer_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_TEXTAREA_PLACEHOLDER|LV_STATE_DEFAULT);

    //Write style for screen_serial_serial_ta_tx, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_serial_serial_ta_tx, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_serial_serial_ta_tx, lv_color_hex(0x2195f6), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_serial_serial_ta_tx, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_serial_serial_ta_tx, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

    //Write codes screen_serial_serial_btn_sent
    ui->screen_serial_serial_btn_sent = lv_button_create(ui->screen_serial);
    lv_obj_set_pos(ui->screen_serial_serial_btn_sent, 656, 50);
    lv_obj_set_size(ui->screen_serial_serial_btn_sent, 70, 70);
    ui->screen_serial_serial_btn_sent_label = lv_label_create(ui->screen_serial_serial_btn_sent);
    lv_label_set_text(ui->screen_serial_serial_btn_sent_label, "发 送");
    lv_label_set_long_mode(ui->screen_serial_serial_btn_sent_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_serial_serial_btn_sent_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_serial_serial_btn_sent, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_serial_serial_btn_sent_label, LV_PCT(100));

    //Write style for screen_serial_serial_btn_sent, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_serial_serial_btn_sent, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_serial_serial_btn_sent, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_serial_serial_btn_sent, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_serial_serial_btn_sent, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_serial_serial_btn_sent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_serial_serial_btn_sent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_serial_serial_btn_sent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_serial_serial_btn_sent, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_serial_serial_btn_sent, &_sent_RGB565A8_70x70, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_serial_serial_btn_sent, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_serial_serial_btn_sent, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_serial_serial_ta_rx
    ui->screen_serial_serial_ta_rx = lv_textarea_create(ui->screen_serial);
    lv_obj_set_pos(ui->screen_serial_serial_ta_rx, 154, 176);
    lv_obj_set_size(ui->screen_serial_serial_ta_rx, 600, 280);
    lv_obj_add_flag(ui->screen_serial_serial_ta_rx, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(ui->screen_serial_serial_ta_rx, LV_OBJ_FLAG_CLICKABLE);
    lv_textarea_set_text(ui->screen_serial_serial_ta_rx, "");
    lv_textarea_set_placeholder_text(ui->screen_serial_serial_ta_rx, "接收区");
    lv_textarea_set_password_bullet(ui->screen_serial_serial_ta_rx, "*");
    lv_textarea_set_password_mode(ui->screen_serial_serial_ta_rx, false);
    lv_textarea_set_one_line(ui->screen_serial_serial_ta_rx, false);
    lv_textarea_set_accepted_chars(ui->screen_serial_serial_ta_rx, "");
    lv_textarea_set_max_length(ui->screen_serial_serial_ta_rx, 3000);
#if LV_USE_KEYBOARD
    lv_obj_add_event_cb(ui->screen_serial_serial_ta_rx, ta_event_cb, LV_EVENT_ALL, ui->g_kb_top_layer);
#endif

    //Write style for screen_serial_serial_ta_rx, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_serial_serial_ta_rx, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_serial_serial_ta_rx, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_serial_serial_ta_rx, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_serial_serial_ta_rx, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_serial_serial_ta_rx, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_serial_serial_ta_rx, lv_color_hex(0xdf55ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_serial_serial_ta_rx, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_serial_serial_ta_rx, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_serial_serial_ta_rx, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_serial_serial_ta_rx, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_serial_serial_ta_rx, &lv_customer_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_serial_serial_ta_rx, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_serial_serial_ta_rx, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_serial_serial_ta_rx, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_serial_serial_ta_rx, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_serial_serial_ta_rx, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_serial_serial_ta_rx, 4, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_serial_serial_ta_rx, Part: LV_PART_TEXTAREA_PLACEHOLDER, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_font(ui->screen_serial_serial_ta_rx, &lv_customer_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_TEXTAREA_PLACEHOLDER|LV_STATE_DEFAULT);

    //Write style for screen_serial_serial_ta_rx, Part: LV_PART_SCROLLBAR, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_serial_serial_ta_rx, 255, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_serial_serial_ta_rx, lv_color_hex(0x2195f6), LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_serial_serial_ta_rx, LV_GRAD_DIR_NONE, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_serial_serial_ta_rx, 0, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

    //Write codes screen_serial_serial_btn_clear
    ui->screen_serial_serial_btn_clear = lv_button_create(ui->screen_serial);
    lv_obj_set_pos(ui->screen_serial_serial_btn_clear, 50, 280);
    lv_obj_set_size(ui->screen_serial_serial_btn_clear, 70, 70);
    ui->screen_serial_serial_btn_clear_label = lv_label_create(ui->screen_serial_serial_btn_clear);
    lv_label_set_text(ui->screen_serial_serial_btn_clear_label, "清 除");
    lv_label_set_long_mode(ui->screen_serial_serial_btn_clear_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_serial_serial_btn_clear_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_serial_serial_btn_clear, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_serial_serial_btn_clear_label, LV_PCT(100));

    //Write style for screen_serial_serial_btn_clear, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_serial_serial_btn_clear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_serial_serial_btn_clear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_serial_serial_btn_clear, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_serial_serial_btn_clear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_serial_serial_btn_clear, &_transfer_RGB565A8_70x70, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_serial_serial_btn_clear, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_serial_serial_btn_clear, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_serial_serial_btn_clear, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_serial_serial_btn_clear, &lv_font_ZiTiQuanWeiJunHeiW22_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_serial_serial_btn_clear, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_serial_serial_btn_clear, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_serial.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_serial);

    //Init events for screen.
    events_init_screen_serial(ui);
}

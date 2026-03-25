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



void setup_scr_screen_about(lv_ui *ui)
{
    //Write codes screen_about
    ui->screen_about = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_about, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_about, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_about, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_about, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_about, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_about, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_about_btn_return
    ui->screen_about_about_btn_return = lv_button_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_about_btn_return, 0, 0);
    lv_obj_set_size(ui->screen_about_about_btn_return, 50, 50);
    ui->screen_about_about_btn_return_label = lv_label_create(ui->screen_about_about_btn_return);
    lv_label_set_text(ui->screen_about_about_btn_return_label, "");
    lv_label_set_long_mode(ui->screen_about_about_btn_return_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_about_about_btn_return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_about_about_btn_return, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_about_about_btn_return_label, LV_PCT(100));

    //Write style for screen_about_about_btn_return, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_about_about_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_about_about_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_about_btn_return, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_about_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_about_about_btn_return, &_return_RGB565A8_50x50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_about_about_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_about_about_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_about_btn_return, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_about_btn_return, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_about_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_about_btn_return, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_me
    ui->screen_about_img_me = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_me, 28, 50);
    lv_obj_set_size(ui->screen_about_img_me, 140, 140);
    lv_obj_add_flag(ui->screen_about_img_me, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_me, &_EPC_O_RGB565A8_140x140);
    lv_image_set_pivot(ui->screen_about_img_me, 50,50);
    lv_image_set_rotation(ui->screen_about_img_me, 0);

    //Write style for screen_about_img_me, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_me, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_me, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_qr_code
    ui->screen_about_img_qr_code = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_qr_code, 23, 249);
    lv_obj_set_size(ui->screen_about_img_qr_code, 150, 150);
    lv_obj_add_flag(ui->screen_about_img_qr_code, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_qr_code, &_bilibili_RGB565A8_150x150);
    lv_image_set_pivot(ui->screen_about_img_qr_code, 50,50);
    lv_image_set_rotation(ui->screen_about_img_qr_code, 0);

    //Write style for screen_about_img_qr_code, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_qr_code, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_qr_code, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_bilibili_1
    ui->screen_about_img_bilibili_1 = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_bilibili_1, 38, 190);
    lv_obj_set_size(ui->screen_about_img_bilibili_1, 50, 50);
    lv_obj_add_flag(ui->screen_about_img_bilibili_1, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_bilibili_1, &_bilibili_1_RGB565A8_50x50);
    lv_image_set_pivot(ui->screen_about_img_bilibili_1, 50,50);
    lv_image_set_rotation(ui->screen_about_img_bilibili_1, 0);

    //Write style for screen_about_img_bilibili_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_bilibili_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_bilibili_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_collect
    ui->screen_about_img_collect = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_collect, 136, 408);
    lv_obj_set_size(ui->screen_about_img_collect, 30, 30);
    lv_obj_add_flag(ui->screen_about_img_collect, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_collect, &_collect_RGB565A8_30x30);
    lv_image_set_pivot(ui->screen_about_img_collect, 50,50);
    lv_image_set_rotation(ui->screen_about_img_collect, 0);

    //Write style for screen_about_img_collect, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_collect, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_collect, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_coin
    ui->screen_about_img_coin = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_coin, 84, 408);
    lv_obj_set_size(ui->screen_about_img_coin, 30, 30);
    lv_obj_add_flag(ui->screen_about_img_coin, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_coin, &_coin_RGB565A8_30x30);
    lv_image_set_pivot(ui->screen_about_img_coin, 50,50);
    lv_image_set_rotation(ui->screen_about_img_coin, 0);

    //Write style for screen_about_img_coin, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_coin, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_coin, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_like
    ui->screen_about_img_like = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_like, 32, 408);
    lv_obj_set_size(ui->screen_about_img_like, 30, 30);
    lv_obj_add_flag(ui->screen_about_img_like, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_like, &_like_RGB565A8_30x30);
    lv_image_set_pivot(ui->screen_about_img_like, 50,50);
    lv_image_set_rotation(ui->screen_about_img_like, 0);

    //Write style for screen_about_img_like, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_like, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_like, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_gui_guider
    ui->screen_about_img_gui_guider = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_gui_guider, 711, 157);
    lv_obj_set_size(ui->screen_about_img_gui_guider, 50, 50);
    lv_obj_add_flag(ui->screen_about_img_gui_guider, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_gui_guider, &_gui_guider_RGB565A8_50x50);
    lv_image_set_pivot(ui->screen_about_img_gui_guider, 50,50);
    lv_image_set_rotation(ui->screen_about_img_gui_guider, 0);

    //Write style for screen_about_img_gui_guider, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_gui_guider, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_gui_guider, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_chatgpt
    ui->screen_about_img_chatgpt = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_chatgpt, 614, 157);
    lv_obj_set_size(ui->screen_about_img_chatgpt, 50, 50);
    lv_obj_add_flag(ui->screen_about_img_chatgpt, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_chatgpt, &_openai_RGB565A8_50x50);
    lv_image_set_pivot(ui->screen_about_img_chatgpt, 50,50);
    lv_image_set_rotation(ui->screen_about_img_chatgpt, 0);

    //Write style for screen_about_img_chatgpt, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_chatgpt, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_chatgpt, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_xunfei
    ui->screen_about_img_xunfei = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_xunfei, 517, 157);
    lv_obj_set_size(ui->screen_about_img_xunfei, 50, 50);
    lv_obj_add_flag(ui->screen_about_img_xunfei, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_xunfei, &_spark_color_RGB565A8_50x50);
    lv_image_set_pivot(ui->screen_about_img_xunfei, 50,50);
    lv_image_set_rotation(ui->screen_about_img_xunfei, 0);

    //Write style for screen_about_img_xunfei, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_xunfei, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_xunfei, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_esp_idf
    ui->screen_about_img_esp_idf = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_esp_idf, 420, 157);
    lv_obj_set_size(ui->screen_about_img_esp_idf, 50, 50);
    lv_obj_add_flag(ui->screen_about_img_esp_idf, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_esp_idf, &_esp_idf_RGB565A8_50x50);
    lv_image_set_pivot(ui->screen_about_img_esp_idf, 50,50);
    lv_image_set_rotation(ui->screen_about_img_esp_idf, 0);

    //Write style for screen_about_img_esp_idf, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_esp_idf, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_esp_idf, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_vscode
    ui->screen_about_img_vscode = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_vscode, 323, 157);
    lv_obj_set_size(ui->screen_about_img_vscode, 50, 50);
    lv_obj_add_flag(ui->screen_about_img_vscode, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_vscode, &_vscode_RGB565A8_50x50);
    lv_image_set_pivot(ui->screen_about_img_vscode, 50,50);
    lv_image_set_rotation(ui->screen_about_img_vscode, 0);

    //Write style for screen_about_img_vscode, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_vscode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_vscode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_support
    ui->screen_about_label_support = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_support, 198, 169);
    lv_obj_set_size(ui->screen_about_label_support, 135, 27);
    lv_label_set_text(ui->screen_about_label_support, "开发支持：");
    lv_label_set_long_mode(ui->screen_about_label_support, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_support, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_support, lv_color_hex(0xf77a28), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_support, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_support, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_support, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_support, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_bilibili_2
    ui->screen_about_img_bilibili_2 = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_bilibili_2, 94, 192);
    lv_obj_set_size(ui->screen_about_img_bilibili_2, 50, 50);
    lv_obj_add_flag(ui->screen_about_img_bilibili_2, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_bilibili_2, &_BILIBILI_2_RGB565A8_50x50);
    lv_image_set_pivot(ui->screen_about_img_bilibili_2, 50,50);
    lv_image_set_rotation(ui->screen_about_img_bilibili_2, 0);

    //Write style for screen_about_img_bilibili_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_bilibili_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_bilibili_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_inform
    ui->screen_about_label_inform = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_inform, 0, 445);
    lv_obj_set_size(ui->screen_about_label_inform, 800, 35);
    lv_label_set_text(ui->screen_about_label_inform, "我的QQ邮箱：3292372499@qq.com 如有问题请联系！原创制作，感谢支持！！！");
    lv_label_set_long_mode(ui->screen_about_label_inform, LV_LABEL_LONG_SCROLL_CIRCULAR);

    //Write style for screen_about_label_inform, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_inform, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_about_label_inform, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_about_label_inform, lv_color_hex(0xff1bcc), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_about_label_inform, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_inform, 8, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_inform, lv_color_hex(0xe262ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_inform, &lv_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_inform, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_inform, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_inform, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_inform, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_inform, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_inform, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_inform, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_inform, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_inform, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_inform, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_github_website
    ui->screen_about_label_github_website = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_github_website, 280, 26);
    lv_obj_set_size(ui->screen_about_label_github_website, 421, 34);
    lv_label_set_text(ui->screen_about_label_github_website, "https://github.com/Gnayiii/ESP32_TERMINAL");
    lv_label_set_long_mode(ui->screen_about_label_github_website, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_github_website, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_github_website, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_github_website, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_github_website, lv_color_hex(0x2f57cf), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_github_website, &lv_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_github_website, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_github_website, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_github_website, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_github_website, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_github_website, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_github_website, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_github_website, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_github_website, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_github_website, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_github_website, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_github
    ui->screen_about_img_github = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_github, 220, 18);
    lv_obj_set_size(ui->screen_about_img_github, 50, 50);
    lv_obj_add_flag(ui->screen_about_img_github, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_github, &_github_RGB565A8_50x50);
    lv_image_set_pivot(ui->screen_about_img_github, 50,50);
    lv_image_set_rotation(ui->screen_about_img_github, 0);

    //Write style for screen_about_img_github, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_github, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_github, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_library
    ui->screen_about_label_library = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_library, 198, 240);
    lv_obj_set_size(ui->screen_about_label_library, 557, 32);
    lv_label_set_text(ui->screen_about_label_library, "开发库：ESP-IDF + LVGL9 + FreeRTOS");
    lv_label_set_long_mode(ui->screen_about_label_library, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_library, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_library, lv_color_hex(0x0010c1), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_library, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_library, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_library, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_library, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_hardware
    ui->screen_about_label_hardware = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_hardware, 197, 290);
    lv_obj_set_size(ui->screen_about_label_hardware, 559, 32);
    lv_label_set_text(ui->screen_about_label_hardware, "硬件：ATK-DNESP32S3 + 800 * 480 RGB LCD");
    lv_label_set_long_mode(ui->screen_about_label_hardware, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_hardware, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_hardware, lv_color_hex(0x00c1b4), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_hardware, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_hardware, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_hardware, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_hardware, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_parameter
    ui->screen_about_label_parameter = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_parameter, 226, 337);
    lv_obj_set_size(ui->screen_about_label_parameter, 508, 80);
    lv_label_set_text(ui->screen_about_label_parameter, "参数：FLASH-16MB                       4.3寸\n           PSRAM-8MB                       RGB565\n           ISRAM-512KB                      40P-0.5 FPC\n  ");
    lv_label_set_long_mode(ui->screen_about_label_parameter, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_parameter, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_parameter, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_about_label_parameter, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_about_label_parameter, lv_color_hex(0x0084c1), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_about_label_parameter, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_parameter, 15, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_parameter, lv_color_hex(0xc1006c), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_parameter, &lv_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_parameter, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_parameter, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_parameter, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_parameter, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_parameter, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_parameter, 6, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_parameter, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_parameter, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_parameter, 4, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_parameter, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_chip
    ui->screen_about_label_chip = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_chip, 280, 96);
    lv_obj_set_size(ui->screen_about_label_chip, 407, 32);
    lv_label_set_text(ui->screen_about_label_chip, "ESP32S3-WOOD-N16R8");
    lv_label_set_long_mode(ui->screen_about_label_chip, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_chip, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_chip, lv_color_hex(0xc900ff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_chip, &lv_font_ZiTiQuanWeiJunHeiW22_30, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_chip, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_chip, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_img_chip
    ui->screen_about_img_chip = lv_image_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_img_chip, 220, 87);
    lv_obj_set_size(ui->screen_about_img_chip, 50, 50);
    lv_obj_add_flag(ui->screen_about_img_chip, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_about_img_chip, &_chip_RGB565A8_50x50);
    lv_image_set_pivot(ui->screen_about_img_chip, 50,50);
    lv_image_set_rotation(ui->screen_about_img_chip, 0);

    //Write style for screen_about_img_chip, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_about_img_chip, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_about_img_chip, 255, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_add_1
    ui->screen_about_label_add_1 = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_add_1, 345, 166);
    lv_obj_set_size(ui->screen_about_label_add_1, 100, 32);
    lv_label_set_text(ui->screen_about_label_add_1, "+");
    lv_label_set_long_mode(ui->screen_about_label_add_1, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_add_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_add_1, lv_color_hex(0xf77a28), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_add_1, &lv_font_ZiTiQuanWeiJunHeiW22_35, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_add_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_add_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_add_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_add_2
    ui->screen_about_label_add_2 = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_add_2, 441, 166);
    lv_obj_set_size(ui->screen_about_label_add_2, 100, 32);
    lv_label_set_text(ui->screen_about_label_add_2, "+");
    lv_label_set_long_mode(ui->screen_about_label_add_2, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_add_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_add_2, lv_color_hex(0xf77a28), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_add_2, &lv_font_ZiTiQuanWeiJunHeiW22_35, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_add_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_add_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_add_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_add_3
    ui->screen_about_label_add_3 = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_add_3, 537, 166);
    lv_obj_set_size(ui->screen_about_label_add_3, 100, 32);
    lv_label_set_text(ui->screen_about_label_add_3, "+");
    lv_label_set_long_mode(ui->screen_about_label_add_3, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_add_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_add_3, lv_color_hex(0xf77a28), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_add_3, &lv_font_ZiTiQuanWeiJunHeiW22_35, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_add_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_add_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_add_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_about_label_add_4
    ui->screen_about_label_add_4 = lv_label_create(ui->screen_about);
    lv_obj_set_pos(ui->screen_about_label_add_4, 633, 166);
    lv_obj_set_size(ui->screen_about_label_add_4, 100, 32);
    lv_label_set_text(ui->screen_about_label_add_4, "+");
    lv_label_set_long_mode(ui->screen_about_label_add_4, LV_LABEL_LONG_WRAP);

    //Write style for screen_about_label_add_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_about_label_add_4, lv_color_hex(0xf77a28), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_about_label_add_4, &lv_font_ZiTiQuanWeiJunHeiW22_35, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_about_label_add_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_about_label_add_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_about_label_add_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_about.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_about);

    //Init events for screen.
    events_init_screen_about(ui);
}

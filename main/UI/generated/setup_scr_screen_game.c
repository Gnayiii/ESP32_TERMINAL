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



void setup_scr_screen_game(lv_ui *ui)
{
    //Write codes screen_game
    ui->screen_game = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_game, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_game, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_game, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_game, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_game, lv_color_hex(0xe4dbd5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_game, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_btn_return
    ui->screen_game_game_btn_return = lv_button_create(ui->screen_game);
    lv_obj_set_pos(ui->screen_game_game_btn_return, 0, 0);
    lv_obj_set_size(ui->screen_game_game_btn_return, 50, 50);
    ui->screen_game_game_btn_return_label = lv_label_create(ui->screen_game_game_btn_return);
    lv_label_set_text(ui->screen_game_game_btn_return_label, "");
    lv_label_set_long_mode(ui->screen_game_game_btn_return_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_game_game_btn_return_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_game_game_btn_return, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_game_game_btn_return_label, LV_PCT(100));

    //Write style for screen_game_game_btn_return, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_game_game_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_game_game_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_btn_return, 5, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_game_game_btn_return, &_return_RGB565A8_50x50, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_game_game_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_game_game_btn_return, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_game_game_btn_return, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_game_game_btn_return, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_game_game_btn_return, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_game_game_btn_return, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_cont_game
    ui->screen_game_game_cont_game = lv_obj_create(ui->screen_game);
    lv_obj_set_pos(ui->screen_game_game_cont_game, 223, 104);
    lv_obj_set_size(ui->screen_game_game_cont_game, 552, 355);
    lv_obj_set_scrollbar_mode(ui->screen_game_game_cont_game, LV_SCROLLBAR_MODE_OFF);
    lv_obj_remove_flag(ui->screen_game_game_cont_game, LV_OBJ_FLAG_SCROLLABLE);

    //Write style for screen_game_game_cont_game, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_game_game_cont_game, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_game_game_cont_game, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_game_game_cont_game, lv_color_hex(0x5e2d00), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_game_game_cont_game, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_cont_game, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_game_game_cont_game, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_game_game_cont_game, lv_color_hex(0xe4cfc2), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_game_game_cont_game, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_game_game_cont_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_game_game_cont_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_game_game_cont_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_game_game_cont_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_cont_game, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_label_title
    ui->screen_game_game_label_title = lv_label_create(ui->screen_game);
    lv_obj_set_pos(ui->screen_game_game_label_title, 318, 12);
    lv_obj_set_size(ui->screen_game_game_label_title, 361, 74);
    lv_label_set_text(ui->screen_game_game_label_title, "2048");
    lv_label_set_long_mode(ui->screen_game_game_label_title, LV_LABEL_LONG_WRAP);

    //Write style for screen_game_game_label_title, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_game_game_label_title, lv_color_hex(0x907878), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_game_game_label_title, &lv_font_montserratMedium_70, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_game_game_label_title, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_game_game_label_title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_label_title, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_cont_score
    ui->screen_game_game_cont_score = lv_obj_create(ui->screen_game);
    lv_obj_set_pos(ui->screen_game_game_cont_score, 26, 250);
    lv_obj_set_size(ui->screen_game_game_cont_score, 150, 80);
    lv_obj_set_scrollbar_mode(ui->screen_game_game_cont_score, LV_SCROLLBAR_MODE_OFF);
    lv_obj_remove_flag(ui->screen_game_game_cont_score, LV_OBJ_FLAG_SCROLLABLE);

    //Write style for screen_game_game_cont_score, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_game_game_cont_score, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_game_game_cont_score, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_game_game_cont_score, lv_color_hex(0x5e5e5e), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_game_game_cont_score, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_cont_score, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_game_game_cont_score, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_game_game_cont_score, lv_color_hex(0x9d9999), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_game_game_cont_score, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_game_game_cont_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_game_game_cont_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_game_game_cont_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_game_game_cont_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_cont_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_label_score_num
    ui->screen_game_game_label_score_num = lv_label_create(ui->screen_game_game_cont_score);
    lv_obj_set_pos(ui->screen_game_game_label_score_num, 10, 40);
    lv_obj_set_size(ui->screen_game_game_label_score_num, 150, 30);
    lv_label_set_text(ui->screen_game_game_label_score_num, "2000");
    lv_label_set_long_mode(ui->screen_game_game_label_score_num, LV_LABEL_LONG_WRAP);

    //Write style for screen_game_game_label_score_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_game_game_label_score_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_label_score_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_game_game_label_score_num, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_game_game_label_score_num, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_game_game_label_score_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_game_game_label_score_num, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_game_game_label_score_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_game_game_label_score_num, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_game_game_label_score_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_game_game_label_score_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_game_game_label_score_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_game_game_label_score_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_game_game_label_score_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_label_score_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_label_score
    ui->screen_game_game_label_score = lv_label_create(ui->screen_game_game_cont_score);
    lv_obj_set_pos(ui->screen_game_game_label_score, 10, 5);
    lv_obj_set_size(ui->screen_game_game_label_score, 150, 30);
    lv_label_set_text(ui->screen_game_game_label_score, "分数：");
    lv_label_set_long_mode(ui->screen_game_game_label_score, LV_LABEL_LONG_WRAP);

    //Write style for screen_game_game_label_score, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_game_game_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_game_game_label_score, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_game_game_label_score, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_game_game_label_score, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_game_game_label_score, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_game_game_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_game_game_label_score, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_game_game_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_game_game_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_game_game_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_game_game_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_game_game_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_label_score, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_cont_best
    ui->screen_game_game_cont_best = lv_obj_create(ui->screen_game);
    lv_obj_set_pos(ui->screen_game_game_cont_best, 26, 120);
    lv_obj_set_size(ui->screen_game_game_cont_best, 150, 80);
    lv_obj_set_scrollbar_mode(ui->screen_game_game_cont_best, LV_SCROLLBAR_MODE_OFF);
    lv_obj_remove_flag(ui->screen_game_game_cont_best, LV_OBJ_FLAG_SCROLLABLE);

    //Write style for screen_game_game_cont_best, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_game_game_cont_best, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_game_game_cont_best, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_game_game_cont_best, lv_color_hex(0x5e5e5e), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_game_game_cont_best, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_cont_best, 20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_game_game_cont_best, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_game_game_cont_best, lv_color_hex(0x9d9999), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_game_game_cont_best, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_game_game_cont_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_game_game_cont_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_game_game_cont_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_game_game_cont_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_cont_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_label_best_num
    ui->screen_game_game_label_best_num = lv_label_create(ui->screen_game_game_cont_best);
    lv_obj_set_pos(ui->screen_game_game_label_best_num, 10, 40);
    lv_obj_set_size(ui->screen_game_game_label_best_num, 150, 30);
    lv_label_set_text(ui->screen_game_game_label_best_num, "12000");
    lv_label_set_long_mode(ui->screen_game_game_label_best_num, LV_LABEL_LONG_WRAP);

    //Write style for screen_game_game_label_best_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_game_game_label_best_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_label_best_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_game_game_label_best_num, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_game_game_label_best_num, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_game_game_label_best_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_game_game_label_best_num, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_game_game_label_best_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_game_game_label_best_num, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_game_game_label_best_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_game_game_label_best_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_game_game_label_best_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_game_game_label_best_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_game_game_label_best_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_label_best_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_label_best
    ui->screen_game_game_label_best = lv_label_create(ui->screen_game_game_cont_best);
    lv_obj_set_pos(ui->screen_game_game_label_best, 2, 5);
    lv_obj_set_size(ui->screen_game_game_label_best, 150, 30);
    lv_label_set_text(ui->screen_game_game_label_best, "最高分数：");
    lv_label_set_long_mode(ui->screen_game_game_label_best, LV_LABEL_LONG_WRAP);

    //Write style for screen_game_game_label_best, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_game_game_label_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_label_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_game_game_label_best, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_game_game_label_best, &lv_font_ZiTiQuanWeiJunHeiW22_25, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_game_game_label_best, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_game_game_label_best, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_game_game_label_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_game_game_label_best, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_game_game_label_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_game_game_label_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_game_game_label_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_game_game_label_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_game_game_label_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_label_best, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_game_game_btn_newgame
    ui->screen_game_game_btn_newgame = lv_button_create(ui->screen_game);
    lv_obj_set_pos(ui->screen_game_game_btn_newgame, 26, 380);
    lv_obj_set_size(ui->screen_game_game_btn_newgame, 150, 60);
    ui->screen_game_game_btn_newgame_label = lv_label_create(ui->screen_game_game_btn_newgame);
    lv_label_set_text(ui->screen_game_game_btn_newgame_label, "重新开始");
    lv_label_set_long_mode(ui->screen_game_game_btn_newgame_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_game_game_btn_newgame_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_game_game_btn_newgame, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_game_game_btn_newgame_label, LV_PCT(100));

    //Write style for screen_game_game_btn_newgame, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_game_game_btn_newgame, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_game_game_btn_newgame, lv_color_hex(0xbd9b74), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_game_game_btn_newgame, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_game_game_btn_newgame, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_game_game_btn_newgame, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_game_game_btn_newgame, lv_color_hex(0x5e5e5e), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_game_game_btn_newgame, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_game_game_btn_newgame, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_game_game_btn_newgame, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_game_game_btn_newgame, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_game_game_btn_newgame, &lv_font_ZiTiQuanWeiJunHeiW22_20, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_game_game_btn_newgame, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_game_game_btn_newgame, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_game.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen_game);

    //Init events for screen.
    events_init_screen_game(ui);
}

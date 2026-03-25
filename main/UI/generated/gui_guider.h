/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"


typedef struct
{
  
	lv_obj_t *screen_home;
	bool screen_home_del;
	lv_obj_t *screen_home_screen_home_clock;
	lv_obj_t *screen_home_screen_home_date;
	lv_obj_t *screen_home_screen_home_week;
	lv_obj_t *screen_home_screen_home_title;
	lv_obj_t *screen_home_screen_home_wifi;
	lv_obj_t *screen_home_screen_home_tileview;
	lv_obj_t *screen_home_screen_home_tileview_tile_1;
	lv_obj_t *screen_home_screen_home_tileview_tile_2;
	lv_obj_t *screen_home_screen_home_label_setting;
	lv_obj_t *screen_home_screen_home_btn_setting;
	lv_obj_t *screen_home_screen_home_btn_setting_label;
	lv_obj_t *screen_home_screen_home_label_weather;
	lv_obj_t *screen_home_screen_home_btn_weather;
	lv_obj_t *screen_home_screen_home_btn_weather_label;
	lv_obj_t *screen_home_screen_home_label_calendar;
	lv_obj_t *screen_home_screen_home_btn_calendar;
	lv_obj_t *screen_home_screen_home_btn_calendar_label;
	lv_obj_t *screen_home_screen_home_label_music;
	lv_obj_t *screen_home_screen_home_btn_music;
	lv_obj_t *screen_home_screen_home_btn_music_label;
	lv_obj_t *screen_home_screen_home_label_serial;
	lv_obj_t *screen_home_screen_home_btn_serial;
	lv_obj_t *screen_home_screen_home_btn_serial_label;
	lv_obj_t *screen_home_screen_home_label_ai;
	lv_obj_t *screen_home_screen_home_btn_ai;
	lv_obj_t *screen_home_screen_home_btn_ai_label;
	lv_obj_t *screen_home_screen_home_lable_game;
	lv_obj_t *screen_home_screen_home_btn_game;
	lv_obj_t *screen_home_screen_home_btn_game_label;
	lv_obj_t *screen_home_screen_home_label_about;
	lv_obj_t *screen_home_screen_home_btn_about;
	lv_obj_t *screen_home_screen_home_btn_about_label;
	lv_obj_t *screen_home_screen_home_tips;
	lv_obj_t *screen_setting;
	bool screen_setting_del;
	lv_obj_t *screen_setting_setting_slider_light;
	lv_obj_t *screen_setting_setting_lable_light;
	lv_obj_t *screen_setting_setting_btn_return;
	lv_obj_t *screen_setting_setting_btn_return_label;
	lv_obj_t *screen_setting_setting_lable_wifi;
	lv_obj_t *screen_setting_setting_img_wifi;
	lv_obj_t *screen_setting_setting_label_wifi_link;
	lv_obj_t *screen_setting_setting_list_wifi;
	lv_obj_t *screen_setting_setting_btn_wifi_scan;
	lv_obj_t *screen_setting_setting_btn_wifi_scan_label;
	lv_obj_t *screen_setting_setting_btn_wifi_break;
	lv_obj_t *screen_setting_setting_btn_wifi_break_label;
	lv_obj_t *screen_setting_cont_pwd_mask;
	lv_obj_t *screen_setting_cont_password;
	lv_obj_t *screen_setting_ta_password_input;
	lv_obj_t *screen_setting_password_wifi_id;
	lv_obj_t *screen_setting_btn_password_link;
	lv_obj_t *screen_setting_btn_password_link_label;
	lv_obj_t *screen_weather;
	bool screen_weather_del;
	lv_obj_t *screen_weather_weather_lable_today_num;
	lv_obj_t *screen_weather_weather_lable_today;
	lv_obj_t *screen_weather_weather_img_today;
	lv_obj_t *screen_weather_weather_lable_tomorrow_num;
	lv_obj_t *screen_weather_weather_lable_tomorrow;
	lv_obj_t *screen_weather_weather_img_tomorrow;
	lv_obj_t *screen_weather_weather_lable_after_tomorrow_num;
	lv_obj_t *screen_weather_weather_lable_after_tomorrow;
	lv_obj_t *screen_weather_weather_img_after_tomorrow;
	lv_obj_t *screen_weather_weather_title;
	lv_obj_t *screen_weather_weather_btn_return;
	lv_obj_t *screen_weather_weather_btn_return_label;
	lv_obj_t *screen_weather_weather_label_city;
	lv_obj_t *screen_calendar;
	bool screen_calendar_del;
	lv_obj_t *screen_calendar_calendar_btn_return;
	lv_obj_t *screen_calendar_calendar_btn_return_label;
	lv_obj_t *screen_calendar_calendar_calendar;
	lv_obj_t *screen_music;
	bool screen_music_del;
	lv_obj_t *screen_music_music_btn_return;
	lv_obj_t *screen_music_music_btn_return_label;
	lv_obj_t *screen_music_music_slider;
	lv_obj_t *screen_music_music_volume;
	lv_obj_t *screen_music_music_list;
	lv_obj_t *screen_music_music_label_now_name;
	lv_obj_t *screen_music_music_cont;
	lv_obj_t *screen_music_music_btn_scan;
	lv_obj_t *screen_music_music_btn_scan_label;
	lv_obj_t *screen_music_music_btn_start;
	lv_obj_t *screen_music_music_btn_start_label;
	lv_obj_t *screen_serial;
	bool screen_serial_del;
	lv_obj_t *screen_serial_serial_btn_return;
	lv_obj_t *screen_serial_serial_btn_return_label;
	lv_obj_t *screen_serial_serial_ta_tx;
	lv_obj_t *screen_serial_serial_btn_sent;
	lv_obj_t *screen_serial_serial_btn_sent_label;
	lv_obj_t *screen_serial_serial_ta_rx;
	lv_obj_t *screen_serial_serial_btn_clear;
	lv_obj_t *screen_serial_serial_btn_clear_label;
	lv_obj_t *screen_ai;
	bool screen_ai_del;
	lv_obj_t *screen_ai_ai_btn_return;
	lv_obj_t *screen_ai_ai_btn_return_label;
	lv_obj_t *screen_ai_ai_ta_rx;
	lv_obj_t *screen_ai_ai_btn_sent;
	lv_obj_t *screen_ai_ai_btn_sent_label;
	lv_obj_t *screen_ai_ai_ta_tx;
	lv_obj_t *screen_ai_ai_btn_clear;
	lv_obj_t *screen_ai_ai_btn_clear_label;
	lv_obj_t *screen_game;
	bool screen_game_del;
	lv_obj_t *screen_game_game_btn_return;
	lv_obj_t *screen_game_game_btn_return_label;
	lv_obj_t *screen_game_game_cont_game;
	lv_obj_t *screen_game_game_label_title;
	lv_obj_t *screen_game_game_cont_score;
	lv_obj_t *screen_game_game_label_score_num;
	lv_obj_t *screen_game_game_label_score;
	lv_obj_t *screen_game_game_cont_best;
	lv_obj_t *screen_game_game_label_best_num;
	lv_obj_t *screen_game_game_label_best;
	lv_obj_t *screen_game_game_btn_newgame;
	lv_obj_t *screen_game_game_btn_newgame_label;
	lv_obj_t *screen_about;
	bool screen_about_del;
	lv_obj_t *screen_about_about_btn_return;
	lv_obj_t *screen_about_about_btn_return_label;
	lv_obj_t *screen_about_img_me;
	lv_obj_t *screen_about_img_qr_code;
	lv_obj_t *screen_about_img_bilibili_1;
	lv_obj_t *screen_about_img_collect;
	lv_obj_t *screen_about_img_coin;
	lv_obj_t *screen_about_img_like;
	lv_obj_t *screen_about_img_gui_guider;
	lv_obj_t *screen_about_img_chatgpt;
	lv_obj_t *screen_about_img_xunfei;
	lv_obj_t *screen_about_img_esp_idf;
	lv_obj_t *screen_about_img_vscode;
	lv_obj_t *screen_about_label_support;
	lv_obj_t *screen_about_img_bilibili_2;
	lv_obj_t *screen_about_label_inform;
	lv_obj_t *screen_about_label_github_website;
	lv_obj_t *screen_about_img_github;
	lv_obj_t *screen_about_label_library;
	lv_obj_t *screen_about_label_hardware;
	lv_obj_t *screen_about_label_parameter;
	lv_obj_t *screen_about_label_chip;
	lv_obj_t *screen_about_img_chip;
	lv_obj_t *screen_about_label_add_1;
	lv_obj_t *screen_about_label_add_2;
	lv_obj_t *screen_about_label_add_3;
	lv_obj_t *screen_about_label_add_4;
	lv_obj_t *g_kb_top_layer;
}lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui * ui);

void ui_init_style(lv_style_t * style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_screen_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del);

void ui_animation(void * var, uint32_t duration, int32_t delay, int32_t start_value, int32_t end_value, lv_anim_path_cb_t path_cb,
                  uint32_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                  lv_anim_exec_xcb_t exec_cb, lv_anim_start_cb_t start_cb, lv_anim_completed_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);


void init_scr_del_flag(lv_ui *ui);

void setup_bottom_layer(void);

void setup_ui(lv_ui *ui);

void video_play(lv_ui *ui);

void init_keyboard(lv_ui *ui);

extern lv_ui guider_ui;


void setup_scr_screen_home(lv_ui *ui);
void setup_scr_screen_setting(lv_ui *ui);
void setup_scr_screen_weather(lv_ui *ui);
void setup_scr_screen_calendar(lv_ui *ui);
void setup_scr_screen_music(lv_ui *ui);
void setup_scr_screen_serial(lv_ui *ui);
void setup_scr_screen_ai(lv_ui *ui);
void setup_scr_screen_game(lv_ui *ui);
void setup_scr_screen_about(lv_ui *ui);
LV_IMAGE_DECLARE(_wifi_RGB565A8_30x30);

LV_IMAGE_DECLARE(_wifi_off_RGB565A8_30x30);

LV_IMAGE_DECLARE(_settings_RGB565A8_100x100);

LV_IMAGE_DECLARE(_weather_RGB565A8_100x100);

LV_IMAGE_DECLARE(_calendar_RGB565A8_100x100);

LV_IMAGE_DECLARE(_musical_RGB565A8_100x100);

LV_IMAGE_DECLARE(_usb_RGB565A8_100x100);

LV_IMAGE_DECLARE(_chatgpt_RGB565A8_100x100);

LV_IMAGE_DECLARE(_game_RGB565A8_100x100);

LV_IMAGE_DECLARE(_account_RGB565A8_100x100);

LV_IMAGE_DECLARE(_return_RGB565A8_50x50);
LV_IMAGE_DECLARE(_wifi_RGB565A8_32x32);

LV_IMAGE_DECLARE(_replay_RGB565A8_50x50);
LV_IMAGE_DECLARE(_sun_RGB565A8_120x120);
LV_IMAGE_DECLARE(_rain_RGB565A8_120x120);
LV_IMAGE_DECLARE(_clouds_RGB565A8_120x120);

LV_IMAGE_DECLARE(_play_RGB565A8_50x50);

LV_IMAGE_DECLARE(_sent_RGB565A8_70x70);

LV_IMAGE_DECLARE(_transfer_RGB565A8_70x70);

LV_IMAGE_DECLARE(_ai_RGB565A8_70x70);
LV_IMAGE_DECLARE(_EPC_O_RGB565A8_140x140);
LV_IMAGE_DECLARE(_bilibili_RGB565A8_150x150);
LV_IMAGE_DECLARE(_bilibili_1_RGB565A8_50x50);
LV_IMAGE_DECLARE(_collect_RGB565A8_30x30);
LV_IMAGE_DECLARE(_coin_RGB565A8_30x30);
LV_IMAGE_DECLARE(_like_RGB565A8_30x30);
LV_IMAGE_DECLARE(_gui_guider_RGB565A8_50x50);
LV_IMAGE_DECLARE(_openai_RGB565A8_50x50);
LV_IMAGE_DECLARE(_spark_color_RGB565A8_50x50);
LV_IMAGE_DECLARE(_esp_idf_RGB565A8_50x50);
LV_IMAGE_DECLARE(_vscode_RGB565A8_50x50);
LV_IMAGE_DECLARE(_BILIBILI_2_RGB565A8_50x50);
LV_IMAGE_DECLARE(_github_RGB565A8_50x50);
LV_IMAGE_DECLARE(_chip_RGB565A8_50x50);

LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_100)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_40)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_30)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_20)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_16)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_15)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_25)
LV_FONT_DECLARE(lv_font_montserratMedium_16)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_12)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_50)
LV_FONT_DECLARE(lv_font_montserratMedium_20)
LV_FONT_DECLARE(lv_font_montserratMedium_12)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_11)
LV_FONT_DECLARE(lv_font_montserratMedium_70)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_35)
LV_FONT_DECLARE(lv_font_ZiTiQuanWeiJunHeiW22_18)
LV_FONT_DECLARE(lv_customer_font_ZiTiQuanWeiJunHeiW22_20)
LV_FONT_DECLARE(lv_customer_font_ZiTiQuanWeiJunHeiW22_25)
LV_FONT_DECLARE(lv_customer_font_ZiTiQuanWeiJunHeiW22_30)

#ifdef __cplusplus
}
#endif
#endif

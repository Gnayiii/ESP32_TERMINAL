/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "events_init.h"
#include <stdio.h>
#include "lvgl.h"

#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
#include "freemaster_client.h"
#endif


static void screen_home_screen_home_btn_setting_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_setting, guider_ui.screen_setting_del, &guider_ui.screen_home_del, setup_scr_screen_setting, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void screen_home_screen_home_btn_weather_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_weather, guider_ui.screen_weather_del, &guider_ui.screen_home_del, setup_scr_screen_weather, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void screen_home_screen_home_btn_calendar_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_calendar, guider_ui.screen_calendar_del, &guider_ui.screen_home_del, setup_scr_screen_calendar, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void screen_home_screen_home_btn_music_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_music, guider_ui.screen_music_del, &guider_ui.screen_home_del, setup_scr_screen_music, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void screen_home_screen_home_btn_serial_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_serial, guider_ui.screen_serial_del, &guider_ui.screen_home_del, setup_scr_screen_serial, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void screen_home_screen_home_btn_ai_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_ai, guider_ui.screen_ai_del, &guider_ui.screen_home_del, setup_scr_screen_ai, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void screen_home_screen_home_btn_game_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_game, guider_ui.screen_game_del, &guider_ui.screen_home_del, setup_scr_screen_game, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void screen_home_screen_home_btn_about_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_about, guider_ui.screen_about_del, &guider_ui.screen_home_del, setup_scr_screen_about, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_home (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_setting, screen_home_screen_home_btn_setting_event_handler, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_weather, screen_home_screen_home_btn_weather_event_handler, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_calendar, screen_home_screen_home_btn_calendar_event_handler, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_music, screen_home_screen_home_btn_music_event_handler, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_serial, screen_home_screen_home_btn_serial_event_handler, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_ai, screen_home_screen_home_btn_ai_event_handler, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_game, screen_home_screen_home_btn_game_event_handler, LV_EVENT_CLICKED, ui);
    lv_obj_add_event_cb(ui->screen_home_screen_home_btn_about, screen_home_screen_home_btn_about_event_handler, LV_EVENT_CLICKED, ui);
}

static void screen_setting_setting_btn_return_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_home, guider_ui.screen_home_del, &guider_ui.screen_setting_del, setup_scr_screen_home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

static void screen_setting_cont_pwd_mask_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        lv_obj_add_flag(guider_ui.screen_setting_cont_pwd_mask, LV_OBJ_FLAG_HIDDEN);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_setting (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_setting_setting_btn_return, screen_setting_setting_btn_return_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_setting_cont_pwd_mask, screen_setting_cont_pwd_mask_event_handler, LV_EVENT_ALL, ui);
}

static void screen_weather_weather_btn_return_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_home, guider_ui.screen_home_del, &guider_ui.screen_weather_del, setup_scr_screen_home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_weather (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_weather_weather_btn_return, screen_weather_weather_btn_return_event_handler, LV_EVENT_ALL, ui);
}

static void screen_calendar_calendar_btn_return_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_home, guider_ui.screen_home_del, &guider_ui.screen_calendar_del, setup_scr_screen_home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_calendar (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_calendar_calendar_btn_return, screen_calendar_calendar_btn_return_event_handler, LV_EVENT_ALL, ui);
}

static void screen_music_music_btn_return_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_home, guider_ui.screen_home_del, &guider_ui.screen_music_del, setup_scr_screen_home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_music (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_music_music_btn_return, screen_music_music_btn_return_event_handler, LV_EVENT_ALL, ui);
}

static void screen_serial_serial_btn_return_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_home, guider_ui.screen_home_del, &guider_ui.screen_serial_del, setup_scr_screen_home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_serial (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_serial_serial_btn_return, screen_serial_serial_btn_return_event_handler, LV_EVENT_ALL, ui);
}

static void screen_ai_ai_btn_return_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_home, guider_ui.screen_home_del, &guider_ui.screen_ai_del, setup_scr_screen_home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_ai (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_ai_ai_btn_return, screen_ai_ai_btn_return_event_handler, LV_EVENT_ALL, ui);
}

static void screen_game_game_btn_return_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_home, guider_ui.screen_home_del, &guider_ui.screen_game_del, setup_scr_screen_home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_game (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_game_game_btn_return, screen_game_game_btn_return_event_handler, LV_EVENT_ALL, ui);
}

static void screen_about_about_btn_return_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_CLICKED:
    {
        ui_load_scr_animation(&guider_ui, &guider_ui.screen_home, guider_ui.screen_home_del, &guider_ui.screen_about_del, setup_scr_screen_home, LV_SCR_LOAD_ANIM_FADE_ON, 200, 200, false, false);
        break;
    }
    default:
        break;
    }
}

void events_init_screen_about (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_about_about_btn_return, screen_about_about_btn_return_event_handler, LV_EVENT_ALL, ui);
}


void events_init(lv_ui *ui)
{

}

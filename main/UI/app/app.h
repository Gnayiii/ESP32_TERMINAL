#ifndef __APP_H__
#define __APP_H__

/* 夜间模式遗罩 */
void on_enter_game_clicked(lv_event_t *e);
void night_mask_create_on_active_screen(void);
void night_mask_set_dark_percent(uint8_t percent);

/* 设置页相关 */
void on_enter_setting_clicked(lv_event_t *e);   /* 进入设置页自动启动扫描+刷新计时器 */
/* 天气页相关 */
void on_enter_weather_clicked(lv_event_t *e);
/* 音乐页相关 */
void on_enter_music_clicked(lv_event_t *e);
/* 串口页相关 */
void on_enter_serial_clicked(lv_event_t *e);
void on_enter_ai_clicked(lv_event_t *e);

/* Home页WiFi图标状态绑定（事件驱动，无轮询） */
void app_bind_wifi_state(lv_ui *ui);

#endif


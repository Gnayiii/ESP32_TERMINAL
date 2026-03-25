#ifndef __RTOS_TASKS_H
#define __RTOS_TASKS_H

#include "gui_guider.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <stdbool.h>

extern lv_ui guider_ui;         /* GUI Guider UI 缁撴瀯浣?*/
extern TaskHandle_t WiFiHandle; /* WiFi 浠诲姟鍙ユ焺 */

extern SemaphoreHandle_t lvgl_mux;
extern SemaphoreHandle_t lvgl_ready_sem;

/** 鍒涘缓鎵€鏈夊懆鏈熶换鍔★紙鍦?main 鍚庤皟鐢ㄤ竴娆★級*/
void tasks_init(void);

/* LVGL  */
void lvgl_task_init(void *arg);

/* WIFI */
void WiFiTask_create(void);
void WiFi_task(void *pt);

/* 天气 */
void weather_task_create(void);
void weather_task_set_enable(bool enable);
void weather_task_trigger(void);

/* 音乐 */
void music_task_create(void);
void music_task_start(void);
void music_task_stop(void);

#endif


#ifndef __WEATHER_H__
#define __WEATHER_H__

#include "gui_guider.h"

extern lv_ui guider_ui;

typedef struct
{
    int high_temp;
    int low_temp;
    char code[4];
} weather_data_pkt_t;

void img_spiffs_init(void);
void set_weather_city(lv_ui *ui, const char *city);
void set_today_img(lv_ui *ui, const char *img_path, int low, int high);
void set_tomorrow_img(lv_ui *ui, const char *img_path, int low, int high);
void set_after_img(lv_ui *ui, const char *img_path, int low, int high);

void weather_updata(void);

#endif

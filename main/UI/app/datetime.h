#ifndef __DATETIME_H
#define __DATETIME_H

#include "gui_guider.h"

extern lv_ui guider_ui;

void my_sntp_init(void);
void datetime_bootstrap(lv_ui *ui);
void date_count(lv_ui *ui);

#endif

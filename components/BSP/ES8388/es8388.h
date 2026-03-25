#ifndef __ES8388_H_
#define __ES8388_H_

#include "driver/gpio.h"
#include "driver/i2c.h"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "math.h"
#include "myiic.h"
#include "string.h"

/* ES8388 7 位 I2C 地址 */
#define ES8388_ADDR             0x10

uint8_t es8388_init(void);                              /* 初始化 ES8388 */
esp_err_t es8388_deinit(void);                          /* 复位/停止 ES8388 */
esp_err_t es8388_write_reg(uint8_t reg, uint8_t val);   /* 写 ES8388 寄存器 */
esp_err_t es8388_read_reg(uint8_t reg, uint8_t *data);  /* 读 ES8388 寄存器 */

void es8388_i2s_cfg(uint8_t fmt, uint8_t len);          /* 配置 I2S 数据格式 */
void es8388_hpvol_set(uint8_t volume);                  /* 设置耳机音量 */
void es8388_spkvol_set(uint8_t volume);                 /* 设置扬声器音量 */
void es8388_3d_set(uint8_t depth);                      /* 设置 3D 深度 */
void es8388_adda_cfg(uint8_t dacen, uint8_t adcen);     /* 配置 DAC/ADC 电源 */
void es8388_output_cfg(uint8_t o1en, uint8_t o2en);     /* 配置 DAC 输出通道 */
void es8388_mic_gain(uint8_t gain);                     /* 配置麦克风增益 */
void es8388_alc_ctrl(uint8_t sel, uint8_t maxgain, uint8_t mingain);  /* 配置 ALC */
void es8388_input_cfg(uint8_t in);                      /* 配置 ADC 输入通道 */

#endif

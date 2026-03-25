#ifndef _MYI2S_H_
#define _MYI2S_H_

#include <stdint.h>
#include <stddef.h>

#include "driver/gpio.h"
#include "driver/i2s_std.h"
#include "esp_err.h"

#define I2S_NUM                 (I2S_NUM_0)    /* I2S 端口号 */
#define I2S_BCK_IO              (GPIO_NUM_46)  /* ES8388_SCLK */
#define I2S_WS_IO               (GPIO_NUM_9)   /* ES8388_LRCK */
#define I2S_DO_IO               (GPIO_NUM_10)  /* ES8388_SDIN */
#define I2S_MCK_IO              (GPIO_NUM_3)   /* ES8388_MCLK */
#define I2S_SAMPLE_RATE         (44100)        /* 默认采样率 */
#define I2S_MCLK_MULTIPLE       (256)          /* MCLK 倍频系数 */

extern i2s_chan_handle_t tx_handle;

esp_err_t myi2s_init(void);                             /* 初始化 I2S 发送通道 */
void i2s_trx_start(void);                               /* 启动 I2S 发送 */
void i2s_trx_stop(void);                                /* 停止 I2S 发送 */
void i2s_deinit(void);                                  /* 释放 I2S 资源 */
size_t i2s_tx_write(uint8_t *buffer, uint32_t size);   /* 发送 PCM 数据 */
void i2s_set_samplerate_bits_sample(int samplerate, int bits_sample); /* 设置采样率和位宽 */

#endif

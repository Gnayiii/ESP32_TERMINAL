#ifndef __MY_SPI_H
#define __MY_SPI_H

#include <unistd.h>

#include "driver/sdspi_host.h"
#include "driver/spi_common.h"
#include "esp_err.h"

/* SPI 引脚定义 */
#define SPI_SCLK_PIN        GPIO_NUM_12
#define SPI_MOSI_PIN        GPIO_NUM_11
#define SPI_MISO_PIN        GPIO_NUM_13
#define SD_CS_PIN           GPIO_NUM_2

/* SPI 主机端口 */
#define MY_SPI_HOST         SPI2_HOST

/* SD 卡对应的 SPI 设备句柄 */
extern spi_device_handle_t MY_SD_Handle;

/* 初始化 SPI 总线并绑定 SD 设备 */
esp_err_t my_spi_init(void);

#endif

#ifndef __SPI_SD_H
#define __SPI_SD_H

#include <unistd.h>

#include "driver/sdmmc_host.h"
#include "driver/sdspi_host.h"
#include "driver/spi_common.h"
#include "esp_vfs_fat.h"
#include "my_spi.h"
#include "sdmmc_cmd.h"

/* SD 卡片选引脚与挂载点 */
#define SD_NUM_CS       GPIO_NUM_2
#define MOUNT_POINT     "/0:"

/* 挂载 SD 卡文件系统 */
esp_err_t sd_spi_init(void);

#endif

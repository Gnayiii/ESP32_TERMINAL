#include "spi_sd.h"

#include "esp_log.h"
#include "ff.h"

static sdmmc_card_t *s_card = NULL;
static esp_err_t s_mount_ret = ESP_FAIL;
static const char *TAG = "spi_sd";

esp_err_t sd_spi_init(void)
{
    // SPI 设备句柄未创建时，先初始化总线和 SD 设备。
    if (MY_SD_Handle == NULL)
    {
        my_spi_init();
    }

    // 重新挂载前先卸载旧实例，避免重复挂载冲突。
    if ((s_mount_ret == ESP_OK) && (s_card != NULL))
    {
        esp_vfs_fat_sdcard_unmount(MOUNT_POINT, s_card);
        s_mount_ret = ESP_FAIL;
        s_card = NULL;
    }

    // 挂载参数：不自动格式化，防止误清卡。
    esp_vfs_fat_sdmmc_mount_config_t mount_config = {
        .format_if_mount_failed = false,
        .max_files = 5,
        .allocation_unit_size = 4 * 1024,
    };

    // 使用 SDSPI 主机模式访问 SD 卡。
    sdmmc_host_t host = SDSPI_HOST_DEFAULT();
    host.max_freq_khz = 10000;  /*  SPI 时钟：10MHZ */

    // 配置片选与可选检测脚。
    sdspi_device_config_t slot_config = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot_config.host_id = host.slot;
    slot_config.gpio_cs = SD_NUM_CS;
    slot_config.gpio_cd = GPIO_NUM_NC;
    slot_config.gpio_wp = GPIO_NUM_NC;
    slot_config.gpio_int = GPIO_NUM_NC;

    // 挂载成功后即可通过 0:/ 路径访问文件。
    s_mount_ret = esp_vfs_fat_sdspi_mount(MOUNT_POINT, &host, &slot_config, &mount_config, &s_card);

    if (s_mount_ret == ESP_OK)
    {
        ESP_LOGI(TAG, "SD 挂载成功: %s", MOUNT_POINT);
    }
    else if (s_mount_ret == FR_NO_FILESYSTEM)
    {
        ESP_LOGW(TAG, "SD 卡无 FAT 文件系统，请格式化为 FAT32(MBR)");
    }
    else
    {
        ESP_LOGW(TAG, "SD 挂载失败: err=%ld", (long)s_mount_ret);
    }

    return s_mount_ret;
}

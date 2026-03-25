#include "my_spi.h"

/* SD 卡对应的 SPI 设备句柄 */
spi_device_handle_t MY_SD_Handle = NULL;

esp_err_t my_spi_init(void)
{
    // 配置 SPI 总线引脚及最大传输长度。
    spi_bus_config_t buscfg = {
        .sclk_io_num = SPI_SCLK_PIN,
        .mosi_io_num = SPI_MOSI_PIN,
        .miso_io_num = SPI_MISO_PIN,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        // 按屏幕一帧 RGB565 大小预留，兼容较大 DMA 传输。
        .max_transfer_sz = 4096 //320 * 240 * sizeof(uint16_t),
    };
    // 初始化 SPI 主机并启用自动 DMA 通道。
    ESP_ERROR_CHECK(spi_bus_initialize(MY_SPI_HOST, &buscfg, SPI_DMA_CH_AUTO));

    // 为 SD 卡创建 SPI 设备配置。
    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 20 * 1000 * 1000,
        .mode = 0,
        .spics_io_num = SD_CS_PIN,
        .queue_size = 7,
    };
    // 挂接成功后，MY_SD_Handle 将被 SD 挂载流程使用。
    ESP_ERROR_CHECK(spi_bus_add_device(MY_SPI_HOST, &devcfg, &MY_SD_Handle));

    return ESP_OK;
}

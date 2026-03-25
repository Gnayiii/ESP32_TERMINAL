#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "nvs_flash.h"
#include "led.h"
#include "lcd.h"
#include "myiic.h"
#include "xl9555.h"
#include <stdio.h>
#include "rtos_tasks.h"
#include "gui_guider.h"
#include "custom.h"
#include "wifi_manager.h"
#include <time.h>
#include "weather.h"
#include "es8388.h"
#include "spi_sd.h"

void app_main(void)
{
    esp_err_t ret;
    ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ESP_ERROR_CHECK(nvs_flash_init());
    }

    led_init();
    myiic_init();
    xl9555_init(); /* lcd_init 依赖此，必须先初始化 */
    es8388_init(); /* 音频输出芯片初始化 */
    sd_spi_init(); /* SD 卡初始化 */

    /* 完成img分区的挂载 */
    img_spiffs_init();

    /* 初始化创建任务 */
    tasks_init();

    /* 等待 LVGL 初始化完成（LCD DMA 缓冲分配、帧缓冲就绪）后再启动 WiFi */
    if (xSemaphoreTake(lvgl_ready_sem, pdMS_TO_TICKS(5000)) != pdTRUE)
    {
        return;
    }

    /* LVGL 已就绪，安全启动 WiFi（分配内存、flash 操作不再与 LCD 初始化竞争） */
    wifi_manager_init();

    /* 设置时区为北京时间 */
    setenv("TZ", "CST-8", 1);
    tzset();
}

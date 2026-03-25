#include "serial_port.h"

#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"

#define SERIAL_UART_PORT UART_NUM_1
#define SERIAL_UART_BAUD 115200
#define SERIAL_UART_TXD GPIO_NUM_43
#define SERIAL_UART_RXD GPIO_NUM_44
#define SERIAL_UART_RTS UART_PIN_NO_CHANGE
#define SERIAL_UART_CTS UART_PIN_NO_CHANGE
#define SERIAL_UART_BUF_SIZE 1024

static const char *TAG = "serial_port";
static bool s_inited = false;

/*
 * 串口底层初始化：
 * - 配置 UART 参数
 * - 绑定 TX/RX 引脚
 * - 安装驱动收发缓冲
 * 该函数是幂等的，可重复调用。
 */
bool serial_port_init(void)
{
    if (s_inited)
    {
        return true;
    }

    /* 115200 8N1，无流控：与常见上位机串口工具默认参数一致。 */
    const uart_config_t cfg = {
        .baud_rate = SERIAL_UART_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    if (uart_param_config(SERIAL_UART_PORT, &cfg) != ESP_OK)
    {
        ESP_LOGE(TAG, "uart_param_config failed");
        return false;
    }

    if (uart_set_pin(SERIAL_UART_PORT,
                     SERIAL_UART_TXD,
                     SERIAL_UART_RXD,
                     SERIAL_UART_RTS,
                     SERIAL_UART_CTS) != ESP_OK)
    {
        ESP_LOGE(TAG, "uart_set_pin failed");
        return false;
    }

    /* 安装驱动时同时分配 RX/TX 软件缓冲区。 */
    if (uart_driver_install(SERIAL_UART_PORT,
                            SERIAL_UART_BUF_SIZE,
                            SERIAL_UART_BUF_SIZE,
                            0,
                            NULL,
                            0) != ESP_OK)
    {
        ESP_LOGE(TAG, "uart_driver_install failed");
        return false;
    }

    s_inited = true;
    ESP_LOGI(TAG, "UART ready: port=%d, tx=%d, rx=%d, baud=%d",
             (int)SERIAL_UART_PORT,
             (int)SERIAL_UART_TXD,
             (int)SERIAL_UART_RXD,
             (int)SERIAL_UART_BAUD);
    return true;
}

int serial_port_write(const uint8_t *data, size_t len)
{
    /* 调用方可不关心初始化状态，这里做防御性保护。 */
    if ((!s_inited) || (data == NULL) || (len == 0))
    {
        return 0; 
    }
    return uart_write_bytes(SERIAL_UART_PORT, data, len);
}

int serial_port_read(uint8_t *buf, size_t max_len, uint32_t timeout_ms)
{
    /* timeout_ms=0 表示非阻塞读取；>0 表示最多等待指定时间。 */
    if ((!s_inited) || (buf == NULL) || (max_len == 0))
    {
        return 0;
    }

    return uart_read_bytes(SERIAL_UART_PORT,
                           buf,
                           (uint32_t)max_len,
                           pdMS_TO_TICKS(timeout_ms));
}

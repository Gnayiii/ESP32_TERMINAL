#include "myi2s.h"

#include <stdbool.h>

#include "esp_check.h"

i2s_chan_handle_t tx_handle = NULL;     /* I2S 发送通道句柄 */
static i2s_std_config_t s_std_cfg;      /* I2S 标准模式配置 */
static bool s_started = false;

/* 允许重复启停，忽略 ESP_ERR_INVALID_STATE */
static void i2s_check_ignore_invalid_state(esp_err_t err)
{
    // 已启动/已停止会返回 ESP_ERR_INVALID_STATE，这里按幂等行为忽略。
    if ((err != ESP_OK) && (err != ESP_ERR_INVALID_STATE))
    {
        ESP_ERROR_CHECK(err);
    }
}

esp_err_t myi2s_init(void)
{
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM, I2S_ROLE_MASTER);

    // 已初始化时直接复用，避免重复申请通道。
    if (tx_handle != NULL)
    {
        return ESP_OK;
    }
    // DMA 下溢时自动清零，降低爆音概率。
    chan_cfg.auto_clear = true;
    ESP_RETURN_ON_ERROR(i2s_new_channel(&chan_cfg, &tx_handle, NULL), "myi2s", "创建 I2S 通道失败");

    // 预填一份标准模式配置，后续可按解码参数动态重配。
    s_std_cfg = (i2s_std_config_t){
        .clk_cfg = {
            .sample_rate_hz = I2S_SAMPLE_RATE,
            .clk_src = I2S_CLK_SRC_DEFAULT,
            .mclk_multiple = I2S_MCLK_MULTIPLE,
        },
        .slot_cfg = {
            .data_bit_width = I2S_DATA_BIT_WIDTH_16BIT,
            .slot_bit_width = I2S_SLOT_BIT_WIDTH_AUTO,
            .slot_mode = I2S_SLOT_MODE_STEREO,
            .slot_mask = I2S_STD_SLOT_BOTH,
            .ws_width = I2S_DATA_BIT_WIDTH_16BIT,
            .ws_pol = false,
            .bit_shift = true,
            .left_align = true,
            .big_endian = false,
            .bit_order_lsb = false,
        },
        .gpio_cfg = {
            .mclk = I2S_MCK_IO,
            .bclk = I2S_BCK_IO,
            .ws = I2S_WS_IO,
            .dout = I2S_DO_IO,
            .din = GPIO_NUM_NC,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };

    ESP_RETURN_ON_ERROR(i2s_channel_init_std_mode(tx_handle, &s_std_cfg), "myi2s", "初始化 I2S 标准模式失败");
    s_started = false;
    return ESP_OK;
}

void i2s_trx_start(void)
{
    // 句柄无效或已启动时无需重复 enable。
    if ((tx_handle == NULL) || s_started)
    {
        return;
    }

    i2s_check_ignore_invalid_state(i2s_channel_enable(tx_handle));
    s_started = true;
}

void i2s_trx_stop(void)
{
    // 未启动时不需要 disable，防止无效状态报错。
    if ((tx_handle == NULL) || (!s_started))
    {
        return;
    }

    i2s_check_ignore_invalid_state(i2s_channel_disable(tx_handle));
    s_started = false;
}

void i2s_deinit(void)
{
    if (tx_handle == NULL)
    {
        return;
    }

    // 先停流再删通道，避免删除时仍有 DMA 传输。
    i2s_trx_stop();
    i2s_check_ignore_invalid_state(i2s_del_channel(tx_handle));
    tx_handle = NULL;
    s_started = false;
}

void i2s_set_samplerate_bits_sample(int samplerate, int bits_sample)
{
    i2s_data_bit_width_t bit_width = I2S_DATA_BIT_WIDTH_16BIT;

    if (tx_handle == NULL)
    {
        return;
    }

    // 24bit 及以上按 24bit 槽位配置。
    if (bits_sample >= 24)
    {
        bit_width = I2S_DATA_BIT_WIDTH_24BIT;
    }

    // 重配时先停流，确保时钟/位宽切换过程稳定。
    i2s_trx_stop();

    s_std_cfg.slot_cfg.data_bit_width = bit_width;
    s_std_cfg.slot_cfg.ws_width = bit_width;
    ESP_ERROR_CHECK(i2s_channel_reconfig_std_slot(tx_handle, &s_std_cfg.slot_cfg));

    s_std_cfg.clk_cfg.sample_rate_hz = samplerate;
    ESP_ERROR_CHECK(i2s_channel_reconfig_std_clock(tx_handle, &s_std_cfg.clk_cfg));
}

size_t i2s_tx_write(uint8_t *buffer, uint32_t size)
{
    size_t bytes_written = 0;

    // 入参或状态非法时直接返回 0。
    if ((buffer == NULL) || (size == 0) || (tx_handle == NULL))
    {
        return 0;
    }

    // 首次写入自动拉起发送通道。
    if (!s_started)
    {
        i2s_trx_start();
    }

    ESP_ERROR_CHECK(i2s_channel_write(tx_handle, buffer, size, &bytes_written, 1000));
    return bytes_written;
}

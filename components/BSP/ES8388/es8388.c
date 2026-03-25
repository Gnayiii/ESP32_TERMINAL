#include "es8388.h"

const char *es8388_tag = "es8388";
i2c_master_dev_handle_t es8388_handle = NULL;

/* 写单个 ES8388 寄存器，失败时内部重试 */
esp_err_t es8388_write_reg(uint8_t reg_addr, uint8_t data)
{
    esp_err_t ret;
    // 发送 1 字节寄存器地址 + 1 字节寄存器数据。
    uint8_t *buf = malloc(2);

    if (buf == NULL)
    {
        ESP_LOGE(es8388_tag, "%s 内存申请失败", __func__);
        return ESP_ERR_NO_MEM;
    }

    buf[0] = reg_addr;
    buf[1] = data;

    // 写寄存器失败时持续重试，确保关键配置写入成功。
    do
    {
        i2c_master_bus_wait_all_done(bus_handle, 1000);
        ret = i2c_master_transmit(es8388_handle, buf, 2, 1000);
    } while (ret != ESP_OK);

    free(buf);
    return ret;
}

esp_err_t es8388_read_reg(uint8_t reg_addr, uint8_t *pdata)
{
    uint8_t reg_data = 0;
    // 先写寄存器地址，再读回 1 字节数据。
    i2c_master_transmit_receive(es8388_handle, &reg_addr, 1, &reg_data, 1, -1);

    if (pdata != NULL)
    {
        *pdata = reg_data;
    }

    return reg_data;
}

/* 按板级默认参数初始化 ES8388 */
uint8_t es8388_init(void)
{
    uint8_t ret_val = 0;


    i2c_device_config_t es8388_i2c_dev_conf = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .scl_speed_hz = IIC_SPEED_CLK,
        .device_address = ES8388_ADDR,
    };

    // 将 ES8388 设备挂接到 I2C 总线上。
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &es8388_i2c_dev_conf, &es8388_handle));
    ESP_ERROR_CHECK(i2c_master_bus_wait_all_done(bus_handle, 1000));

    /* 复位与上电初始化时序 */
    // 复位寄存器并进入初始化时序。
    ret_val |= es8388_write_reg(0x00, 0x80);
    ret_val |= es8388_write_reg(0x00, 0x00);
    vTaskDelay(pdMS_TO_TICKS(200));

    ret_val |= es8388_write_reg(0x01, 0x58);
    ret_val |= es8388_write_reg(0x01, 0x50);
    ret_val |= es8388_write_reg(0x02, 0xF3);
    ret_val |= es8388_write_reg(0x02, 0xF0);

    ret_val |= es8388_write_reg(0x03, 0x09);
    ret_val |= es8388_write_reg(0x00, 0x06);
    ret_val |= es8388_write_reg(0x04, 0x00);
    ret_val |= es8388_write_reg(0x08, 0x00);
    ret_val |= es8388_write_reg(0x2B, 0x80);

    ret_val |= es8388_write_reg(0x09, 0x88);
    ret_val |= es8388_write_reg(0x0C, 0x4C);
    ret_val |= es8388_write_reg(0x0D, 0x02);
    ret_val |= es8388_write_reg(0x10, 0x00);
    ret_val |= es8388_write_reg(0x11, 0x00);

    ret_val |= es8388_write_reg(0x17, 0x18);
    ret_val |= es8388_write_reg(0x18, 0x02);
    ret_val |= es8388_write_reg(0x1A, 0x00);
    ret_val |= es8388_write_reg(0x1B, 0x00);
    ret_val |= es8388_write_reg(0x27, 0xB8);
    ret_val |= es8388_write_reg(0x2A, 0xB8);
    vTaskDelay(pdMS_TO_TICKS(100));

    // 任一写寄存器失败都会累积到 ret_val。
    if (ret_val != ESP_OK)
    {
        ESP_LOGI(es8388_tag, "ES8388 初始化失败");
        return 1;
    }

    ESP_LOGI(es8388_tag, "ES8388 初始化成功");
    vTaskDelay(pdMS_TO_TICKS(100));
    return 0;
}

esp_err_t es8388_deinit(void)
{
    // 关闭 ADC/DAC 电源相关位，进入停机状态。
    return es8388_write_reg(0x02, 0xFF);
}

/* 配置 I2S 数据格式和位宽 */
void es8388_i2s_cfg(uint8_t fmt, uint8_t len)
{
    // 仅保留格式参数低 2 位。
    fmt &= 0x03;
    // 仅保留位宽参数低 3 位。
    len &= 0x07;
    es8388_write_reg(23, (fmt << 1) | (len << 3));
}

void es8388_hpvol_set(uint8_t volume)
{
    // ES8388 音量寄存器有效范围为 0~33。
    if (volume > 33)
    {
        volume = 33;
    }

    es8388_write_reg(0x2E, volume);
    es8388_write_reg(0x2F, volume);
}

void es8388_spkvol_set(uint8_t volume)
{
    // ES8388 音量寄存器有效范围为 0~33。
    if (volume > 33)
    {
        volume = 33;
    }

    es8388_write_reg(0x30, volume);
    es8388_write_reg(0x31, volume);
}

void es8388_3d_set(uint8_t depth)
{
    // 3D 深度仅使用低 3 位。
    depth &= 0x07;
    es8388_write_reg(0x1D, depth << 2);
}

void es8388_adda_cfg(uint8_t dacen, uint8_t adcen)
{
    uint8_t tempreg = 0;

    // dacen/adcen 为使能标志，芯片寄存器中 0 表示使能。
    tempreg |= !dacen << 0;
    tempreg |= !adcen << 1;
    tempreg |= !dacen << 2;
    tempreg |= !adcen << 3;
    es8388_write_reg(0x02, tempreg);
}

void es8388_output_cfg(uint8_t o1en, uint8_t o2en)
{
    uint8_t tempreg = 0;

    // o1en/o2en 控制 DAC 输出到对应模拟通道。
    tempreg |= o1en * (3 << 4);
    tempreg |= o2en * (3 << 2);
    es8388_write_reg(0x04, tempreg);
}

void es8388_mic_gain(uint8_t gain)
{
    // 麦克风增益按 4bit 配置到左右两个半字节。
    gain &= 0x0F;
    gain |= gain << 4;
    es8388_write_reg(0x09, gain);
}

void es8388_alc_ctrl(uint8_t sel, uint8_t maxgain, uint8_t mingain)
{
    uint8_t tempreg = 0;

    // ALC 参数按位域拼接后一次写入。
    tempreg = sel << 6;
    tempreg |= (maxgain & 0x07) << 3;
    tempreg |= mingain & 0x07;
    es8388_write_reg(0x12, tempreg);
}

void es8388_input_cfg(uint8_t in)
{
    // 输入通道选择通过固定步进映射到寄存器位域。
    es8388_write_reg(0x0A, (5 * in) << 4);
}

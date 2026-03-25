#include "gt9xxx.h"
#include "esp_rom_sys.h"


const char * gt9xxx_tag = "gt9xxx";
i2c_master_bus_handle_t myiic1_bus_handle;     /* 总线句柄 */
i2c_master_dev_handle_t gt9xxx_handle = NULL;
static uint8_t g_gt9xxx_i2c_addr = GT9XXX_DEV_ID;  /* 实际使用的 I2C 地址（自动探测后更新） */

/* 注意: 除了GT9271支持10点触摸之外, 其他触摸芯片只支持 5点触摸 */
uint8_t g_gt_tnum = 5;

/* 额外说明：
 * 1) GT9xxx 的 I2C 地址可能由上电/复位阶段 INT 电平决定（常见 0x14 / 0x5D）。
 * 2) 为了提高“反复烧录/复位后”的可靠性，这里增加：INT 确定电平 + 复位后上拉 + 自动探测地址 + 初始化重试。
 */

#define GT9XXX_I2C_ADDR_14   0x14
#define GT9XXX_I2C_ADDR_5D   0x5D

static void gt9xxx_i2c_bus_recover(gpio_num_t scl, gpio_num_t sda)
{
    /* 如果从机异常把 SDA 拉低，尝试用 9 个 SCL 脉冲释放总线。
       注意：该函数在创建 I2C 总线之前调用更安全。*/
    gpio_config_t io = {0};

    /* SCL: 输出 */
    io.intr_type = GPIO_INTR_DISABLE;
    io.mode = GPIO_MODE_OUTPUT;
    io.pull_up_en = GPIO_PULLUP_ENABLE;
    io.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io.pin_bit_mask = 1ULL << scl;
    gpio_config(&io);

    /* SDA: 输入（上拉） */
    io.mode = GPIO_MODE_INPUT;
    io.pin_bit_mask = 1ULL << sda;
    gpio_config(&io);

    /* 先拉高 SCL */
    gpio_set_level(scl, 1);
    esp_rom_delay_us(5);

    /* 仅当 SDA 被拉低时才尝试恢复 */
    if (gpio_get_level(sda) == 0)
    {
        for (int i = 0; i < 9; i++)
        {
            gpio_set_level(scl, 0);
            esp_rom_delay_us(5);
            gpio_set_level(scl, 1);
            esp_rom_delay_us(5);
        }
    }
}

static esp_err_t gt9xxx_probe_addr(uint8_t addr, uint8_t pid_out[5])
{
    i2c_master_dev_handle_t dev = NULL;

    i2c_device_config_t conf = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .scl_speed_hz    = 400000,
        .device_address  = addr,
    };

    esp_err_t err = i2c_master_bus_add_device(myiic1_bus_handle, &conf, &dev);
    if (err != ESP_OK)
    {
        return err;
    }

    /* 临时切换句柄进行探测 */
    i2c_master_dev_handle_t old = gt9xxx_handle;
    gt9xxx_handle = dev;

    uint8_t tmp[5] = {0};
    err = gt9xxx_rd_reg(GT9XXX_PID_REG, tmp, 4);
    if (err == ESP_OK)
    {
        tmp[4] = 0;
        if (pid_out)
        {
            for (int i = 0; i < 5; i++) pid_out[i] = tmp[i];
        }

        /* 仅判断是否为 GT9xxx 系列常见 PID（与你原来的判断保持一致） */
        if (strcmp((char *)tmp, "911") && strcmp((char *)tmp, "9147") &&
            strcmp((char *)tmp, "1158") && strcmp((char *)tmp, "9271") &&
            strcmp((char *)tmp, "928"))
        {
            err = ESP_FAIL;
        }
    }

    if (err != ESP_OK)
    {
        /* 探测失败，移除临时设备 */
        gt9xxx_handle = old;
        i2c_master_bus_rm_device(dev);
        return err;
    }

    /* 探测成功：保留该设备为全局句柄，同时移除旧句柄（如有） */
    if (old && old != dev)
    {
        i2c_master_bus_rm_device(old);
    }
    gt9xxx_handle = dev;

    return ESP_OK;
}
      /* 默认支持的触摸屏点数(5点触摸) */

/**
 * @brief       向gt9xxx写入数据
 * @param       reg : 起始寄存器地址
 * @param       buf : 数据缓缓存区
 * @param       len : 写数据长度
 * @retval      esp_err_t ：0, 成功; 1, 失败;
 */
esp_err_t gt9xxx_wr_reg(uint16_t reg, uint8_t *buf, uint8_t len)
{
    esp_err_t ret;
    uint8_t *wr_buf = malloc(2 + len);

    if (wr_buf == NULL)
    {
        ESP_LOGE(gt9xxx_tag, "%s memory failed", __func__);
        return ESP_ERR_NO_MEM;      /* 分配内存失败 */
    }

    wr_buf[0] = reg >> 8;
    wr_buf[1] = reg & 0XFF;

    memcpy(wr_buf + 2, buf, len);     /* 拷贝数据至存储区当中 */

    ret = i2c_master_transmit(gt9xxx_handle, wr_buf, 2 + len,-1);

    free(wr_buf);                      /* 发送完成释放内存 */

    return ret;
}

/**
 * @brief       从gt9xxx读出数据
 * @param       reg : 起始寄存器地址
 * @param       buf : 数据缓缓存区
 * @param       len : 读数据长度
 * @retval      esp_err_t ：0, 成功; 1, 失败;
 */
esp_err_t gt9xxx_rd_reg(uint16_t reg, uint8_t *buf, uint8_t len)
{
    uint8_t memaddr_buf[2];
    memaddr_buf[0]  = reg >> 8;
    memaddr_buf[1]  = reg & 0XFF;

    return i2c_master_transmit_receive(gt9xxx_handle, memaddr_buf, sizeof(memaddr_buf), buf, len, -1);
}

/**
 * @brief       初始化MYIIC1
 * @param       无
 * @retval      ESP_OK:初始化成功
 */
esp_err_t myiic1_init(void)
{
    /* I2C 总线恢复（防止从设备异常导致 SDA 被拉低） */
    gt9xxx_i2c_bus_recover(GPIO_NUM_38, GPIO_NUM_39);

i2c_master_bus_config_t i2c1_bus_config = {
        .clk_source                     = I2C_CLK_SRC_DEFAULT,  /* 时钟源 */
        .i2c_port                       = I2C_NUM_1,            /* I2C端口 */
        .scl_io_num                     = GPIO_NUM_38,          /* SCL管脚 */
        .sda_io_num                     = GPIO_NUM_39,          /* SDA管脚 */
        .glitch_ignore_cnt              = 7,                    /* 故障周期 */
        .flags.enable_internal_pullup   = true,                 /* 内部上拉 */
    };
    /* 新建I2C总线 */
    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c1_bus_config, &myiic1_bus_handle));

    return ESP_OK;
}

/**
 * @brief       初始化gt9xxx触摸屏
 * @param       无
 * @retval      0, 初始化成功; 1, 初始化失败;
 */

esp_err_t gt9xxx_init(void)
{
    uint8_t temp[5] = {0};
    esp_err_t err = ESP_OK;

    myiic1_init();  /* IIC1初始化（内部含总线恢复） */

    /* 关键：在复位阶段给 INT 一个确定电平，避免地址/状态不确定 */
    gpio_config_t io = {0};
    io.intr_type = GPIO_INTR_DISABLE;
    io.pull_up_en = GPIO_PULLUP_DISABLE;
    io.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io.mode = GPIO_MODE_OUTPUT;
    io.pin_bit_mask = 1ULL << GT9XXX_INT_GPIO_PIN;
    gpio_config(&io);

    /* 默认选择 0x14：INT 拉低 */
    gpio_set_level(GT9XXX_INT_GPIO_PIN, 0);

    /* 硬复位触摸（RST 走 XL9555） */
    CT_RST(0);
    vTaskDelay(pdMS_TO_TICKS(20));
    CT_RST(1);
    vTaskDelay(pdMS_TO_TICKS(150));  /* 让触摸芯片充分启动 */

    /* 复位完成后：INT 作为输入并打开上拉（更可靠） */
    io.mode = GPIO_MODE_INPUT;
    io.pull_up_en = GPIO_PULLUP_ENABLE;
    io.pin_bit_mask = 1ULL << GT9XXX_INT_GPIO_PIN;
    gpio_config(&io);

    /* I2C 设备地址自动探测（0x14 / 0x5D），并带重试 */
    const uint8_t addrs[] = {GT9XXX_I2C_ADDR_14, GT9XXX_I2C_ADDR_5D};
    const int max_retry = 3;

    for (int retry = 0; retry < max_retry; retry++)
    {
        /* 第一次优先按 0x14 探测；失败再探测 0x5D */
        err = ESP_FAIL;
        for (int i = 0; i < (int)(sizeof(addrs) / sizeof(addrs[0])); i++)
        {
            err = gt9xxx_probe_addr(addrs[i], temp);
            if (err == ESP_OK)
            {
                break;
            }
        }

        if (err == ESP_OK)
        {
            break;
        }

        /* 探测失败：再次硬复位 + 延时后重试 */
        CT_RST(0);
        vTaskDelay(pdMS_TO_TICKS(20));
        CT_RST(1);
        vTaskDelay(pdMS_TO_TICKS(200));
    }

    if (err != ESP_OK)
    {
        ESP_LOGE("GT9XXX", "GT9xxx init failed: no response on 0x14/0x5D");
        return ESP_FAIL;
    }

    /* 读取产品ID（temp 已在 probe 阶段读过，这里再读一次确保一致） */
    ESP_ERROR_CHECK(gt9xxx_rd_reg(GT9XXX_PID_REG, temp, 4));
    temp[4] = 0;
    ESP_LOGI("GT9XXX", "CTP:%s (addr=0x%02X)", temp, g_gt9xxx_i2c_addr);

    /* 判断一下是否是特定的触摸屏 */
    if (strcmp((char *)temp, "911") && strcmp((char *)temp, "9147") &&
        strcmp((char *)temp, "1158") && strcmp((char *)temp, "9271") &&
        strcmp((char *)temp, "928"))
    {
        ESP_LOGE("GT9XXX", "Unknown PID: %s", temp);
        return ESP_FAIL;
    }

    if (strcmp((char *)temp, "9271") == 0)
    {
        g_gt_tnum = 10;
    }

    temp[0] = 0X02;
    ESP_ERROR_CHECK(gt9xxx_wr_reg(GT9XXX_CTRL_REG, temp, 1));    /* 软复位GT9XXX */
    vTaskDelay(pdMS_TO_TICKS(10));
    temp[0] = 0X00;
    ESP_ERROR_CHECK(gt9xxx_wr_reg(GT9XXX_CTRL_REG, temp, 1));    /* 结束复位, 进入读坐标状态 */

    return ESP_OK;
}


/* GT9XXX 10个触摸点(最多) 对应的寄存器表 */
const uint16_t GT9XXX_TPX_TBL[10] =
{
    GT9XXX_TP1_REG, GT9XXX_TP2_REG, GT9XXX_TP3_REG, GT9XXX_TP4_REG, GT9XXX_TP5_REG,
    GT9XXX_TP6_REG, GT9XXX_TP7_REG, GT9XXX_TP8_REG, GT9XXX_TP9_REG, GT9XXX_TP10_REG,
};

/**
 * @brief       扫描触摸屏(采用查询方式)
 * @param       mode : 电容屏未用到次参数, 为了兼容电阻屏
 * @retval      当前触屏状态
 *   @arg       0, 触屏无触摸; 
 *   @arg       1, 触屏有触摸;
 */
uint8_t gt9xxx_scan(uint8_t mode)
{
    uint8_t buf[4];
    uint8_t i = 0;
    uint8_t res = 0;
    uint16_t temp;
    uint16_t tempsta;
    /* 注意：原有的 t%10 限流逻辑已移除。
     * LVGL indev 定时器本身已控制调用间隔（10ms），在此额外限流只会
     * 加剧触摸延迟（原来空闲态每次实际 I2C 读取间隔高达 300ms）。
     * I2C 400kHz下单次读取仅约 100µs，开销可忽略不计。*/
    {
        gt9xxx_rd_reg(GT9XXX_GSTID_REG, &mode, 1);              /* 读取触摸点的状态 */

        if ((mode & 0X80) && ((mode & 0XF) <= g_gt_tnum))
        {
            i = 0;
            gt9xxx_wr_reg(GT9XXX_GSTID_REG, &i, 1);             /* 清标志 */
        }

        if ((mode & 0XF) && ((mode & 0XF) <= g_gt_tnum))
        {
            temp = 0XFFFF << (mode & 0XF);                      /* 将点的个数转换为1的位数,匹配tp_dev.sta定义 */
            tempsta = tp_dev.sta;                               /* 保存当前的tp_dev.sta值 */
            tp_dev.sta = (~temp) | TP_PRES_DOWN | TP_CATH_PRES;
            tp_dev.x[g_gt_tnum - 1] = tp_dev.x[0];              /* 保存触点0的数据,保存在最后一个上 */
            tp_dev.y[g_gt_tnum - 1] = tp_dev.y[0];

            for (i = 0; i < g_gt_tnum; i++)
            {
                if (tp_dev.sta & (1 << i))                      /* 触摸有效? */
                {
                    gt9xxx_rd_reg(GT9XXX_TPX_TBL[i], buf, 4);   /* 读取XY坐标值 */

                    if (rgbdev.dir == 1)        /* 横屏 */
                    {
                        tp_dev.x[i] = ((uint16_t)buf[1] << 8) + buf[0];
                        tp_dev.y[i] = ((uint16_t)buf[3] << 8) + buf[2];
                    }
                    else                        /* 竖屏 */
                    {
                        tp_dev.x[i] = lcddev.width - (((uint16_t)buf[3] << 8) + buf[2]);
                        tp_dev.y[i] = ((uint16_t)buf[1] << 8) + buf[0];
                    }
                }

                // ESP_LOGI("GT9XXX", "x[%d]:%d,y[%d]:%d\r\n", i, tp_dev.x[i], i, tp_dev.y[i]);
            }

            res = 1;

            if (tp_dev.x[0] > lcddev.width || tp_dev.y[0] > lcddev.height)      /* 非法数据(坐标超出了) */
            {
                if ((mode & 0XF) > 1)                   /* 有其他点有数据,则复第二个触点的数据到第一个触点. */
                {
                    tp_dev.x[0] = tp_dev.x[1];
                    tp_dev.y[0] = tp_dev.y[1];
                }
                else                                    /* 非法数据,则忽略此次数据(还原原来的) */
                {
                    tp_dev.x[0] = tp_dev.x[g_gt_tnum - 1];
                    tp_dev.y[0] = tp_dev.y[g_gt_tnum - 1];
                    mode = 0X80;
                    tp_dev.sta = tempsta;               /* 恢复tp_dev.sta */
                }
            }

        }
    }

    if ((mode & 0X8F) == 0X80)              /* 无触摸点按下 */
    {
        if (tp_dev.sta & TP_PRES_DOWN)      /* 之前是被按下的 */
        {
            tp_dev.sta &= ~TP_PRES_DOWN;    /* 标记按键松开 */
        }
        else                                /* 之前就没有被按下 */
        {
            tp_dev.x[0] = 0xffff;
            tp_dev.y[0] = 0xffff;
            tp_dev.sta &= 0XE000;           /* 清除点有效标记 */
        }
    }

    return res;
}

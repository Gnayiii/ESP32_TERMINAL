#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/idf_additions.h"
#include "gui_guider.h"
#include "custom.h"
#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "touch.h"
#include "wifi_manager.h"
#include "rtos_tasks.h"
#include "weather.h"
#include "music.h"
#include "esp_log.h"
#include <stdbool.h>

static const char *TAG = "rtos_tasks";

lv_ui guider_ui; /* GUI Guider UI 结构体 */

/* WiFi/天气/音乐任务句柄 */
TaskHandle_t WiFiHandle = NULL;
TaskHandle_t WeatherHandle = NULL;
TaskHandle_t MusicHandle = NULL;
static volatile bool w_weather_enabled = false;

/*
 * 音乐任务控制信号量：
 * - m_music_start_sem: "允许播放"门锁，给一次后唤醒任务进入播放循环。
 * - m_music_stop_sem : "请求停止"门锁，给一次后让播放循环尽快退出。
 */
static SemaphoreHandle_t m_music_start_sem = NULL;
static SemaphoreHandle_t m_music_stop_sem = NULL;

/* LVGL 就绪信号量 */
SemaphoreHandle_t lvgl_ready_sem = NULL;

void tasks_init(void)
{
    lvgl_ready_sem = xSemaphoreCreateBinary(); /* 这里信号量为空 */
    xTaskCreatePinnedToCore(lvgl_task_init, "lvgl_task_init", 1024 * 8, NULL, 5, NULL, 1);
    music_task_create();
    WiFiTask_create();
    weather_task_create();
}

/* =============================================== LVGL任务（Core 1）==================================================== */

/* 为了让lvgl在 Core1 上跑，自定义 flush 回调（运行在 Core 1，LVGL 触发） */
static void my_lvgl_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    esp_lcd_panel_handle_t panel = (esp_lcd_panel_handle_t)lv_display_get_user_data(disp);
    esp_lcd_panel_draw_bitmap(panel, area->x1, area->y1, area->x2 + 1, area->y2 + 1, px_map);
    lv_display_flush_ready(disp);
}

/* 触摸缓存（独立任务写，indev cb 读，避免 I2C 阻塞 LVGL 任务） */
static volatile lv_indev_state_t s_tp_state = LV_INDEV_STATE_RELEASED;
static volatile lv_coord_t s_tp_x = 0, s_tp_y = 0;

static void lvgl_touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void)indev;
    data->state = s_tp_state;
    data->point.x = s_tp_x;
    data->point.y = s_tp_y;
}

/* 独立触摸任务（Core 1，20ms 轮询），I2C 不阻塞 LVGL */
static void touch_task(void *arg)
{
    while (1)
    {
        tp_dev.scan(0);
        if (tp_dev.sta & TP_PRES_DOWN)
        {
            s_tp_state = LV_INDEV_STATE_PRESSED;
            s_tp_x = (lv_coord_t)tp_dev.x[0];
            s_tp_y = (lv_coord_t)tp_dev.y[0];
        }
        else
        {
            s_tp_state = LV_INDEV_STATE_RELEASED;
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

static uint32_t lvgl_tick_cb(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000ULL);
}

/**
 * @description: LVGL 任务函数
 * @return {*}
 */
SemaphoreHandle_t lvgl_mux = NULL;

static void lvgl_task(void *arg)
{
    while (1)
    {
        /* 加锁，屏蔽其它代码调用 LVGL API 时的竞争 */
        xSemaphoreTake(lvgl_mux, portMAX_DELAY);
        uint32_t ms = lv_timer_handler(); /* LVGL 主循环 */
        xSemaphoreGive(lvgl_mux);
        /*
         * 使用 LVGL 返回的建议休眠时长，降低 CPU 占用和功耗。
         * 仅做边界约束：
         * - ms=0 或无定时任务时，给一个短休眠避免空转
         * - 最大休眠限制到 33ms，兼顾交互与功耗
         */
        uint32_t sleep_ms = ms;
        if (sleep_ms == 0 || sleep_ms == LV_NO_TIMER_READY)
        {
            sleep_ms = 5;
        }
        if (sleep_ms > 33)
        {
            sleep_ms = 33;
        }
        vTaskDelay(pdMS_TO_TICKS(sleep_ms));
    }
}

/**
 * @description: 初始化任务（运行在 Core 1，保证 lcd_init 和 LVGL 任务顺序）
 * @param {void} *arg
 * @return {*}
 */
void lvgl_task_init(void *arg)
{
    lcd_init();    /* LCD 初始化，DMA 中断注册到 Core 1 */
    tp_dev.init(); /* 触摸屏初始化 */

    /* 初始化 LVGL 本体（不启动 esp_lvgl_port 的内置任务）*/
    lv_init();
    lv_tick_set_cb(lvgl_tick_cb);

    /* 创建显示器对象 */
    lv_display_t *disp = lv_display_create(lcddev.width, lcddev.height);

    /* 20 行双缓冲（32KB/块，共 64KB）*/
    size_t buf_size = lcddev.width * 20 * sizeof(uint16_t);
    void *buf1 = heap_caps_malloc(buf_size, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    void *buf2 = heap_caps_malloc(buf_size, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    assert(buf1 && buf2); /* 确认分配成功 */
    lv_display_set_buffers(disp, buf1, buf2, buf_size, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(disp, my_lvgl_flush_cb);
    lv_display_set_user_data(disp, lcddev.lcd_panel_handle);

    /* 初始化触摸输入设备 */
    lv_indev_t *tp_indev = lv_indev_create();
    lv_indev_set_type(tp_indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(tp_indev, lvgl_touch_read_cb);

    /* 创建 UI */
    setup_ui(&guider_ui);
    custom_init(&guider_ui);

    lvgl_mux = xSemaphoreCreateMutex();
    /* 触摸任务优先级高于 LVGL，确保 I2C 不被 LVGL 渲染阻塞 */
    xTaskCreatePinnedToCore(touch_task, "touch_task", 1024 * 3, NULL, 5, NULL, 1);
    xTaskCreatePinnedToCore(lvgl_task, "lvgl_task", 1024 * 12, NULL, 4, NULL, 1);

    xSemaphoreGive(lvgl_ready_sem);
    vTaskDelete(NULL);
}

/* =============================================== WiFi任务（Core 0）==================================================== */

/* 创建 WiFi 任务 */
void WiFiTask_create(void)
{
    if (WiFiHandle == NULL)
    {
        BaseType_t ret = xTaskCreatePinnedToCore(
            WiFi_task, "WiFi_task", 1024 * 8, NULL, 1, &WiFiHandle, 0);

        if (ret != pdPASS)
        {
            ESP_LOGE(TAG, "WiFi_task create failed");
            WiFiHandle = NULL;
        }
        else
        {
            ESP_LOGI(TAG, "WiFi_task created");
        }
    }
}

/**
 * @description: WiFi 任务函数：周期处理连接/扫描请求，更新连接状态
 * @param {void} *pt
 * @return {*}
 */
void WiFi_task(void *pt)
{
    while (1)
    {
        WiFi_update(); /* 处理连接/扫描请求/更新连接状态 */
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

/* =============================================== 天气任务（Core 0）==================================================== */

/**
 * @description: 天气任务函数：定时获取天气状况信息
 * @param {void*} param
 * @return {*}
 */
static void weather_task(void *param)
{
    while (1)
    {
        /* 页面未启用天气功能时，任务阻塞等待唤醒，不占用 CPU。 */
        if (!w_weather_enabled)
        {
            (void)ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
            continue;
        }

        /* 页面已启用但网络未连：短周期等待，允许被 trigger 立即打断。 */
        if (!wifi_manager_connect_state())
        {
            (void)ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(500));
            continue;
        }

        /* 真正执行天气更新。 */
        weather_updata();

        /* 更新后默认等待 30 分钟；若页面重新进入可通过 notify 立即触发下一轮。 */
        (void)ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(1000 * 1800));
    }
}

/* 创建天气任务 */
void weather_task_create(void)
{
    if (WeatherHandle == NULL)
    {
        BaseType_t ret = xTaskCreatePinnedToCoreWithCaps(weather_task, "weather_task", 1024 * 6, NULL, 2,
                                                         &WeatherHandle, 0, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (ret != pdPASS)
        {
            ESP_LOGE(TAG, "weather_task create failed");
            WeatherHandle = NULL;
        }
    }
}

/* 启用/禁用天气轮询：页面进入启用，页面离开禁用。 */
void weather_task_set_enable(bool enable)
{
    w_weather_enabled = enable;

    /* 状态变化后立即唤醒任务，让新状态快速生效。 */
    if (WeatherHandle != NULL)
    {
        xTaskNotifyGive(WeatherHandle);
    }
}

/* 主动触发一次天气轮询（例如页面刚进入时立即刷新）。 */
void weather_task_trigger(void)
{
    if (WeatherHandle != NULL)
    {
        xTaskNotifyGive(WeatherHandle);
    }
}

/* =============================================== 音乐任务（Core 0）==================================================== */

/**
 * @description: 音乐任务函数：不断播放音乐目录中的 MP3 文件
 * @param {void*} param
 * @return {*}
 */
static void music_task(void *arg)
{
    while (1)
    {
        if ((m_music_start_sem == NULL) || (m_music_stop_sem == NULL))
        {
            vTaskDelay(pdMS_TO_TICKS(50));
            /* 结束本轮循环，不跳出循环，而是不执行下面代码，在这层循环重头开始 */
            continue;
        }

        /*
         * 等待外部调用 music_task_start() 给出 start 信号。
         * 这里阻塞等待，表示不在音乐页面时任务休眠，不占用 CPU。
         */
        xSemaphoreTake(m_music_start_sem, portMAX_DELAY);

        /*
         * 每次开始播放前，先把历史 stop 信号清掉，避免“上次离开页面”的停止请求
         * 影响本次新一轮播放。
         */
        (void)xSemaphoreTake(m_music_stop_sem, 0);

        while (1)
        {
            /* 非阻塞轮询 stop 信号：一旦收到，立即跳出播放循环。 */
            if (xSemaphoreTake(m_music_stop_sem, 0) == pdTRUE)
            {
                /* 直接结束本层循环，并跳出本层循环，接着执行下面代码，当前下面无代码即回到外层循环开头 */
                break;
            }

            music_start(); /* 启动音乐播放（阻塞，直到播放完成或出错） */
            vTaskDelay(pdMS_TO_TICKS(50));
        }
    }
}

/* 创建音乐任务 */
void music_task_create(void)
{
    /* 创建信号量并检查是否存在 */
    if (m_music_start_sem == NULL)
    {
        m_music_start_sem = xSemaphoreCreateBinary();
        if (m_music_start_sem == NULL)
        {
            ESP_LOGE(TAG, "music_start_sem create failed");
            return;
        }
    }
    if (m_music_stop_sem == NULL)
    {
        m_music_stop_sem = xSemaphoreCreateBinary();
        if (m_music_stop_sem == NULL)
        {
            ESP_LOGE(TAG, "music_stop_sem create failed");
            return;
        }
    }

    /* 创建任务 */
    if (MusicHandle == NULL)
    {
        BaseType_t ret = xTaskCreatePinnedToCoreWithCaps(music_task, "music_task", 1024 * 12, NULL, 2,
                                                         &MusicHandle, 0, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (ret != pdPASS)
        {
            ESP_LOGE(TAG, "music_task create failed");
            MusicHandle = NULL;
        }
        else
        {
            ESP_LOGI(TAG, "music_task created");
        }
    }
}

void music_task_start(void)
{
    if ((MusicHandle == NULL) || (m_music_start_sem == NULL))
    {
        return;
    }

    /* 启动前先清掉 stop 门锁，保证进入播放态。 */
    if (m_music_stop_sem != NULL)
    {
        (void)xSemaphoreTake(m_music_stop_sem, 0);
    }
    (void)xSemaphoreGive(m_music_start_sem);
}

void music_task_stop(void)
{
    /* 先尝试中断当前播放流程（如解码/输出链路支持中断）。 */
    music_stop();

    /* 清掉 start 门锁，避免任务再次进入下一轮播放。 */
    if (m_music_start_sem != NULL)
    {
        (void)xSemaphoreTake(m_music_start_sem, 0);
    }

    /* 置位 stop 门锁，让 music_task 的内层循环尽快退出。 */
    if (m_music_stop_sem != NULL)
    {
        (void)xSemaphoreGive(m_music_stop_sem);
    }
}

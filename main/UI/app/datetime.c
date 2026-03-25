#include <stdbool.h>
#include <stdio.h>
#include <time.h>

#include "esp_log.h"
#include "esp_sntp.h"

#include "datetime.h"
#include "gui_guider.h"
#include "rtos_tasks.h"

static const char *TAG = "datetime";

/* 数字时钟控件 */
extern int screen_home_screen_home_clock_hour_value;
extern int screen_home_screen_home_clock_min_value;
extern int screen_home_screen_home_clock_sec_value;

/* 日历控件变量 */
extern lv_calendar_date_t screen_calendar_calendar_calendar_today;
extern lv_calendar_date_t screen_calendar_calendar_calendar_highlihted_days[1];

/* 日期/星期变量 */
int screen_home_screen_home_clock_year_value = 2024;
int screen_home_screen_home_clock_month_value = 4;
int screen_home_screen_home_clock_day_value = 22;
int screen_home_screen_home_clock_w_day_value = 1;

static const char *week_day_text[] = {
    "星期日", "星期一", "星期二", "星期三", "星期四", "星期五", "星期六"};

/*
 * 解析日期文本，期望格式为 YYYY/MM/DD。
 * 成功时把结果写入 year/month/day，并返回 true。
 * 失败时返回 false，调用方需要走兜底逻辑。
 */
static bool parse_date_text(const char *text, int *year, int *month, int *day)
{
    int y = 0;
    int m = 0;
    int d = 0;

    if (text == NULL)
    {
        return false;
    }

    if (sscanf(text, "%d/%d/%d", &y, &m, &d) != 3)
    {
        return false;
    }

    if (y < 1900 || m < 1 || m > 12 || d < 1 || d > 31)
    {
        return false;
    }

    *year = y;
    *month = m;
    *day = d;
    return true;
}

/*
 * 计算某个日期是星期几。
 * C 库约定：返回值 0~6 分别表示 周日~周六。
 * 返回 -1 表示计算失败。
 */
static int calc_weekday(int year, int month, int day)
{
    struct tm t = {0};

    /* struct tm 的年份从 1900 开始，月份从 0 开始。 */
    t.tm_year = year - 1900;
    t.tm_mon = month - 1;
    t.tm_mday = day;
    /* 设为中午，尽量避开时区/夏令时边界时刻。 */
    t.tm_hour = 12;

    if (mktime(&t) == (time_t)-1)
    {
        return -1;
    }

    return t.tm_wday;
}

/*
 * 获取“当前基准日期”：
 * 1) 优先从 UI 标签读取（用户当前看到的值）；
 * 2) 读取失败时回退到全局缓存变量。
 */
static bool get_date_from_ui_or_cache(lv_ui *ui, int *year, int *month, int *day)
{
    int y = 0;
    int m = 0;
    int d = 0;

    /* 优先使用屏幕上正在显示的日期，避免显示与内部状态不一致。 */
    if (ui != NULL &&
        ui->screen_home_screen_home_date != NULL &&
        lv_obj_is_valid(ui->screen_home_screen_home_date))
    {
        const char *date_text = lv_label_get_text(ui->screen_home_screen_home_date);
        if (parse_date_text(date_text, &y, &m, &d))
        {
            *year = y;
            *month = m;
            *day = d;
            return true;
        }
    }

    /* 如果 UI 还没准备好，就使用缓存值。 */
    if (screen_home_screen_home_clock_year_value >= 1900 &&
        screen_home_screen_home_clock_month_value >= 1 &&
        screen_home_screen_home_clock_month_value <= 12 &&
        screen_home_screen_home_clock_day_value >= 1 &&
        screen_home_screen_home_clock_day_value <= 31)
    {
        *year = screen_home_screen_home_clock_year_value;
        *month = screen_home_screen_home_clock_month_value;
        *day = screen_home_screen_home_clock_day_value;
        return true;
    }

    return false;
}

/*
 * 统一时间写入入口：
 * - 刷新主页日期/星期文本
 * - 更新全局缓存
 * - 同步日历页 today 与高亮日期
 */
static void set_home_time(lv_ui *ui, int year, int month, int day, int w_day, int hour, int min, int sec)
{
    char date_buf[16];

    /* 按固定格式写日期，保证各处解析规则一致。 */
    lv_snprintf(date_buf, sizeof(date_buf), "%04d/%02d/%02d", year, month, day);

    /* 同步更新主页日期标签。 */
    if (ui != NULL &&
        ui->screen_home_screen_home_date != NULL &&
        lv_obj_is_valid(ui->screen_home_screen_home_date))
    {
        lv_label_set_text(ui->screen_home_screen_home_date, date_buf);
    }

    /* 同步更新主页星期标签。 */
    if (ui != NULL &&
        ui->screen_home_screen_home_week != NULL &&
        lv_obj_is_valid(ui->screen_home_screen_home_week))
    {
        if (w_day >= 0 && w_day <= 6)
        {
            lv_label_set_text(ui->screen_home_screen_home_week, week_day_text[w_day]);
        }
        else
        {
            lv_label_set_text(ui->screen_home_screen_home_week, "");
        }
    }

    /* 把本次结果写回缓存，供换天逻辑和其他页面复用。 */
    screen_home_screen_home_clock_year_value = year;
    screen_home_screen_home_clock_month_value = month;
    screen_home_screen_home_clock_day_value = day;
    screen_home_screen_home_clock_w_day_value = w_day;
    screen_home_screen_home_clock_hour_value = hour;
    screen_home_screen_home_clock_min_value = min;
    screen_home_screen_home_clock_sec_value = sec;

    /* 同步日历页的“今天”。 */
    screen_calendar_calendar_calendar_today.year = year;
    screen_calendar_calendar_calendar_today.month = month;
    screen_calendar_calendar_calendar_today.day = day;

    /* 同步日历页的高亮日期（当前项目只用 1 个高亮）。 */
    screen_calendar_calendar_calendar_highlihted_days[0].year = year;
    screen_calendar_calendar_calendar_highlihted_days[0].month = month;
    screen_calendar_calendar_calendar_highlihted_days[0].day = day;

    /* 日历页面对象存在时，立刻刷新对应控件。 */
    if (ui != NULL &&
        ui->screen_calendar_calendar_calendar != NULL &&
        lv_obj_is_valid(ui->screen_calendar_calendar_calendar))
    {
        lv_calendar_set_today_date(ui->screen_calendar_calendar_calendar, year, month, day);
        lv_calendar_set_showed_date(ui->screen_calendar_calendar_calendar, year, month);
        lv_calendar_set_highlighted_dates(ui->screen_calendar_calendar_calendar,
                                          screen_calendar_calendar_calendar_highlihted_days,
                                          1);
    }
}

/*
 * 启动兜底函数：
 * 在 SNTP 还未成功校时前，先确保界面和缓存里有一组可用日期。
 */
void datetime_bootstrap(lv_ui *ui)
{
    int year = 2024;
    int month = 4;
    int day = 22;

    /* 无法从 UI/缓存得到合法日期时，保留默认日期并记录日志。 */
    if (!get_date_from_ui_or_cache(ui, &year, &month, &day))
    {
        ESP_LOGW(TAG, "bootstrap date invalid, fallback to 2024/04/22");
    }

    /* 优先实时计算星期；失败时回退到缓存星期或默认周一。 */
    int w_day = calc_weekday(year, month, day);
    if (w_day < 0 || w_day > 6)
    {
        w_day = (screen_home_screen_home_clock_w_day_value >= 0 &&
                 screen_home_screen_home_clock_w_day_value <= 6)
                    ? screen_home_screen_home_clock_w_day_value
                    : 1;
    }

    set_home_time(ui,
                  year,
                  month,
                  day,
                  w_day,
                  screen_home_screen_home_clock_hour_value,
                  screen_home_screen_home_clock_min_value,
                  screen_home_screen_home_clock_sec_value);
}

/*
 * 每次跨天时调用：把日期推进一天。
 * 注意这里不手写“月底/闰年”规则，而是交给 mktime 归一化处理。
 */
void date_count(lv_ui *ui)
{
    int year = 0;
    int month = 0;
    int day = 0;
    struct tm next_day = {0};

    /* 先拿到当前有效日期；拿不到则先执行一次启动兜底。 */
    if (!get_date_from_ui_or_cache(ui, &year, &month, &day))
    {
        ESP_LOGW(TAG, "date_count base date missing, run bootstrap");
        datetime_bootstrap(ui);
        return;
    }

    /* 只做 +1 天，跨月/跨年由 mktime 自动处理。 */
    next_day.tm_year = year - 1900;
    next_day.tm_mon = month - 1;
    next_day.tm_mday = day + 1;
    next_day.tm_hour = screen_home_screen_home_clock_hour_value;
    next_day.tm_min = screen_home_screen_home_clock_min_value;
    next_day.tm_sec = screen_home_screen_home_clock_sec_value;

    /* 失败时不更新，避免把错误日期写回 UI 和缓存。 */
    if (mktime(&next_day) == (time_t)-1)
    {
        ESP_LOGW(TAG, "date_count mktime failed for %04d/%02d/%02d", year, month, day);
        return;
    }

    set_home_time(ui,
                  next_day.tm_year + 1900,
                  next_day.tm_mon + 1,
                  next_day.tm_mday,
                  next_day.tm_wday,
                  screen_home_screen_home_clock_hour_value,
                  screen_home_screen_home_clock_min_value,
                  screen_home_screen_home_clock_sec_value);
}

/*
 * SNTP 同步完成回调：
 * 1) 把系统时间转本地时间
 * 2) 在 LVGL 互斥锁内刷新 UI 与缓存
 */
static void sntp_finish_callback(struct timeval *tv)
{
    struct tm t;

    localtime_r(&tv->tv_sec, &t);
    /* 访问 LVGL 对象必须持有 UI 锁。 */
    if (lvgl_mux && pdTRUE == xSemaphoreTake(lvgl_mux, portMAX_DELAY))
    {
        set_home_time(&guider_ui,
                      t.tm_year + 1900,
                      t.tm_mon + 1,
                      t.tm_mday,
                      t.tm_wday,
                      t.tm_hour,
                      t.tm_min,
                      t.tm_sec);
        xSemaphoreGive(lvgl_mux);
    }
}

/*
 * 初始化 SNTP 客户端。
 * 只在未启用时初始化一次，避免重复注册和重复启动。
 */
void my_sntp_init(void)
{
    if (!esp_sntp_enabled())
    {
        ESP_LOGI(TAG, "sntp_init");
        /* 使用轮询模式定期与 NTP 服务器同步。 */
        esp_sntp_setoperatingmode(ESP_SNTP_OPMODE_POLL);
        /* 配多个服务器，提高可用性。 */
        esp_sntp_setservername(0, "ntp.aliyun.com");
        esp_sntp_setservername(1, "time.asia.apple.com");
        esp_sntp_setservername(2, "pool.ntp.org");
        /* 同步成功后回调，统一刷新 UI 与缓存。 */
        esp_sntp_set_time_sync_notification_cb(sntp_finish_callback);
        esp_sntp_init();
    }
}

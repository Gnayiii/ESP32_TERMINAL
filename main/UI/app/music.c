#include "music.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "esp_audio_dec_default.h"
#include "esp_audio_simple_dec.h"
#include "esp_audio_simple_dec_default.h"
#include "esp_err.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "es8388.h"
#include "ff.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "myi2s.h"
#include "spi_sd.h"
#include "xl9555.h"
#include "lvgl.h"

static const char *TAG = "music";

#define MUSIC_DIR_PATH "0:/MUSIC"
#define MUSIC_ROOT_PATH "0:/"
#define MP3_PATH_MAX_LEN 320
#define MP3_NAME_MAX_LEN 128

/* 两个静态大数组改为指针（不再占用内部静态 RAM） */
static char (*m_mp3_paths)[MP3_PATH_MAX_LEN] = NULL;
static char (*m_mp3_names)[MP3_NAME_MAX_LEN] = NULL;

static uint16_t m_mp3_count = 0;

/*
 * 下面这组状态变量会被“UI 线程/事件回调”和“音乐任务”共同访问。
 * 使用 volatile 的目的：
 * - 告诉编译器这些值可能在别处被异步修改；
 * - 每次都从内存读取最新值，不做寄存器缓存优化。
 *
 * 语义约定：
 * - m_current_index: 当前正在播的索引（-1 表示无）
 * - m_request_index: 下一个要播的索引（-1 表示无请求）
 * - m_pause_flag: 请求暂停（由播放循环执行硬件暂停）
 * - m_stop_flag: 请求停止/切歌（优先级高于暂停）
 * - m_is_playing: 当前是否处于播放流程
 */
static volatile int16_t m_current_index = -1;
static volatile int16_t m_request_index = -1;
static volatile bool m_pause_flag = false;
static volatile bool m_stop_flag = false;
static volatile bool m_is_playing = false;

/* UI 音量百分比（0~100），播放初始化时会映射到 ES8388 0~33。 */
static volatile uint8_t m_volume_percent = 60;
/* 暂停时是否已做过“硬件静音”动作，避免重复停 I2S/关喇叭。 */
static bool m_pause_hw_muted = false;

/* 将 UI 音量百分比映射到 Codec 音量 */
static uint8_t music_percent_to_codec(uint8_t percent)
{
    if (percent > 100)
    {
        percent = 100;
    }
    return (uint8_t)((percent * 33 + 50) / 100);
}

static void music_apply_volume_to_codec(uint8_t percent)
{
    uint8_t codec_vol = music_percent_to_codec(percent);
    es8388_hpvol_set(codec_vol);
    es8388_spkvol_set(codec_vol);
}

/*
 * 确保音乐文件缓存已分配：
 * - m_mp3_paths 保存完整路径
 * - m_mp3_names 保存显示名称
 * 这里优先用 PSRAM，减少内部 RAM 压力。
 */
static bool ensure_music_cache_alloc(void)
{
    if ((m_mp3_paths != NULL) && (m_mp3_names != NULL))
    {
        return true;
    }

    if (m_mp3_paths == NULL)
    {
        m_mp3_paths = (char (*)[MP3_PATH_MAX_LEN])heap_caps_calloc(
            MUSIC_MAX_FILES, sizeof(*m_mp3_paths),
            MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (m_mp3_paths == NULL)
        {
            ESP_LOGE(TAG, "申请 MP3 路径缓存失败（PSRAM）");
            return false;
        }
    }

    if (m_mp3_names == NULL)
    {
        m_mp3_names = (char (*)[MP3_NAME_MAX_LEN])heap_caps_calloc(
            MUSIC_MAX_FILES, sizeof(*m_mp3_names),
            MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
        if (m_mp3_names == NULL)
        {
            ESP_LOGE(TAG, "申请 MP3 名称缓存失败（PSRAM）");
            free(m_mp3_paths);
            m_mp3_paths = NULL;
            return false;
        }
    }

    ESP_LOGI(TAG, "MP3 缓存已分配到 PSRAM");
    return true;
}

/* 判断是否为 MP3 文件 */
static bool is_mp3_file(const char *name)
{
    size_t len;

    if (name == NULL)
    {
        return false;
    }

    len = strlen(name);
    if (len < 4)
    {
        return false;
    }

    return (tolower((unsigned char)name[len - 4]) == '.') &&
           (tolower((unsigned char)name[len - 3]) == 'm') &&
           (tolower((unsigned char)name[len - 2]) == 'p') &&
           (tolower((unsigned char)name[len - 1]) == '3');
}

/*
 * 扫描指定目录中的 MP3 文件并写入缓存。
 * 只做“平铺扫描”（不递归子目录）。
 */
static uint16_t scan_mp3_list_in_dir(const char *dir_path)
{
    FF_DIR dir;
    FILINFO file_info;
    FRESULT fr;

    fr = f_opendir(&dir, dir_path);
    if (fr != FR_OK)
    {
        ESP_LOGW(TAG, "打开目录失败: %s, fr=%d", dir_path, fr);
        return 0;
    }

    while (m_mp3_count < MUSIC_MAX_FILES)
    {
        fr = f_readdir(&dir, &file_info);
        if (fr != FR_OK)
        {
            ESP_LOGW(TAG, "读取目录失败: fr=%d", fr);
            break;
        }

        if (file_info.fname[0] == '\0')
        {
            break;
        }

        if (file_info.fattrib & AM_DIR)
        {
            continue;
        }

        if (!is_mp3_file(file_info.fname))
        {
            continue;
        }

        {
            size_t dir_len = strlen(dir_path);
            const char *fmt = (dir_len > 0 && dir_path[dir_len - 1] == '/') ? "%s%s" : "%s/%s";
            if (snprintf(m_mp3_paths[m_mp3_count], MP3_PATH_MAX_LEN, fmt, dir_path, file_info.fname) >= MP3_PATH_MAX_LEN)
            {
                continue;
            }
        }

        snprintf(m_mp3_names[m_mp3_count], MP3_NAME_MAX_LEN, "%s", file_info.fname);
        m_mp3_count++;
    }

    f_closedir(&dir);
    return m_mp3_count;
}

/* 目录读取失败时重挂载 SD 并重试一次，支持运行时插卡后恢复扫描。 */
static uint16_t scan_mp3_list_with_remount_retry(const char *dir_path)
{
    uint16_t before = m_mp3_count;
    uint16_t after = scan_mp3_list_in_dir(dir_path);

    if (after > before)
    {
        return after;
    }

    ESP_LOGW(TAG, "目录扫描为空，尝试重挂载 SD 后重试: %s", dir_path);
    if (sd_spi_init() != ESP_OK)
    {
        ESP_LOGW(TAG, "重挂载 SD 失败，放弃重试");
        return after;
    }

    return scan_mp3_list_in_dir(dir_path);
}

/* 扫描 MP3 文件 */
uint16_t music_scan_files(void)
{
    /* 每次扫描前确保缓存可用，避免旧指针导致越界访问。 */
    if (!ensure_music_cache_alloc())
    {
        m_mp3_count = 0;
        m_current_index = -1;
        m_request_index = -1;
        return 0;
    }

    /* 先扫 MUSIC 子目录，若为空再扫根目录。 */
    m_mp3_count = 0;
    scan_mp3_list_with_remount_retry(MUSIC_DIR_PATH);

    if (m_mp3_count == 0)
    {
        scan_mp3_list_with_remount_retry(MUSIC_ROOT_PATH);
    }

    if (m_current_index >= (int16_t)m_mp3_count)
    {
        m_current_index = -1;
    }

    if (m_request_index >= (int16_t)m_mp3_count)
    {
        m_request_index = -1;
    }

    ESP_LOGI(TAG, "扫描完成，MP3 数量: %u", (unsigned int)m_mp3_count);
    return m_mp3_count;
}

/* 获取 MP3 文件总数 */
uint16_t music_get_count(void)
{
    return m_mp3_count;
}

/* 获取 MP3 文件名称 */
const char *music_get_name(uint16_t index)
{
    if ((m_mp3_names == NULL) || (index >= m_mp3_count))
    {
        return NULL;
    }

    return m_mp3_names[index];
}

/* 获取当前播放的 MP3 文件索引 */
int16_t music_get_current_index(void)
{
    return m_current_index;
}

/* 获取当前播放的 MP3 文件名称 */
const char *music_get_current_name(void)
{
    if ((m_mp3_names == NULL) ||
        (m_current_index < 0) ||
        (m_current_index >= (int16_t)m_mp3_count))
    {
        return NULL;
    }

    return m_mp3_names[m_current_index];
}

/* 请求播放指定索引的 MP3 文件 */
void music_request_play(uint16_t index)
{
    if (index >= m_mp3_count)
    {
        return;
    }

    /*
     * 通过“请求索引 + stop_flag”通知播放任务切歌：
     * 当前解码循环会感知 stop_flag 后退出，再进入新索引播放。
     */
    m_request_index = (int16_t)index;
    m_pause_flag = false;
    m_stop_flag = true;
}

/* 切换暂停状态 */
void music_toggle_pause(void)
{
    if ((m_current_index < 0) || (!m_is_playing))
    {
        return;
    }

    /* 这里只改标志位，真正停/开喇叭在播放循环中执行。 */
    m_pause_flag = !m_pause_flag;
}

/* 检查是否处于暂停状态 */
bool music_is_paused(void)
{
    return m_pause_flag;
}

/* 检查是否正在播放 */
bool music_is_playing(void)
{
    return m_is_playing;
}

/* 停止播放 */
void music_stop(void)
{
    /* 置 stop_flag 后，播放循环会在下一次轮询尽快退出。 */
    m_request_index = -1;
    m_pause_flag = false;
    m_stop_flag = true;
}

/* 启用/禁用扬声器 */
static void music_speaker_enable(bool enable)
{
    /* XL9555: 0=enable speaker, 1=disable speaker */
    xl9555_pin_write(SPK_EN_IO, enable ? 0 : 1);
}

/*
 * 初始化音频输出链路：I2S + ES8388。
 * 成功后允许扬声器输出。
 */
static bool mp3_output_init(void)
{
    esp_err_t err = myi2s_init();
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "I2S init failed: %s", esp_err_to_name(err));
        return false;
    }
    es8388_adda_cfg(1, 0);
    es8388_input_cfg(0);
    es8388_output_cfg(1, 1);
    music_apply_volume_to_codec(m_volume_percent);
    music_speaker_enable(true);
    m_pause_hw_muted = false;
    return true;
}

/* 设置音量 */
void music_set_volume(uint8_t percent)
{
    if (percent > 100)
    {
        percent = 100;
    }

    m_volume_percent = percent;
    music_apply_volume_to_codec(percent);
}

/* 获取音量 */
uint8_t music_get_volume(void)
{
    return m_volume_percent;
}

/*
 * 处理播放控制命令（暂停/停止）：
 * - 暂停：停 I2S 并关闭喇叭，循环等待恢复
 * - 停止：清理状态并通知上层本次播放结束
 */
static bool mp3_handle_ctrl_cmd(mp3_play_ret_t *play_ret)
{
    /*
     * 暂停是“软暂停”：循环不退出，仅停止输出并等待恢复。
     * 这样恢复时不需要从头重新打开文件。
     */
    while (m_pause_flag && !m_stop_flag)
    {
        if (!m_pause_hw_muted)
        {
            i2s_trx_stop();
            music_speaker_enable(false);
            m_pause_hw_muted = true;
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }

    if (m_stop_flag)
    {
        music_speaker_enable(false);
        m_pause_hw_muted = false;
        m_stop_flag = false;
        if (play_ret != NULL)
        {
            *play_ret = MP3_PLAY_RET_STOPPED;
        }
        return true;
    }

    return false;
}

/*
 * 单文件 MP3 播放主流程：
 * 1) 打开文件
 * 2) 初始化解码器
 * 3) 循环读取 -> 解码 -> I2S 输出
 * 4) 统一清理资源
 */
static mp3_play_ret_t mp3_play_file(const char *path)
{
    FRESULT f_res;
    FIL mp3_file;
    UINT bytes_read = 0;
    uint8_t *read_buf = NULL;
    uint8_t *decode_buf = NULL;
    uint32_t decode_buf_size = MP3_DECODE_BUFSIZE;
    uint64_t file_size = 0;
    bool i2s_cfg_done = false;
    mp3_play_ret_t play_ret = MP3_PLAY_RET_ERROR;

    esp_audio_err_t a_ret;
    bool decoder_registered = false;
    bool simple_decoder_registered = false;
    bool decoder_opened = false;
    esp_audio_simple_dec_handle_t simple_dec = NULL;
    esp_audio_simple_dec_info_t dec_info = {0};

    if (path == NULL)
    {
        return MP3_PLAY_RET_ERROR;
    }

    ESP_LOGI("mem", "DMA free=%u largest=%u",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA),
             (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA));

    memset(&mp3_file, 0, sizeof(mp3_file));

    /* 打开待播放文件，失败直接返回。 */
    f_res = f_open(&mp3_file, (const TCHAR *)path, FA_READ);
    if (f_res != FR_OK)
    {
        ESP_LOGE(TAG, "打开 MP3 失败: %s, fr=%d", path, f_res);
        return MP3_PLAY_RET_ERROR;
    }

    file_size = (uint64_t)f_size(&mp3_file);
    ESP_LOGI(TAG, "开始播放: %s, size=%llu", path, (unsigned long long)file_size);

    /* 注册解码能力（可能已注册，已注册不视为错误）。 */
    a_ret = esp_audio_dec_register_default();
    if ((a_ret != ESP_AUDIO_ERR_OK) && (a_ret != ESP_AUDIO_ERR_ALREADY_EXIST))
    {
        ESP_LOGE(TAG, "注册解码器失败: %d", a_ret);
        f_close(&mp3_file);
        return MP3_PLAY_RET_ERROR;
    }
    decoder_registered = true;

    a_ret = esp_audio_simple_dec_register_default();
    if ((a_ret != ESP_AUDIO_ERR_OK) && (a_ret != ESP_AUDIO_ERR_ALREADY_EXIST))
    {
        ESP_LOGE(TAG, "注册简易解码器失败: %d", a_ret);
        goto exit;
    }
    simple_decoder_registered = true;

    /* 打开 MP3 简易解码器句柄。 */
    {
        esp_audio_simple_dec_cfg_t dec_cfg = {
            .dec_type = ESP_AUDIO_SIMPLE_DEC_TYPE_MP3,
            .dec_cfg = NULL,
            .cfg_size = 0,
            .use_frame_dec = false,
        };

        a_ret = esp_audio_simple_dec_open(&dec_cfg, &simple_dec);
        if ((a_ret != ESP_AUDIO_ERR_OK) || (simple_dec == NULL))
        {
            ESP_LOGE(TAG, "打开 MP3 解码器失败: %d", a_ret);
            goto exit;
        }
    }
    decoder_opened = true;

    /* 申请读缓冲与解码缓冲。 */
    read_buf = (uint8_t *)malloc(MP3_READ_BUFSIZE);
    decode_buf = (uint8_t *)malloc(decode_buf_size);
    if ((read_buf == NULL) || (decode_buf == NULL))
    {
        ESP_LOGE(TAG, "申请解码缓冲区失败");
        goto exit;
    }

    /* 初始化输出硬件。 */
    if (!mp3_output_init())
    {
        goto exit;
    }
    vTaskDelay(pdMS_TO_TICKS(20));

    /* 外层按块读取文件。 */
    while (1)
    {
        if (mp3_handle_ctrl_cmd(&play_ret))
        {
            goto exit;
        }

        f_res = f_read(&mp3_file, read_buf, MP3_READ_BUFSIZE, &bytes_read);
        if (f_res != FR_OK)
        {
            ESP_LOGE(TAG, "读取 MP3 失败, fr=%d", f_res);
            goto exit;
        }

        if (bytes_read == 0)
        {
            play_ret = MP3_PLAY_RET_FINISHED;
            break;
        }

        esp_audio_simple_dec_raw_t raw = {
            .buffer = read_buf,
            .len = bytes_read,
            /* eos=true 表示这批数据已到文件末尾，便于解码器处理尾帧。 */
            .eos = ((uint64_t)f_tell(&mp3_file) >= file_size),
            .consumed = 0,
            .frame_recover = ESP_AUDIO_SIMPLE_DEC_RECOVERY_NONE,
        };

        /* 内层处理“当前块”中的全部数据，直到被完全消费。 */
        while (raw.len)
        {
            esp_audio_simple_dec_out_t out_frame = {
                .buffer = decode_buf,
                .len = decode_buf_size,
                .needed_size = 0,
                .decoded_size = 0,
            };

            if (mp3_handle_ctrl_cmd(&play_ret))
            {
                goto exit;
            }

            a_ret = esp_audio_simple_dec_process(simple_dec, &raw, &out_frame);

            /* 输出缓冲不够时扩容，再重试本次解码。 */
            if (a_ret == ESP_AUDIO_ERR_BUFF_NOT_ENOUGH)
            {
                uint8_t *new_buf = (uint8_t *)realloc(decode_buf, out_frame.needed_size);
                if (new_buf == NULL)
                {
                    ESP_LOGE(TAG, "扩展解码缓冲区失败");
                    goto exit;
                }
                decode_buf = new_buf;
                decode_buf_size = out_frame.needed_size;
                continue;
            }

            if ((a_ret != ESP_AUDIO_ERR_OK) && (raw.consumed == 0))
            {
                ESP_LOGE(TAG, "MP3 解码失败: %d", a_ret);
                goto exit;
            }

            if (raw.consumed > raw.len)
            {
                /* 防御性保护：异常情况下避免无符号下溢。 */
                raw.len = 0;
            }
            else
            {
                /*
                 * “推进输入窗口”：
                 * - len 减去已消耗字节
                 * - buffer 前移到未消费数据起点
                 */
                raw.len -= raw.consumed;
                raw.buffer += raw.consumed;
            }

            if (out_frame.decoded_size > 0)
            {
                if (m_pause_hw_muted)
                {
                    music_speaker_enable(true);
                    m_pause_hw_muted = false;
                }

                if (esp_audio_simple_dec_get_info(simple_dec, &dec_info) == ESP_AUDIO_ERR_OK)
                {
                    if ((!i2s_cfg_done) && dec_info.sample_rate && dec_info.bits_per_sample)
                    {
                        /* 首帧拿到真实采样参数后再配置 I2S，避免错速播放。 */
                        i2s_set_samplerate_bits_sample((int)dec_info.sample_rate, (int)dec_info.bits_per_sample);
                        i2s_cfg_done = true;
                    }
                }

                i2s_tx_write(out_frame.buffer, out_frame.decoded_size);
            }

            /* 解码器既没有消耗输入，也没产出数据，跳出避免死循环。 */
            if ((raw.consumed == 0) && (out_frame.decoded_size == 0))
            {
                break;
            }
        }
    }

exit:
    /* 统一收尾：先关声音，再回收软硬件资源。 */
    music_speaker_enable(false);
    m_pause_hw_muted = false;
    i2s_trx_stop();
    i2s_deinit();

    if (decoder_opened)
    {
        esp_audio_simple_dec_close(simple_dec);
    }

    if (simple_decoder_registered)
    {
        esp_audio_simple_dec_unregister_default();
    }

    if (decoder_registered)
    {
        esp_audio_dec_unregister_default();
    }

    /* 即使前面失败也调用 close；FatFs 会处理未打开对象的状态。 */
    f_close(&mp3_file);

    if (read_buf != NULL)
    {
        free(read_buf);
    }

    if (decode_buf != NULL)
    {
        free(decode_buf);
    }

    return play_ret;
}

/* 开始播放 */
void music_start(void)
{
    int16_t play_index = m_request_index;
    char play_path[MP3_PATH_MAX_LEN];
    mp3_play_ret_t play_ret;

    /*
     * 本函数通常在音乐任务循环中被周期调用。
     * 若有播放请求则执行一次“完整播放”，播放结束后返回。
     */
    if ((m_mp3_paths == NULL) ||
        (play_index < 0) ||
        (play_index >= (int16_t)m_mp3_count))
    {
        vTaskDelay(pdMS_TO_TICKS(20));
        return;
    }

    m_request_index = -1;
    /* 新一轮播放开始前清除旧控制状态。 */
    m_stop_flag = false;
    m_pause_flag = false;
    m_current_index = play_index;
    m_is_playing = true;
    ESP_LOGI(TAG, "准备播放索引: %d", (int)play_index);

    snprintf(play_path, sizeof(play_path), "%s", m_mp3_paths[play_index]);
    play_ret = mp3_play_file(play_path);

    m_is_playing = false;
    m_pause_flag = false;

    if ((play_ret == MP3_PLAY_RET_FINISHED) &&
        (m_request_index < 0) &&
        (m_mp3_count > 0))
    {
        int16_t next_index = (int16_t)((play_index + 1) % m_mp3_count);
        m_request_index = next_index;
        ESP_LOGI(TAG, "自动下一首: %d", (int)next_index);
    }
}

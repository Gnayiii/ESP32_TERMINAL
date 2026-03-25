#ifndef __MP3PLAY_H
#define __MP3PLAY_H

#include <stdbool.h>
#include <stdint.h>

#define MP3_READ_BUFSIZE 2048
#define MP3_DECODE_BUFSIZE 8192
#define MUSIC_MAX_FILES 128

/* 播放返回结果 */
typedef enum
{
    MP3_PLAY_RET_ERROR = -1,
    MP3_PLAY_RET_FINISHED = 0,
    MP3_PLAY_RET_STOPPED = 1,
} mp3_play_ret_t;

/* 扫描/列表 */
uint16_t music_scan_files(void);
uint16_t music_get_count(void);
const char *music_get_name(uint16_t index);
int16_t music_get_current_index(void);
const char *music_get_current_name(void);

/* 控制 */
void music_request_play(uint16_t index);
void music_toggle_pause(void);
bool music_is_paused(void);
bool music_is_playing(void);
void music_stop(void);
void music_set_volume(uint8_t percent);
uint8_t music_get_volume(void);

/* 由 music_task 周期调用 */
void music_start(void);

#endif

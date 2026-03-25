/*
 * 2048 分数业务层（与 LVGL 解耦）
 * 职责：
 * 1. 维护最高分
 * 2. 最高分更新时写入 Flash
 */

#ifndef __GAME_H__
#define __GAME_H__

#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/* 初始化游戏分数存储模块（可重复调用）。 */
esp_err_t game_score_init(void);

/* 获取当前缓存中的最高分。 */
uint32_t game_get_best_score(void);

/*
 * 尝试用当前分数更新最高分。
 * - 仅当 current_score > best_score 时才会更新并写入 Flash。
 * - 每次更新写入一个新的空闲槽位。
 *
 * @param current_score 当前分数
 * @param out_best_score 输出最新最高分，可为 NULL
 * @param out_updated    是否发生更新，可为 NULL
 * @return ESP_OK 成功；否则返回错误码
 */
esp_err_t game_try_update_best_score(uint32_t current_score,
									 uint32_t *out_best_score,
									 bool *out_updated);

#ifdef __cplusplus
}
#endif

#endif /* __GAME_H__ */

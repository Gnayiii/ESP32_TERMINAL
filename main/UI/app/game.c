#include "game.h"

#include <stdio.h>
#include <string.h>

#include "sdkconfig.h"
#include "esp_log.h"
#include "nvs.h"
#include "nvs_flash.h"

#define TAG "game_biz"

/* NVS 命名空间与槽位配置。 */
#define GAME_NVS_NAMESPACE      "game2048"
#define GAME_SCORE_SLOT_MAX     256

/* 模块级缓存状态：
 * g_best_score: 运行期缓存的历史最高分
 * g_next_slot:  下一次写入的槽位序号（空槽）
 * g_inited:     是否已完成 NVS 初始化与槽位扫描
 */
static bool g_inited = false;
static uint32_t g_best_score = 0;
static uint16_t g_next_slot = 0;

static void game_make_slot_key(uint16_t slot, char key[16])
{
	/* NVS key 最长 15 字节（不含 '\0'）。 */
	snprintf(key, 16, "s%04u", (unsigned)slot);
}

static esp_err_t game_scan_slots_locked(nvs_handle_t nvs)
{
	/* 启动扫描策略：从 0 号槽位开始顺序读取。
	 * - 读到有效值：参与 best 比较，并推进 next_slot
	 * - 遇到 NOT_FOUND：说明该槽位为空，停止扫描
	 */
	uint32_t score = 0;
	g_best_score = 0;
	g_next_slot = 0;

	for (uint16_t i = 0; i < GAME_SCORE_SLOT_MAX; i++) {
		char key[16];
		game_make_slot_key(i, key);

		esp_err_t err = nvs_get_u32(nvs, key, &score);
		if (err == ESP_OK) {
			if (score > g_best_score) {
				g_best_score = score;
			}
			g_next_slot = (uint16_t)(i + 1);
			continue;
		}

		if (err == ESP_ERR_NVS_NOT_FOUND) {
			g_next_slot = i;
			return ESP_OK;
		}

		return err;
	}

	return ESP_OK;
}

esp_err_t game_score_init(void)
{
    /* 幂等初始化：避免重复打开 NVS、重复扫描槽位。 */
	if (g_inited) {
		return ESP_OK;
	}

	esp_err_t err = nvs_flash_init();
	/* NVS 分区异常（页满/版本变化）时，按官方流程擦除后重建。 */
	if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
		ESP_ERROR_CHECK(nvs_flash_erase());
		err = nvs_flash_init();
	}
	if (err != ESP_OK) {
		ESP_LOGE(TAG, "nvs_flash_init failed: %s", esp_err_to_name(err));
		return err;
	}

	nvs_handle_t nvs;
	err = nvs_open(GAME_NVS_NAMESPACE, NVS_READWRITE, &nvs);
	if (err != ESP_OK) {
		ESP_LOGE(TAG, "nvs_open failed: %s", esp_err_to_name(err));
		return err;
	}

	err = game_scan_slots_locked(nvs);
	nvs_close(nvs);
	if (err != ESP_OK) {
		ESP_LOGE(TAG, "scan slots failed: %s", esp_err_to_name(err));
		return err;
	}

	g_inited = true;
	ESP_LOGI(TAG, "init ok, best=%lu, next_slot=%u",
			 (unsigned long)g_best_score, (unsigned)g_next_slot);
	return ESP_OK;
}

uint32_t game_get_best_score(void)
{
    /* 只返回缓存值，不触发 Flash 读写。 */
	return g_best_score;
}

esp_err_t game_try_update_best_score(uint32_t current_score,
									 uint32_t *out_best_score,
									 bool *out_updated)
{
    /* 入口语义：仅当 current_score 严格大于历史最高分时，才会写入 Flash。 */
	esp_err_t err = game_score_init();
	if (err != ESP_OK) {
		return err;
	}

	if (out_updated != NULL) {
		*out_updated = false;
	}

	if (current_score <= g_best_score) {
		if (out_best_score != NULL) {
			*out_best_score = g_best_score;
		}
		return ESP_OK;
	}

	nvs_handle_t nvs;
	err = nvs_open(GAME_NVS_NAMESPACE, NVS_READWRITE, &nvs);
	if (err != ESP_OK) {
		return err;
	}

	/* 槽位写满后清空命名空间，重新从空槽开始写。
	 * 这样可以继续保持“每次更新写到新槽位”的行为。 */
	if (g_next_slot >= GAME_SCORE_SLOT_MAX) {
		err = nvs_erase_all(nvs);
		if (err != ESP_OK) {
			nvs_close(nvs);
			return err;
		}
		err = nvs_commit(nvs);
		if (err != ESP_OK) {
			nvs_close(nvs);
			return err;
		}
		g_next_slot = 0;
	}

	char key[16];
	/* 关键点：每次最高分更新都写入“当前空槽”，然后 next_slot 自增。 */
	game_make_slot_key(g_next_slot, key);
	err = nvs_set_u32(nvs, key, current_score);
	if (err == ESP_OK) {
		err = nvs_commit(nvs);
	}
	nvs_close(nvs);

	if (err != ESP_OK) {
		return err;
	}

	g_best_score = current_score;
	g_next_slot++;

	if (out_best_score != NULL) {
		*out_best_score = g_best_score;
	}
	if (out_updated != NULL) {
		*out_updated = true;
	}

	ESP_LOGI(TAG, "best updated: %lu, slot=%u",
			 (unsigned long)g_best_score,
			 (unsigned)(g_next_slot - 1));
	return ESP_OK;
}

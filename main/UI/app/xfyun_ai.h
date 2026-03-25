#ifndef __XFYUN_AI_H__
#define __XFYUN_AI_H__

#include <stdbool.h>
#include <stddef.h>

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    XFYUN_AI_STATE_IDLE = 0, /* 空闲：没有进行中的请求 */
    XFYUN_AI_STATE_RUNNING,  /* 进行中：已发起请求，正在接收流式回复 */
    XFYUN_AI_STATE_DONE,     /* 完成：收到完整回复或正常结束 */
    XFYUN_AI_STATE_ERROR     /* 失败：请求过程中出现错误 */
} xfyun_ai_run_state_t;

/* 初始化 AI 模块。
 * 可重复调用；首次调用会创建互斥锁与完成信号量。
 */
esp_err_t xfyun_ai_init(void);

/* 判断是否已填写鉴权配置（APPID/APIKey/APISecret/ModelID）。 */
bool xfyun_ai_has_config(void);

/* 查询当前是否有请求在执行。 */
bool xfyun_ai_is_busy(void);

/* 发起一次 AI 问答请求。
 * @param question 用户问题（UTF-8 文本，不能为空）
 * @return
 * - ESP_OK: 请求任务创建成功
 * - ESP_ERR_INVALID_ARG: 参数为空
 * - ESP_ERR_INVALID_STATE: 配置缺失或已有请求在执行
 * - ESP_ERR_TIMEOUT: 资源锁获取超时
 * - ESP_ERR_NO_MEM/ESP_FAIL: 资源不足或任务创建失败
 */
esp_err_t xfyun_ai_request(const char *question);

/* 获取当前运行状态。 */
xfyun_ai_run_state_t xfyun_ai_get_state(void);

/* 读取当前累计回复文本。
 * @param buf      输出缓存
 * @param buf_size 输出缓存大小，必须 > 0
 */
void xfyun_ai_get_answer(char *buf, size_t buf_size);

/* 读取错误信息文本。
 * @param buf      输出缓存
 * @param buf_size 输出缓存大小，必须 > 0
 */
void xfyun_ai_get_error(char *buf, size_t buf_size);

/* 重置显示缓存与状态。
 * 注意：若请求仍在执行，仅清空缓存，不会强制中断任务。
 */
void xfyun_ai_reset(void);

/* 中止当前会话。
 * 行为：主动关闭 WebSocket，并将当前请求置为错误结束（会话已取消）。
 */
void xfyun_ai_abort(void);

#ifdef __cplusplus
}
#endif

#endif /* __XFYUN_AI_H__ */

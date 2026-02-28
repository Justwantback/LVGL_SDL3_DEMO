#ifndef __UI_PARAMS_H__
#define __UI_PARAMS_H__

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* --- 事件参数结构体定义 --- */

/**
 * @brief 时间更新事件参数
 */
typedef struct {
    uint8_t hour;   /* 小时 (0-23) */
    uint8_t minute; /* 分钟 (0-59) */
} ui_event_param_time_t;

/**
 * @brief 电池状态事件参数
 */
typedef struct {
    uint8_t level;      /* 电池图标等级 (0-4) */
    bool is_charging;   /* 是否正在充电 */
} ui_event_param_bat_t;

#ifdef __cplusplus
}
#endif

#endif /* __UI_PARAMS_H__ */

/*
 * 应用层事件定义（UI / Logic 共享）
 */

#ifndef APP_EVENTS_H__
#define APP_EVENTS_H__

#include "smev/smev.h"

typedef enum ui_disp_update_mask {
    UI_DISP_UPDATE_NONE       = 0,
    UI_DISP_UPDATE_TIME       = 1u << 0,
    UI_DISP_UPDATE_COUNTER    = 1u << 1,
    UI_DISP_UPDATE_LOGIC_TICK = 1u << 2,
} ui_disp_update_mask_t;

// Not used
typedef struct ui_disp_param {
    uint8_t update_mask;
    char    time_text[16];
    int     counter;
    int     logic_tick;
} ui_disp_param_t;

enum {
    EVT_UI_DISP_START = SMEV_EVT_USER,
    EVT_UI_DISP_DESKTOP,          // 显示桌面
    EVT_UI_UPDATE_DESKTOP,        // 更新桌面
    EVT_UI_DISP_ADV,              // 显示广告页面
    EVT_UI_UPDATE_ADV,            // 更新广告页面
    EVT_UI_MAX
};

#define SMEV_TOPIC_MAX  EVT_UI_MAX

#endif

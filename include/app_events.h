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

typedef enum {
    EVT_UI_DISP_START = SMEV_EVT_USER,
    EVT_UI_DISP_DESKTOP,              // 显示桌面
    EVT_UI_UPDATE_DESKTOP,            // 更新桌面
    EVT_UI_DISP_AD_ROTATION,          // 显示广告页面
    EVT_UI_DISP_FUNC_MENU,            // 显示功能菜单（主屏）
    EVT_UI_UPDATE_FUNC_MENU,          // 更新功能菜单
    EVT_UI_DISP_GOODS_ADD,            // 显示商品添加（主屏）
    EVT_UI_UPDATE_GOODS_ADD,          // 更新商品添加
    EVT_UI_DISP_PROMPT,               // 显示提示（主屏）
    EVT_UI_UPDATE_PROMPT,             // 更新提示
    EVT_UI_DISP_PIN_ENTRY,            // 显示 PIN 输入（主屏）
    EVT_UI_UPDATE_PIN_ENTRY,          // 更新 PIN 输入
    EVT_UI_DISP_TRANS_METHOD_SELECT,   // 显示交易方式选择（主屏）
    EVT_UI_UPDATE_TRANS_METHOD_SELECT, // 更新交易方式选择
    EVT_UI_DISP_AMOUNT_INPUT,          // 显示金额输入（主屏）
    EVT_UI_UPDATE_AMOUNT_INPUT,        // 更新金额输入
    EVT_UI_DISP_MAX
}EVT_UI_DISP_EVENT;

typedef enum {
    EVT_LOGIC_START = EVT_UI_DISP_MAX,
    EVT_LOGIC_TICK = EVT_LOGIC_START,  // 逻辑层定时 tick（由 logic 线程投递）
    EVT_FUNC_MENU_PRESSED,             // 功能菜单被按下
    EVT_NUMBER_BUTTON_PRESSED,         // 数字按钮被按下
    EVT_LOGIC_MAX,
}EVT_LOGIC_EVENT;

typedef enum {
    EVT_PUB_ENTER = EVT_LOGIC_MAX,
    EVT_PUB_CANCEL,
    EVT_PUB_CLEAR,
    EVT_PUB_MAX,
    EVT_USER_MAX = EVT_PUB_MAX
}EVT_PUB_EVENT;

#define SMEV_TOPIC_MAX  EVT_USER_MAX

#endif

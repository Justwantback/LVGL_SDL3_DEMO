#ifndef __UI_COMPONENT_NAV_BAR_H__
#define __UI_COMPONENT_NAV_BAR_H__

#include "comps.h"
#include "lvgl.h"
#include "ui_cfg.h"

// Preset variables
#define UI_PRESET_NAV_BAR_HEIGHT                 40
#define UI_PRESET_NAV_BAR_BG_COLOR               0xFFFFFF
#define UI_PRESET_NAV_BAR_BG_OPA                 0
#define UI_PRESET_NAV_BAR_TEXT_COLOR             0x000000
#define UI_PRESET_NAV_BAR_TEXT_SIZE              16
#define UI_PRESET_NAV_BAR_LEFT_SPACE             10
#define UI_PRESET_NAV_BAR_RIGHT_SPACE            10

// user defined variables
typedef struct ui_nav_bar_data{
    int height;
    int bg_color;
    int bg_opa;
    int text_color;
    int text_size;
    int left_space;
    int right_space;
}ui_nav_bar_data_t;

typedef struct ui_nav_bar{
    ui_component_t component;
    ui_nav_bar_data_t data;
} ui_nav_bar_t;


/**
 * 创建导航栏
 */
ui_nav_bar_t *ui_nav_bar_create(lv_obj_t *parent);

/**
 * 初始化导航栏
 */
int ui_nav_bar_init(ui_nav_bar_t *nav_bar, ui_nav_bar_data_t *data);

/**
 * 添加导航栏项
 */
int ui_nav_bar_add_item(ui_nav_bar_t *nav_bar, const char *text);




#endif
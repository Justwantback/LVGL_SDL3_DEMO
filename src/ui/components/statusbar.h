#ifndef __UI_COMPONENT_STATUSBAR_H__
#define __UI_COMPONENT_STATUSBAR_H__

#include "../comps.h"
#include "lvgl/lvgl.h"
#include <stdbool.h>
// Preset variables
#define UI_PRESET_STATUSBAR_HEIGHT                 20
#define UI_PRESET_STATUSBAR_BG_COLOR               0x000000
#define UI_PRESET_STATUSBAR_BG_OPA                 255
#define UI_PRESET_STATUSBAR_ICON_GAP               10
#define UI_PRESET_STATUSBAR_PADDING_X              15

// user defined variables
typedef struct {
    int wifi_level;
    int lte_level;
    int battery_level;
    bool battery_charging;
}ui_statusbar_icon_state_t;

typedef struct{
    int height;
    int bg_color;
    int bg_opa;
    int text_color;
    int left_space;
    int right_space;
}ui_statusbar_data_t;

typedef struct{
    ui_component_t component;
    lv_obj_t *left_box;
    lv_obj_t *right_box;
    lv_obj_t *time_label;
    lv_obj_t *wifi_icon;
    lv_obj_t *lte_icon;
    lv_obj_t *battery_icon;
    lv_timer_t *battery_anim_timer;
    int battery_anim_index;
    ui_statusbar_data_t data;
    ui_statusbar_icon_state_t states;
}ui_statusbar_t;

/**
 * 创建预配置的状态栏
 */
ui_statusbar_t *ui_statusbar_create(lv_obj_t *parent);

/**
 * 初始化状态栏
 */
int ui_statusbar_init(ui_statusbar_t *statusbar, ui_statusbar_data_t *data, ui_statusbar_icon_state_t *icon_state);


#endif /* __UI_COMPONENT_STATUSBAR_H__ */

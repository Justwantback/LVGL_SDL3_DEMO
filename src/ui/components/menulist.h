#ifndef __MENULIST_H__
#define __MENULIST_H__

#include "lvgl.h"
#include "comps.h"
#include "input_box/input_box.h"
#ifdef __cplusplus
extern "C" {
#endif

// Preset variables
#define UI_PRESET_MENULIST_LINE_SPACE                  5               // Item space
#define UI_PRESET_MENULIST_LINE_HEIGHT                 40              // Item height
#define UI_PRESET_MENULIST_CONTAINER_BG_COLOR          0x000000        // Container background color
#define UI_PRESET_MENULIST_ITEM_BG_COLOR               0x000000        // Item backgorund color
#define UI_PRESET_MENULIST_ITEM_HIGHLIGHT_COLOR        0x000000        // Selected item highlight color
#define UI_PRESET_MENULIST_ENABLE_SCROLL               1               // Enable scroll by default
#define UI_PRESET_MENULIST_MAX_ITEM                    32              // Max item count

// user defined variables
typedef struct ui_menulist_data{
    int line_space;
    int line_height;
    int bg_color;
    int bg_opa;
    int item_color;
    int highlight_color;
    int enable_scroll;
}ui_menulist_data_t;

typedef struct ui_menulist{
    ui_component_t component;
    ui_menulist_data_t data;
} ui_menulist_t;



/**
 * 创建菜单列表组件
 * @param parent 父对象
 * @param w 宽度 (可以传 lv_pct(100) 等值，但在C中通常是int，如果是坐标值则int)
 *          为了灵活性，这里设计为 int, 内部使用 lv_obj_set_size. 
 *          如果需要百分比，建议创建后手动设置，或者此处约定 -1 为 100%
 * @param h 高度
 * @return 列表容器对象
 */
ui_menulist_t *ui_create_menulist(lv_obj_t *parent);

/**
 * 添加菜单项 (按钮)
 * @param list 菜单列表对象
 * @param text 按钮文本
 * @param click_cb 点击事件回调
 * @return 新创建的按钮对象
 */
lv_obj_t *ui_menulist_add_item_text(ui_menulist_t *menulist, const char *text, lv_event_cb_t click_cb);

/**
 * 设置选中项 (高亮)
 * @param list 菜单列表对象
 * @param index 索引 (0 based)
 */
void ui_menulist_set_selected(ui_menulist_t *menulist, int index);

/**
 * 获取当前选中项索引
 * @param list 菜单列表对象
 * @return 索引，无选中返回 -1
 */
int ui_menulist_get_selected(ui_menulist_t *menulist);

/**
 * 添加带输入框的菜单项
 * @param menulist 菜单列表对象
 * @param text 左侧标签文本
 * @param input_box_data 输入框配置
 * @param click_cb 点击回调（可选）
 * @return 新创建的项容器对象
 */
lv_obj_t *ui_menulist_add_item_input_item(ui_menulist_t *menulist, const char *text,
    const ui_input_box_data_t *input_box_data, lv_event_cb_t click_cb);

/**
 * 获取指定索引处的 input_box（仅 input_item 有，text_item 返回 NULL）
 */
ui_input_box_t *ui_menulist_get_input_box_at_index(ui_menulist_t *menulist, int index);

/**
 * 处理按键事件：选中项为 input_item 时转发给 input_box，否则处理上下键导航
 * 由包含 menulist 的页面在 LV_EVENT_KEY 回调中调用
 */
void ui_menulist_handle_key(ui_menulist_t *menulist, lv_event_t *e);

#ifdef __cplusplus
}
#endif

#endif /* __MENULIST_H__ */

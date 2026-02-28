#include "menulist.h"
#include "comps.h"
#include <stdio.h>
#include <stdlib.h>
#include "ui_cfg.h"




static void on_menulist_delete(lv_event_t *e)
{
    void *user_data = lv_event_get_user_data(e);
    if (user_data) {
        free(user_data);
    }
}

ui_menulist_data_t ui_menulist_get_default_data()
{
    ui_menulist_data_t data;
    data.line_space = UI_PRESET_MENULIST_LINE_SPACE;
    data.line_height = UI_PRESET_MENULIST_LINE_HEIGHT;
    data.bg_color = UI_PRESET_MENULIST_CONTAINER_BG_COLOR;
    data.item_color = UI_PRESET_MENULIST_ITEM_BG_COLOR;
    data.highlight_color = UI_PRESET_MENULIST_ITEM_HIGHLIGHT_COLOR;
    data.enable_scroll = UI_PRESET_MENULIST_ENABLE_SCROLL;
    return data;
}

/* 定义选中项的样式，可以在 create 时初始化，这里简化处理 */
ui_menulist_t *ui_create_menulist(lv_obj_t *parent)
{
    /* 创建列表容器 */
    ui_menulist_t *menulist = ui_component_create(parent, sizeof(ui_menulist_t));
    if (!menulist) return NULL;
    lv_obj_add_event_cb(ui_component_get_container(menulist), on_menulist_delete, LV_EVENT_DELETE, menulist);
    /* 设置布局为纵向排列 */
    lv_obj_set_layout(ui_component_get_container(menulist), LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(ui_component_get_container(menulist), LV_FLEX_FLOW_COLUMN);
    
    /* 允许垂直滚动 */
    lv_obj_set_scroll_dir(ui_component_get_container(menulist), LV_DIR_VER);
    
    /* 样式调整：去除默认的内边距，紧凑显示 */
    lv_obj_set_style_pad_column(ui_component_get_container(menulist), 5, 0); /* 成员间距 */
    lv_obj_set_style_pad_all(ui_component_get_container(menulist), 10, 0);   /* 容器内边距 */
    
    return menulist;
}

int ui_menulist_init(ui_menulist_t *menulist, ui_menulist_data_t *data)
{
    if(!menulist)
        return UI_RET_ERR_INVALID_PARAM;

    if(data)
        menulist->data = *((ui_menulist_data_t*)data);
    else
        menulist->data = ui_menulist_get_default_data();

    ui_component_init(&menulist->component);

    // set style for container with menulist_data
    // bg color
    lv_obj_set_style_bg_color(ui_component_get_container(menulist), lv_color_hex(menulist->data.bg_color), 0);

    // enable scroll
    if(menulist->data.enable_scroll) {
        lv_obj_set_scrollbar_mode(ui_component_get_container(menulist), LV_SCROLLBAR_MODE_ON);
    }else{
        lv_obj_set_scrollbar_mode(ui_component_get_container(menulist), LV_SCROLLBAR_MODE_OFF);
    }
    
    return UI_RET_OK;
}



lv_obj_t *ui_menulist_add_item_text(ui_menulist_t *menulist, const char *text, lv_event_cb_t click_cb)
{
    if (!menulist) return NULL;

    /* 创建按钮，兼容 LVGL v8/v9 */
    /* 注意：LVGL v9 中 lv_btn_create 变为 lv_button_create，或者使用 lv_obj_create + styles */
    /* 如果编译报错，请将 lv_button_create 改为 lv_btn_create */
#if LVGL_VERSION_MAJOR >= 9
    lv_obj_t *btn = lv_button_create(ui_component_get_container(menulist));
#else
    lv_obj_t *btn = lv_btn_create(ui_component_get_container(menulist));
#endif

    /* 设置按钮宽度占满列表 */
    lv_obj_set_width(btn, lv_pct(100));
    lv_obj_set_height(btn, LV_SIZE_CONTENT); /* 高度自适应内容 */
    
    /* 设置最小高度，方便点击 */
    lv_obj_set_style_min_height(btn, 40, 0);

    /* 添加 Label */
    lv_obj_t *label = lv_label_create(btn);
    lv_label_set_text(label, text ? text : "");
    lv_obj_align(label, LV_ALIGN_LEFT_MID, 10, 0);

    /* 添加点击事件 */
    if (click_cb) {
        lv_obj_add_event_cb(btn, click_cb, LV_EVENT_CLICKED, NULL);
    }
    
    /* 设置为可选中 (Checkable) 以支持选中状态 */
    lv_obj_add_flag(btn, LV_OBJ_FLAG_CHECKABLE);

    return btn;
}

void ui_menulist_set_selected(ui_menulist_t *menulist, int index)
{
    if (!menulist) return;

    uint32_t count = lv_obj_get_child_cnt(ui_component_get_container(menulist));
    for (uint32_t i = 0; i < count; i++) {
        lv_obj_t *child = lv_obj_get_child(ui_component_get_container(menulist), i);
        
        /* 清除所有项的选中状态 */
        lv_obj_remove_state(child, LV_STATE_CHECKED);
        
        /* 设置目标项为选中 */
        if (i == (uint32_t)index) {
            lv_obj_add_state(child, LV_STATE_CHECKED);
            /* 自动滚动到选中项 */
            lv_obj_scroll_to_view(child, LV_ANIM_ON);
        }
    }
}

int ui_menulist_get_selected(ui_menulist_t *menulist)
{
    if (!menulist) return -1;
    
    uint32_t count = lv_obj_get_child_cnt(ui_component_get_container(menulist));
    for (uint32_t i = 0; i < count; i++) {
        lv_obj_t *child = lv_obj_get_child(ui_component_get_container(menulist), i);
        if (lv_obj_has_state(child, LV_STATE_CHECKED)) {
            return (int)i;
        }
    }
    return -1;
}

#include "menulist.h"
#include "comps.h"
#include <stdio.h>
#include <stdlib.h>
#include "input_box/input_box.h"
#include "ui_cfg.h"

#define UI_PRESET_MENULIST_ITEM_WIDTH_PCT 87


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
    lv_obj_set_width(btn, lv_pct(UI_PRESET_MENULIST_ITEM_WIDTH_PCT));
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

    /* 默认无边框，选中时显示边框：颜色 0x005FDB，OPA 255，宽度 1 */
    lv_obj_set_style_border_width(btn, 0, 0);
    lv_obj_set_style_border_width(btn, 1, LV_STATE_CHECKED);
    lv_obj_set_style_border_color(btn, lv_color_hex(0x005FDB), LV_STATE_CHECKED);
    lv_obj_set_style_border_opa(btn, 255, LV_STATE_CHECKED);

    return btn;
}




lv_obj_t *ui_menulist_add_item_input_item(ui_menulist_t *menulist, const char *text, const ui_input_box_data_t *input_box_data, lv_event_cb_t click_cb)
{
    if (!menulist) return NULL;

    lv_obj_t *cont = lv_obj_create(ui_component_get_container(menulist));
    lv_obj_set_width(cont, lv_pct(UI_PRESET_MENULIST_ITEM_WIDTH_PCT));
    lv_obj_set_height(cont, LV_SIZE_CONTENT);
    // 设置布局为水平布局
    lv_obj_set_layout(cont, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(cont, 5, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_set_style_radius(cont, 0, 0);
    lv_obj_set_style_bg_color(cont, lv_color_hex(UI_PRESET_MENULIST_ITEM_BG_COLOR), 0);

    // create label 居左
    lv_obj_t *label = lv_label_create(cont);
    lv_label_set_text(label, text ? text : "");
    lv_obj_align(label, LV_ALIGN_LEFT_MID, 0, 0);


    // create input box 居右
    ui_input_box_t *input_box = ui_input_box_create(cont);
    ui_input_box_init(input_box, input_box_data);
    lv_obj_align(input_box->textarea, LV_ALIGN_RIGHT_MID, 0, 0);

    /* 存储 input_box 引用，供按键转发时使用 */
    lv_obj_set_user_data(cont, input_box);

    /* 支持选中状态显示 */
    lv_obj_add_flag(cont, LV_OBJ_FLAG_CHECKABLE);

    /* 选中时显示边框：颜色 0x005FDB，OPA 255，宽度 1 */
    lv_obj_set_style_border_width(cont, 1, LV_STATE_CHECKED);
    lv_obj_set_style_border_color(cont, lv_color_hex(0x005FDB), LV_STATE_CHECKED);
    lv_obj_set_style_border_opa(cont, 255, LV_STATE_CHECKED);

    // add click event
    if (click_cb) {
        lv_obj_add_event_cb(cont, click_cb, LV_EVENT_CLICKED, NULL);
    }

    return cont;
}

/**
 * 获取指定索引处的 input_box（仅 input_item 有，text_item 返回 NULL）
 */
ui_input_box_t *ui_menulist_get_input_box_at_index(ui_menulist_t *menulist, int index)
{
    if (!menulist || index < 0) return NULL;
    lv_obj_t *cont = ui_component_get_container(menulist);
    uint32_t count = lv_obj_get_child_cnt(cont);
    if ((uint32_t)index >= count) return NULL;
    lv_obj_t *child = lv_obj_get_child(cont, index);
    return (ui_input_box_t *)lv_obj_get_user_data(child);
}

/**
 * 处理按键事件：选中项为 input_item 时转发给 input_box，否则处理上下键导航
 * 由包含 menulist 的页面在 LV_EVENT_KEY 回调中调用
 */
void ui_menulist_handle_key(ui_menulist_t *menulist, lv_event_t *e)
{
    if (!menulist || !e) return;
    uint32_t key = lv_event_get_key(e);
    void *param = lv_event_get_param(e);

    int sel = ui_menulist_get_selected(menulist);
    if (sel < 0) return;

    ui_input_box_t *input_box = ui_menulist_get_input_box_at_index(menulist, sel);
    uint32_t count = (uint32_t)lv_obj_get_child_cnt(ui_component_get_container(menulist));

    /* 上下键用于列表导航，不转发给 input_box */
    if (key == LV_KEY_UP || key == LV_KEY_DOWN) {
        int next = (key == LV_KEY_UP) ? sel - 1 : sel + 1;
        if (next >= 0 && (uint32_t)next < count) {
            ui_menulist_set_selected(menulist, next);
        }
        return;
    }

    /* 选中项为 input_item 时，转发按键给 input_box */
    if (input_box != NULL) {
        lv_obj_send_event(ui_component_get_container((ui_component_t *)input_box), LV_EVENT_KEY, param);
    }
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

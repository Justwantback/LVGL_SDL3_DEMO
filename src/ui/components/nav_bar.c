#include "nav_bar.h"
#include "comps.h"
#include <stdio.h>
#include <stdlib.h>
#include "ui_cfg.h"


static void on_nav_bar_delete(lv_event_t *e)
{
    void *user_data = lv_event_get_user_data(e);
    if (user_data) {
        free(user_data);
    }
}


ui_nav_bar_data_t ui_nav_bar_get_default_data()
{
    ui_nav_bar_data_t data;
    data.height      = UI_PRESET_NAV_BAR_HEIGHT;
    data.bg_color    = UI_PRESET_NAV_BAR_BG_COLOR;
    data.bg_opa      = UI_PRESET_NAV_BAR_BG_OPA;
    data.text_color  = UI_PRESET_NAV_BAR_TEXT_COLOR;
    data.text_size   = UI_PRESET_NAV_BAR_TEXT_SIZE;
    data.left_space  = UI_PRESET_NAV_BAR_LEFT_SPACE;
    data.right_space = UI_PRESET_NAV_BAR_RIGHT_SPACE;
    return data;
}

ui_nav_bar_t *ui_create_nav_bar(lv_obj_t *parent)
{
    ui_nav_bar_t *nav_bar = ui_component_create(parent, sizeof(ui_nav_bar_t));
    if (!nav_bar) return NULL;
    lv_obj_add_event_cb(ui_component_get_container(nav_bar), on_nav_bar_delete, LV_EVENT_DELETE, nav_bar);
    return nav_bar;
}

int ui_nav_bar_init(ui_nav_bar_t *nav_bar, ui_nav_bar_data_t *data)
{
    if(!nav_bar)
        return UI_RET_ERR_INVALID_PARAM;
    
    if(data)
        nav_bar->data = *((ui_nav_bar_data_t*)data);
    else
        nav_bar->data = ui_nav_bar_get_default_data();

    ui_component_init(&nav_bar->component);

    // set flex layout (horizontal)
    lv_obj_set_layout(ui_component_get_container(nav_bar), LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(ui_component_get_container(nav_bar), LV_FLEX_FLOW_ROW);

    // make all items align space evenly
    lv_obj_set_flex_align(ui_component_get_container(nav_bar), LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    // clean all padding
    lv_obj_set_style_pad_all(ui_component_get_container(nav_bar), 0, 0);
    lv_obj_set_style_pad_left(ui_component_get_container(nav_bar), nav_bar->data.left_space, 0);
    lv_obj_set_style_pad_right(ui_component_get_container(nav_bar), nav_bar->data.right_space, 0);

    // use nav_bar_data for container

    // use height variable
    lv_obj_set_height(ui_component_get_container(nav_bar), nav_bar->data.height);

    // use bg color variable
    lv_obj_set_style_bg_color(ui_component_get_container(nav_bar), lv_color_hex(nav_bar->data.bg_color), 0);

    // use text color variable
    lv_obj_set_style_text_color(ui_component_get_container(nav_bar), lv_color_hex(nav_bar->data.text_color), 0);

    // use text size variable
    //lv_obj_set_style_text_font(ui_component_get_container(nav_bar), lv_font_get_name(nav_bar->data.text_size), 0);

    return UI_RET_OK;
}

int ui_nav_bar_add_item_text(ui_nav_bar_t *nav_bar, const char *text)
{
    if(!nav_bar)
        return UI_RET_ERR_INVALID_PARAM;
    
    lv_obj_t *item = lv_label_create(ui_component_get_container(nav_bar));
    lv_obj_set_size(item, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_label_set_text(item, text);
    lv_obj_set_style_text_color(item, lv_color_hex(nav_bar->data.text_color), 0);
    //lv_label_set_style_text_font(item, lv_font_get_name(nav_bar->data.text_size), 0);
    return UI_RET_OK;
}

int ui_nav_bar_add_item_icon(ui_nav_bar_t *nav_bar, const char *icon)
{
    if(!nav_bar)
        return UI_RET_ERR_INVALID_PARAM;
    
    lv_obj_t *item = lv_image_create(ui_component_get_container(nav_bar));
    lv_image_set_src(item, icon);
    return UI_RET_OK;
}

int ui_nav_bar_add_item_button_guide(ui_nav_bar_t *nav_bar, char *text1, char *img_src, char *text2)
{
    if(!nav_bar)
        return UI_RET_ERR_INVALID_PARAM;
    
    //lv_obj_add_child(ui_component_get_container(nav_bar), object);
    return UI_RET_OK;
}




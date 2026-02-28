#include "desktop.h"
#include "../comps.h"
#include "../ui_cfg.h"
#include "ui_util.h"
#include "ui_events.h"
#include "page.h"
#include "statusbar.h"
#include <time.h>

typedef struct ui_desktop_page_param{
    struct tm *time;
}ui_desktop_page_param_t;

typedef struct ui_desktop_page_data{
    int bg_color;
    int bg_opa;
    int time_text_color;
    int time_text_size;
    int date_text_color;
    int date_text_size;
    unsigned char bg_img_path[128];
}ui_desktop_page_data_t;

typedef struct ui_desktop_page{
    ui_page_t page;
    ui_component_t *status_bar;
    lv_obj_t *bg_img;
    lv_obj_t *time_label;
    lv_obj_t *date_label;
}ui_desktop_page_t;

ui_desktop_page_t * ui_desktop_page_create(lv_obj_t *parent)
{
    ui_desktop_page_t *page = ui_page_create(parent);
    if(!page)
        return NULL;
    page->status_bar = ui_statusbar_create(ui_page_get_container(page));
    page->bg_img = lv_image_create(ui_page_get_container(page));
    page->time_label = lv_label_create(ui_page_get_container(page));
    page->date_label = lv_label_create(ui_page_get_container(page));

    return page;
}

int ui_desktop_page_init(ui_desktop_page_t *desktop_page, ui_desktop_page_data_t *data)
{
    ui_statusbar_data_t statusbar_data = {
        .height = UI_PRESET_STATUSBAR_HEIGHT,
        .bg_color = UI_PRESET_STATUSBAR_BG_COLOR,
        .bg_opa = UI_PRESET_STATUSBAR_BG_OPA,
        .left_space = UI_PRESET_STATUSBAR_PADDING_X,
        .right_space = UI_PRESET_STATUSBAR_PADDING_X,
    };
    ui_statusbar_icon_state_t statusbar_states = {
        .wifi_level = 0,
        .lte_level = 0,
        .battery_level = 0,
        .battery_charging = false,
    };
    ui_statusbar_init(desktop_page->status_bar, &statusbar_data, &statusbar_states);

    // Draw other widgets




    return UI_RET_OK;
}




int ui_desktop_page_destroy(ui_desktop_page_t *desktop_page)
{
    if(!desktop_page)
        return UI_RET_ERR_INVALID_PARAM;
 
    ui_page_destroy(desktop_page);
    return UI_RET_OK;
}




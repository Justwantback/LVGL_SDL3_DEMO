#include "desktop.h"
#include "../comps.h"
#include "../ui_cfg.h"
#include "ui_util.h"
#include "ui_events.h"
#include "page.h"
#include "statusbar.h"


typedef struct ui_desktop_page{
    ui_page_t page;
    ui_component_t *status_bar;
}ui_desktop_page_t;


ui_desktop_page_t * ui_desktop_page_create(lv_obj_t *parent)
{
    ui_desktop_page_t *page = ui_page_create();
    if(!page)
        return NULL;
    page->status_bar = ui_statusbar_create(ui_page_get_container(page));

    return page;
}

int ui_desktop_page_init(ui_desktop_page_t *desktop_page)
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
    return UI_RET_OK;
}

int ui_desktop_page_destroy(ui_desktop_page_t *desktop_page)
{
    if(!desktop_page)
        return UI_RET_ERR_INVALID_PARAM;
 
    ui_page_destroy(desktop_page);
    return UI_RET_OK;
}




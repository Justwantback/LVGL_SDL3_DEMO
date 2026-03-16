#include "desktop.h"
#include "../ui_cfg.h"
#include "statusbar.h"
#include <stdlib.h>
#include <string.h>
#include "page.h"
#include "lvgl.h"
#include "ui_events.h"

struct ui_desktop_page {
    ui_page_t      page;
    ui_statusbar_t *status_bar;
    lv_obj_t      *label_time;
    lv_obj_t      *label_count;
    lv_obj_t      *label_logic_tick;
    lv_obj_t      *btn_add;
    char          bg_img_path[128];  /* 持久化路径，供 LVGL 样式使用（样式只存指针不拷贝） */
};

static int ui_desktop_page_init_impl(ui_page_t *base, const void *data);
static int ui_desktop_page_update_impl(ui_page_t *base, const void *update_data);
static int ui_desktop_page_on_disp_event_impl(ui_page_t *base, const ui_desktop_page_param_t *param);
static int ui_desktop_page_deinit_impl(ui_page_t *base);
static int ui_desktop_page_destroy_impl(ui_page_t *base);
static void desktop_page_event_cb(lv_event_t *e);

static const ui_page_ops_t s_desktop_page_ops = {
    .init = ui_desktop_page_init_impl,
    .update = ui_desktop_page_update_impl,
    .on_disp_event = ui_desktop_page_on_disp_event_impl,
    .deinit = ui_desktop_page_deinit_impl,
    .destroy = ui_desktop_page_destroy_impl,
};

ui_desktop_page_data_t ui_desktop_page_get_default_data(void)
{
    ui_desktop_page_data_t data = {0};
    data.bg_color = 0xFFFFFF;
    data.bg_opa = LV_OPA_TRANSP;
    data.time_text_color = 0x000000;
    data.time_text_size = 24;
    data.date_text_color = 0x000000;
    data.date_text_size = 24;
    strncpy((char *)data.bg_img_path, UI_RES_IMG_DESKTOP_BG_PATH, sizeof(data.bg_img_path) - 1);
    data.bg_img_path[sizeof(data.bg_img_path) - 1] = '\0';
    return data;
}

ui_desktop_page_t *ui_desktop_page_create(lv_obj_t *parent)
{
    if (parent == NULL) return NULL;

    ui_desktop_page_t *page = (ui_desktop_page_t *)ui_page_create(parent, sizeof(ui_desktop_page_t));
    if (page == NULL) return NULL;

    (void)ui_page_bind_ops(&page->page, UI_PAGE_ID_DESKTOP, &s_desktop_page_ops);
    return page;
}

static int ui_desktop_page_init_impl(ui_page_t *base, const void *data)
{
    ui_desktop_page_t *desktop_page = (ui_desktop_page_t *)base;
    const ui_desktop_page_data_t *desktop_data = (const ui_desktop_page_data_t *)data;

    if (desktop_page == NULL || ui_page_get_container(&desktop_page->page) == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    lv_obj_t *cont = ui_page_get_container(&desktop_page->page);
    lv_obj_set_size(cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(cont, lv_color_hex(desktop_data->bg_color), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)desktop_data->bg_opa, 0);

    strncpy(desktop_page->bg_img_path, (const char *)desktop_data->bg_img_path, sizeof(desktop_page->bg_img_path) - 1);
    desktop_page->bg_img_path[sizeof(desktop_page->bg_img_path) - 1] = '\0';
    lv_obj_set_style_bg_image_src(cont, desktop_page->bg_img_path, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    ui_statusbar_data_t statusbar_data = {
        .height = UI_PRESET_STATUSBAR_HEIGHT,
        .bg_color = 0xFFFFFF,
        .bg_opa = 255,
        .text_color = 0xFFFFFF,
        .left_space = UI_PRESET_STATUSBAR_PADDING_X,
        .right_space = UI_PRESET_STATUSBAR_PADDING_X,
    };
    ui_statusbar_icon_state_t statusbar_states = {
        .wifi_level = 0,
        .lte_level = 0,
        .battery_level = 0,
        .battery_charging = false,
    };
    desktop_page->status_bar = ui_statusbar_create(cont);
    if (desktop_page->status_bar != NULL) {
        (void)ui_statusbar_init(desktop_page->status_bar, &statusbar_data, &statusbar_states);
    }

    desktop_page->label_time = lv_label_create(cont);
    lv_label_set_text_fmt(desktop_page->label_time, "%s", "--:--:--");
    lv_obj_align(desktop_page->label_time, LV_ALIGN_TOP_LEFT, 10, 30);

    desktop_page->label_logic_tick = lv_label_create(cont);
    lv_label_set_text_fmt(desktop_page->label_logic_tick, "Tick: %d", 0);
    lv_obj_align(desktop_page->label_logic_tick, LV_ALIGN_TOP_RIGHT, -10, 30);

    lv_obj_add_event_cb(cont, desktop_page_event_cb, UI_EVENT_BATTERY_LEVEL_UPDATE, NULL);
    lv_obj_add_event_cb(cont, desktop_page_event_cb, UI_EVENT_LTE_LEVEL_UPDATE, NULL);
    lv_obj_add_event_cb(cont, desktop_page_event_cb, UI_EVENT_WIFI_LEVEL_UPDATE, NULL);
    lv_obj_add_event_cb(cont, desktop_page_event_cb, UI_EVENT_BATTERY_CHARGING_UPDATE, NULL);

    return UI_RET_OK;
}

static int ui_desktop_page_on_disp_event_impl(ui_page_t *base, const ui_desktop_page_param_t *param)
{
    return ui_desktop_page_update_impl(base, param);
}

static int ui_desktop_page_update_impl(ui_page_t *base, const void *update_data)
{
    ui_desktop_page_t *desktop_page = (ui_desktop_page_t *)base;
    const ui_desktop_page_param_t *param = (const ui_desktop_page_param_t *)update_data;

    if (desktop_page == NULL || param == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    if (desktop_page->label_time != NULL) {
        lv_label_set_text_fmt(desktop_page->label_time, "%s", param->time_text);
    }
    if (desktop_page->label_logic_tick != NULL) {
        lv_label_set_text_fmt(desktop_page->label_logic_tick, "Tick: %d", param->logic_tick);
    }
    return UI_RET_OK;
}

static void desktop_page_event_cb(lv_event_t *e) {
    lv_obj_t *parent = lv_event_get_target(e);
    uint32_t cnt = lv_obj_get_child_count(parent);
    for (uint32_t i = 0; i < cnt; i++) {
        lv_obj_t *child = lv_obj_get_child(parent, i);
        lv_obj_send_event(child, lv_event_get_code(e), lv_event_get_param(e));
    }
}

// Clear all sub-components
static int ui_desktop_page_deinit_impl(ui_page_t *base)
{
    ui_desktop_page_t *desktop_page = (ui_desktop_page_t *)base;
    if (desktop_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    lv_obj_clean(ui_page_get_container(&desktop_page->page));
    return UI_RET_OK;
}

static int ui_desktop_page_destroy_impl(ui_page_t *base)
{
    ui_desktop_page_t *desktop_page = (ui_desktop_page_t *)base;
    if (desktop_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return UI_RET_OK;
}

int ui_desktop_page_init(ui_desktop_page_t *desktop_page, const ui_desktop_page_data_t *data)
{
    if (desktop_page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return ui_page_init(&desktop_page->page, data);
}

int ui_desktop_page_update(ui_desktop_page_t *desktop_page, const ui_desktop_page_param_t *param)
{
    if (desktop_page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return ui_page_update(&desktop_page->page, param);
}

int ui_desktop_page_destroy(ui_desktop_page_t *desktop_page)
{
    if (desktop_page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return ui_page_destroy(&desktop_page->page);
}

int ui_desktop_page_deinit(ui_desktop_page_t *desktop_page)
{
    if (desktop_page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return ui_page_deinit(&desktop_page->page);
}




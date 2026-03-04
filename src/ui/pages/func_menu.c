#include "func_menu.h"
#include "../ui_cfg.h"
#include "page.h"
#include <stdlib.h>
#include <string.h>
#include "lvgl.h"

struct ui_func_menu_page {
    ui_page_t page;
    /* 预留：子组件等 */
    ui_menulist_t *menulist;
};

static int ui_func_menu_page_init_impl(ui_page_t *base, const void *data);
static int ui_func_menu_page_update_impl(ui_page_t *base, const void *update_data);
static int ui_func_menu_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param);
static int ui_func_menu_page_deinit_impl(ui_page_t *base);
static int ui_func_menu_page_destroy_impl(ui_page_t *base);

static const ui_page_ops_t s_func_menu_page_ops = {
    .init = ui_func_menu_page_init_impl,
    .update = ui_func_menu_page_update_impl,
    .on_disp_event = ui_func_menu_page_on_disp_event_impl,
    .deinit = ui_func_menu_page_deinit_impl,
    .destroy = ui_func_menu_page_destroy_impl,
};

ui_func_menu_page_data_t ui_func_menu_page_get_default_data(void)
{
    ui_func_menu_page_data_t data = {0};
    data.bg_color = 0xFFFFFF;
    data.bg_opa = (int)LV_OPA_COVER;
    return data;
}

ui_func_menu_page_t *ui_func_menu_page_create(lv_obj_t *parent)
{
    if (parent == NULL) return NULL;

    ui_func_menu_page_t *page = (ui_func_menu_page_t *)ui_page_create(parent, sizeof(ui_func_menu_page_t));
    if (page == NULL) return NULL;

    (void)ui_page_bind_ops(&page->page, UI_PAGE_ID_FUNC_MENU, &s_func_menu_page_ops);
    return page;
}

static int ui_func_menu_page_init_impl(ui_page_t *base, const void *data)
{
    ui_func_menu_page_t *func_menu_page = (ui_func_menu_page_t *)base;
    const ui_func_menu_page_data_t *func_menu_data = (const ui_func_menu_page_data_t *)data;

    if (func_menu_page == NULL || ui_page_get_container(&func_menu_page->page) == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    (void)func_menu_data;
    lv_obj_t *cont = ui_page_get_container(&func_menu_page->page);
    lv_obj_set_size(cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(cont, lv_color_hex(GLOBAL_BG_COLOR), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)GLOBAL_BG_OPA, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    /* 预留：创建子组件 */

    return UI_RET_OK;
}

static int ui_func_menu_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param)
{
    return ui_func_menu_page_update_impl(base, (const void *)param);
}

static int ui_func_menu_page_update_impl(ui_page_t *base, const void *update_data)
{
    ui_func_menu_page_t *func_menu_page = (ui_func_menu_page_t *)base;
    const ui_func_menu_page_param_t *param = (const ui_func_menu_page_param_t *)update_data;

    if (func_menu_page == NULL || param == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    (void)param;
    /* 预留：更新逻辑 */
    return UI_RET_OK;
}

static int ui_func_menu_page_deinit_impl(ui_page_t *base)
{
    ui_func_menu_page_t *func_menu_page = (ui_func_menu_page_t *)base;
    if (func_menu_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    lv_obj_clean(ui_page_get_container(&func_menu_page->page));
    return UI_RET_OK;
}

static int ui_func_menu_page_destroy_impl(ui_page_t *base)
{
    ui_func_menu_page_t *func_menu_page = (ui_func_menu_page_t *)base;
    if (func_menu_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return UI_RET_OK;
}

int ui_func_menu_page_init(ui_func_menu_page_t *page, const ui_func_menu_page_data_t *data)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_init(&page->page, data);
}

int ui_func_menu_page_update(ui_func_menu_page_t *page, const ui_func_menu_page_param_t *param)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_update(&page->page, param);
}

int ui_func_menu_page_destroy(ui_func_menu_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_destroy(&page->page);
}

int ui_func_menu_page_deinit(ui_func_menu_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_deinit(&page->page);
}

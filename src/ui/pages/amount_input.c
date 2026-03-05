#include "amount_input.h"
#include "../components/input_box/input_box.h"
#include "../ui_cfg.h"
#include "page.h"
#include "lvgl.h"
#include <stdlib.h>
#include <string.h>

struct ui_amount_input_page {
    ui_page_t page;
    /* 预留：子组件等 */
    ui_input_box_t *input_box;
    lv_obj_t *img_below_bg;
};

static int ui_amount_input_page_init_impl(ui_page_t *base, const void *data);
static int ui_amount_input_page_update_impl(ui_page_t *base, const void *update_data);
static int ui_amount_input_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param);
static int ui_amount_input_page_deinit_impl(ui_page_t *base);
static int ui_amount_input_page_destroy_impl(ui_page_t *base);
void on_amount_input_page_key_event(lv_event_t *e);

static const ui_page_ops_t s_amount_input_page_ops = {
    .init = ui_amount_input_page_init_impl,
    .update = ui_amount_input_page_update_impl,
    .on_disp_event = ui_amount_input_page_on_disp_event_impl,
    .deinit = ui_amount_input_page_deinit_impl,
    .destroy = ui_amount_input_page_destroy_impl,
};

ui_amount_input_page_data_t ui_amount_input_page_get_default_data(void)
{
    ui_amount_input_page_data_t data = {0};
    data.bg_color = GLOBAL_BG_COLOR;
    data.bg_opa = GLOBAL_BG_OPA;
    data.input_box_text_size = UI_AMOUNT_INPUT_PAGE_INPUT_BOX_TEXT_SIZE;
    strcpy(data.bg_img_path, UI_RES_IMG_BELOW_BG_PATH);
    strcpy(data.init_amount, "0.00");
    return data;
}

ui_amount_input_page_t *ui_amount_input_page_create(lv_obj_t *parent)
{
    if (parent == NULL) return NULL;

    ui_amount_input_page_t *page = (ui_amount_input_page_t *)ui_page_create(parent, sizeof(ui_amount_input_page_t));
    if (page == NULL) return NULL;

    (void)ui_page_bind_ops(&page->page, UI_PAGE_ID_AMOUNT_INPUT, &s_amount_input_page_ops);
    return page;
}

static int ui_amount_input_page_init_impl(ui_page_t *base, const void *data)
{
    ui_amount_input_page_t *amount_input_page = (ui_amount_input_page_t *)base;
    const ui_amount_input_page_data_t *amount_input_data = (const ui_amount_input_page_data_t *)data;

    if (amount_input_page == NULL || ui_page_get_container(&amount_input_page->page) == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    (void)amount_input_data;
    lv_obj_t *cont = ui_page_get_container(&amount_input_page->page);
    lv_obj_set_size(cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(cont, lv_color_hex(GLOBAL_BG_COLOR), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)GLOBAL_BG_OPA, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    // Draw below bg
    amount_input_page->img_below_bg = lv_img_create(cont);
    if (amount_input_page->img_below_bg != NULL) {
        lv_img_set_src(amount_input_page->img_below_bg, amount_input_data->bg_img_path);
        lv_obj_align(amount_input_page->img_below_bg, LV_ALIGN_BOTTOM_MID, 0, 0);
    }
    
    /* 预留：创建子组件 */
    ui_input_box_data_t input_box_data = {
        .height = UI_PRESET_INPUT_BOX_HEIGHT,
        .width = 0,
        .bg_color = 0xFFFFFF,
        .bg_opa = (int)LV_OPA_TRANSP,
        .text_color = 0x000000,
        .text_size = UI_AMOUNT_INPUT_PAGE_INPUT_BOX_TEXT_SIZE,
        .input_type = INPUT_TYPE_NUM,
        .width_content = 1,
        .max_len = 10,
        .min_len = 0,
    };
    amount_input_page->input_box = ui_input_box_create(cont);
    if (amount_input_page->input_box != NULL) {
        (void)ui_input_box_init(amount_input_page->input_box, &input_box_data);
    }
    lv_obj_set_style_align(amount_input_page->img_below_bg, LV_ALIGN_TOP_MID, 0);
    lv_obj_add_event_cb(cont, on_amount_input_page_key_event, LV_EVENT_KEY, NULL);
    return UI_RET_OK;
}

static int ui_amount_input_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param)
{
    return ui_amount_input_page_update_impl(base, (const void *)param);
}

static int ui_amount_input_page_update_impl(ui_page_t *base, const void *update_data)
{
    ui_amount_input_page_t *amount_input_page = (ui_amount_input_page_t *)base;
    const ui_amount_input_page_param_t *param = (const ui_amount_input_page_param_t *)update_data;

    if (amount_input_page == NULL || param == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    (void)param;
    /* 预留：更新逻辑 */
    return UI_RET_OK;
}

static int ui_amount_input_page_deinit_impl(ui_page_t *base)
{
    ui_amount_input_page_t *amount_input_page = (ui_amount_input_page_t *)base;
    if (amount_input_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    lv_obj_clean(ui_page_get_container(&amount_input_page->page));
    return UI_RET_OK;
}

static int ui_amount_input_page_destroy_impl(ui_page_t *base)
{
    ui_amount_input_page_t *amount_input_page = (ui_amount_input_page_t *)base;
    if (amount_input_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return UI_RET_OK;
}

int ui_amount_input_page_init(ui_amount_input_page_t *page, const ui_amount_input_page_data_t *data)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_init(&page->page, data);
}

int ui_amount_input_page_update(ui_amount_input_page_t *page, const ui_amount_input_page_param_t *param)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_update(&page->page, param);
}

int ui_amount_input_page_destroy(ui_amount_input_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_destroy(&page->page);
}

int ui_amount_input_page_deinit(ui_amount_input_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_deinit(&page->page);
}


void on_amount_input_page_key_event(lv_event_t *e)
{
    ui_amount_input_page_t *amount_input_page = (ui_amount_input_page_t *)lv_event_get_user_data(e);
    if (amount_input_page == NULL) return;
    uint32_t code = lv_event_get_code(e);
    void *param = lv_event_get_param(e);
    // 转发按键事件给input_box组件
    if (amount_input_page->input_box != NULL) {
        lv_obj_send_event(ui_component_get_container((ui_component_t *)amount_input_page->input_box), code, param);
    }
}

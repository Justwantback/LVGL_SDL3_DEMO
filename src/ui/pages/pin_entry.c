/**
 * pin_entry - PIN 码输入页
 * 蓝湖设计: PIN1 (image_id=1a20c6a3), 320x240
 * 链接: https://lanhuapp.com/web/#/item/project/detailDetach?tid=2ce55f5e-efe6-4e84-a02f-6c00c29d2c99&pid=83714801-94d6-4b65-ab58-af0db826ddb1&image_id=1a20c6a3-5462-410a-940b-acd3ae364820
 */
#include "pin_entry.h"
#include "../components/input_box/input_box.h"
#include "../ui_cfg.h"
#include "page.h"
#include "ui_launcher.h"
#include <stdlib.h>
#include <string.h>
#include "lvgl.h"

/* 蓝湖设计稿颜色 (PIN1, 320x240) */
#define PIN_AMOUNT_COLOR      0x000000   /* text_1 rgba(0,0,0,1) */
#define PIN_PROMPT_COLOR      0x000000   /* text_2 rgba(0,0,0,1) */
#define PIN_INPUT_BG          0xFFFFFF   /* 输入框白底 */
#define PIN_CURSOR_COLOR      0x2A7DE1   /* box_1 光标 rgba(42,125,225,1) */

/* 蓝湖设计稿坐标 (page 320x240) */
#define LANHU_AMOUNT_X        100   /* text_1 margin 36 0 0 100 */
#define LANHU_AMOUNT_Y        36
#define LANHU_PROMPT_X        93    /* text_2 margin 22 0 49 93 */
#define LANHU_PROMPT_Y        93    /* 36+35+22 */
#define LANHU_INPUT_X         60    /* group_1 left 60 */
#define LANHU_INPUT_Y         130   /* group_1 top 130 */
#define LANHU_INPUT_W         200
#define LANHU_INPUT_H         40

struct ui_pin_entry_page {
    ui_page_t page;
    lv_obj_t *img_below_bg;
    lv_obj_t *label_amount;
    lv_obj_t *label_prompt;
    ui_input_box_t *input_box;
};

static int ui_pin_entry_page_init_impl(ui_page_t *base, const void *data);
static int ui_pin_entry_page_update_impl(ui_page_t *base, const void *update_data);
static int ui_pin_entry_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param);
static int ui_pin_entry_page_deinit_impl(ui_page_t *base);
static int ui_pin_entry_page_destroy_impl(ui_page_t *base);

static const ui_page_ops_t s_pin_entry_page_ops = {
    .init = ui_pin_entry_page_init_impl,
    .update = ui_pin_entry_page_update_impl,
    .on_disp_event = ui_pin_entry_page_on_disp_event_impl,
    .deinit = ui_pin_entry_page_deinit_impl,
    .destroy = ui_pin_entry_page_destroy_impl,
};

ui_pin_entry_page_data_t ui_pin_entry_page_get_default_data(void)
{
    ui_pin_entry_page_data_t data = {0};
    data.bg_color = GLOBAL_BG_COLOR;
    data.bg_opa = (int)GLOBAL_BG_OPA;
    strncpy(data.amount, "$ 600.00", sizeof(data.amount) - 1);
    strncpy(data.bg_img_path, UI_RES_IMG_BELOW_BG_PATH, sizeof(data.bg_img_path) - 1);
    return data;
}

ui_pin_entry_page_t *ui_pin_entry_page_create(lv_obj_t *parent)
{
    if (parent == NULL) return NULL;

    ui_pin_entry_page_t *page = (ui_pin_entry_page_t *)ui_page_create(parent, sizeof(ui_pin_entry_page_t));
    if (page == NULL) return NULL;

    (void)ui_page_bind_ops(&page->page, UI_PAGE_ID_PIN_ENTRY, &s_pin_entry_page_ops);
    return page;
}

static void on_pin_entry_page_key_event(lv_event_t *e);

static int ui_pin_entry_page_init_impl(ui_page_t *base, const void *data)
{
    ui_pin_entry_page_t *pin_entry_page = (ui_pin_entry_page_t *)base;
    const ui_pin_entry_page_data_t *pin_entry_data = (const ui_pin_entry_page_data_t *)data;

    if (pin_entry_page == NULL || ui_page_get_container(&pin_entry_page->page) == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    lv_obj_t *cont = ui_page_get_container(&pin_entry_page->page);
    lv_obj_set_size(cont, UI_SCREEN_MAIN_WIDTH, UI_SCREEN_MAIN_HEIGHT);
    lv_obj_set_style_bg_color(cont, lv_color_hex(pin_entry_data->bg_color), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)pin_entry_data->bg_opa, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    /* 背景图 (res/background/bg_below.bmp) */
    pin_entry_page->img_below_bg = lv_img_create(cont);
    if (pin_entry_page->img_below_bg != NULL) {
        lv_img_set_src(pin_entry_page->img_below_bg, pin_entry_data->bg_img_path);
        lv_obj_align(pin_entry_page->img_below_bg, LV_ALIGN_BOTTOM_MID, 0, 0);
    }

    /* text_1: $ 600.00 - margin 36 0 0 100, fontSize 30 */
    pin_entry_page->label_amount = lv_label_create(cont);
    lv_obj_set_pos(pin_entry_page->label_amount, LANHU_AMOUNT_X, LANHU_AMOUNT_Y);
    lv_label_set_text(pin_entry_page->label_amount, pin_entry_data->amount[0] ? pin_entry_data->amount : "$ 600.00");
    lv_obj_set_style_text_color(pin_entry_page->label_amount, lv_color_hex(PIN_AMOUNT_COLOR), 0);
    lv_obj_set_style_text_font(pin_entry_page->label_amount, &lv_font_montserrat_22, 0);

    /* text_2: Please Enter PIN - 水平居中, fontSize 18 */
    pin_entry_page->label_prompt = lv_label_create(cont);
    lv_obj_align(pin_entry_page->label_prompt, LV_ALIGN_TOP_MID, 0, LANHU_PROMPT_Y);
    lv_label_set_text(pin_entry_page->label_prompt, "Please Enter PIN");
    lv_obj_set_style_text_color(pin_entry_page->label_prompt, lv_color_hex(PIN_PROMPT_COLOR), 0);
    lv_obj_set_style_text_font(pin_entry_page->label_prompt, &lv_font_montserrat_20, 0);

    /* group_1: PIN 输入框 - 200x40, left 60 top 130, 白底圆角 */
    ui_input_box_data_t input_box_data = {
        .height = LANHU_INPUT_H,
        .width = LANHU_INPUT_W,
        .bg_color = PIN_INPUT_BG,
        .bg_opa = (int)LV_OPA_COVER,
        .radius = 12,
        .text_color = PIN_AMOUNT_COLOR,
        .text_font = &lv_font_montserrat_22,
        .input_type = INPUT_TYPE_NUM,
        .width_content = 0,
        .max_len = 8,
        .min_len = 0,
    };
    input_box_data.placeholder[0] = '\0';

    pin_entry_page->input_box = ui_input_box_create(cont);
    if (pin_entry_page->input_box != NULL) {
        ui_input_box_init(pin_entry_page->input_box, &input_box_data);
        lv_obj_t *input_cont = ui_component_get_container((ui_component_t *)pin_entry_page->input_box);
        lv_obj_set_pos(input_cont, LANHU_INPUT_X, LANHU_INPUT_Y);
    }

    lv_obj_add_event_cb(cont, on_pin_entry_page_key_event, LV_EVENT_KEY, pin_entry_page);
    return UI_RET_OK;
}

static int ui_pin_entry_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param)
{
    return ui_pin_entry_page_update_impl(base, (const void *)param);
}

static int ui_pin_entry_page_update_impl(ui_page_t *base, const void *update_data)
{
    ui_pin_entry_page_t *pin_entry_page = (ui_pin_entry_page_t *)base;
    const ui_pin_entry_page_param_t *param = (const ui_pin_entry_page_param_t *)update_data;

    if (pin_entry_page == NULL || param == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    if (param->amount != NULL && param->amount[0] != '\0' && pin_entry_page->label_amount != NULL) {
        lv_label_set_text(pin_entry_page->label_amount, param->amount);
    }
    return UI_RET_OK;
}

static void on_pin_entry_page_key_event(lv_event_t *e)
{
    ui_pin_entry_page_t *pin_entry_page = (ui_pin_entry_page_t *)lv_event_get_user_data(e);
    if (pin_entry_page == NULL) return;
    uint32_t code = lv_event_get_code(e);
    void *param = lv_event_get_param(e);
    if (pin_entry_page->input_box != NULL) {
        lv_obj_send_event(ui_component_get_container((ui_component_t *)pin_entry_page->input_box), code, param);
    }
}

static int ui_pin_entry_page_deinit_impl(ui_page_t *base)
{
    ui_pin_entry_page_t *pin_entry_page = (ui_pin_entry_page_t *)base;
    if (pin_entry_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    lv_obj_clean(ui_page_get_container(&pin_entry_page->page));
    return UI_RET_OK;
}

static int ui_pin_entry_page_destroy_impl(ui_page_t *base)
{
    ui_pin_entry_page_t *pin_entry_page = (ui_pin_entry_page_t *)base;
    if (pin_entry_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return UI_RET_OK;
}

int ui_pin_entry_page_init(ui_pin_entry_page_t *page, const ui_pin_entry_page_data_t *data)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_init(&page->page, data);
}

int ui_pin_entry_page_update(ui_pin_entry_page_t *page, const ui_pin_entry_page_param_t *param)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_update(&page->page, param);
}

int ui_pin_entry_page_destroy(ui_pin_entry_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_destroy(&page->page);
}

int ui_pin_entry_page_deinit(ui_pin_entry_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_deinit(&page->page);
}

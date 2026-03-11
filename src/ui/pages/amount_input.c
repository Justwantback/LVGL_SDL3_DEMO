#include "amount_input.h"
#include "../components/input_box/input_box.h"
#include "../ui_cfg.h"
#include "page.h"
#include "lvgl.h"
#include <stdlib.h>
#include <string.h>

/* 设计稿颜色 (Input Amount 1) */
#define AMOUNT_TITLE_COLOR    0x8896A8   /* rgba(136,150,168) */
#define AMOUNT_TEXT_COLOR    0x000000
#define AMOUNT_BTN_TEXT_COLOR 0x444F60   /* rgba(68,79,96) */
#define AMOUNT_BTN_CANCEL_BG  0xFF3237   /* 红色 */
#define AMOUNT_BTN_DELETE_BG  0xF1D617   /* 黄色 */
#define AMOUNT_BTN_ENTER_BG   0x3BCF5B   /* 绿色 */

struct ui_amount_input_page {
    ui_page_t page;
    ui_input_box_t *input_box;
    lv_obj_t *img_below_bg;
    lv_obj_t *label_title;
    lv_obj_t *label_prefix;
    lv_obj_t *cont_bottom_bar;
    lv_obj_t *btn_cancel;
    lv_obj_t *btn_delete;
    lv_obj_t *btn_enter;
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
    data.input_box_text_font = UI_AMOUNT_INPUT_PAGE_INPUT_BOX_TEXT_FONT;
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

static lv_obj_t *create_action_button(lv_obj_t *parent, int bg_color, const char *icon_path,
                                      const char *symbol_fallback, const char *text, lv_coord_t icon_size)
{
    lv_obj_t *btn = lv_obj_create(parent);
    lv_obj_set_size(btn, LV_SIZE_CONTENT, 48);
    lv_obj_set_layout(btn, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(btn, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(btn, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(btn, 8, 0);
    lv_obj_set_style_pad_all(btn, 0, 0);
    lv_obj_set_style_bg_opa(btn, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(btn, 0, 0);

    /* 图标容器：圆角彩色背景 */
    lv_obj_t *icon_cont = lv_obj_create(btn);
    lv_obj_set_size(icon_cont, icon_size, icon_size);
    lv_obj_set_style_bg_color(icon_cont, lv_color_hex(bg_color), 0);
    lv_obj_set_style_radius(icon_cont, 6, 0);
    lv_obj_set_style_pad_all(icon_cont, 0, 0);
    lv_obj_set_style_border_width(icon_cont, 0, 0);

    /* 图标：优先 BMP (res/button/*.bmp)，无 BMP 时用 LVGL 符号 */
#ifdef _WIN32
    lv_obj_t *icon = lv_img_create(icon_cont);
    lv_img_set_src(icon, icon_path);
    lv_obj_center(icon);
#else
    lv_obj_t *icon = lv_label_create(icon_cont);
    lv_label_set_text(icon, symbol_fallback);
    lv_obj_set_style_text_color(icon, lv_color_white(), 0);
    lv_obj_set_style_text_font(icon, &lv_font_montserrat_14, 0);
    lv_obj_center(icon);
#endif

    lv_obj_t *lbl = lv_label_create(btn);
    lv_label_set_text(lbl, text);
    lv_obj_set_style_text_color(lbl, lv_color_hex(AMOUNT_BTN_TEXT_COLOR), 0);
    lv_obj_set_style_text_font(lbl, &lv_font_montserrat_14, 0);
    return btn;
}

static int ui_amount_input_page_init_impl(ui_page_t *base, const void *data)
{
    ui_amount_input_page_t *amount_input_page = (ui_amount_input_page_t *)base;
    const ui_amount_input_page_data_t *amount_input_data = (const ui_amount_input_page_data_t *)data;

    if (amount_input_page == NULL || ui_page_get_container(&amount_input_page->page) == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    lv_obj_t *cont = ui_page_get_container(&amount_input_page->page);
    lv_obj_set_size(cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(cont, lv_color_hex(GLOBAL_BG_COLOR), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)GLOBAL_BG_OPA, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    /* 背景图 (res/background/bg_below.bmp) */
    amount_input_page->img_below_bg = lv_img_create(cont);
    if (amount_input_page->img_below_bg != NULL) {
        lv_img_set_src(amount_input_page->img_below_bg, amount_input_data->bg_img_path);
        lv_obj_align(amount_input_page->img_below_bg, LV_ALIGN_BOTTOM_MID, 0, 0);
    }

    /* 主内容区：标题 + 金额输入 */
    lv_obj_t *cont_main = lv_obj_create(cont);
    lv_obj_set_size(cont_main, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_layout(cont_main, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont_main, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(cont_main, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(cont_main, 20, 0);
    lv_obj_set_style_bg_opa(cont_main, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(cont_main, 0, 0);
    lv_obj_align(cont_main, LV_ALIGN_CENTER, 0, -30);

    /* 标题 "Input Amount" */
    amount_input_page->label_title = lv_label_create(cont_main);
    lv_label_set_text(amount_input_page->label_title, "Input Amount");
    lv_obj_set_style_text_color(amount_input_page->label_title, lv_color_hex(AMOUNT_TITLE_COLOR), 0);
    lv_obj_set_style_text_font(amount_input_page->label_title, &lv_font_montserrat_22, 0);

    /* 金额区域：$ + input_box */
    lv_obj_t *cont_amount = lv_obj_create(cont_main);
    lv_obj_set_size(cont_amount, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_layout(cont_amount, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cont_amount, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(cont_amount, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(cont_amount, 4, 0);
    lv_obj_set_style_pad_all(cont_amount, 0, 0);
    lv_obj_set_style_bg_opa(cont_amount, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(cont_amount, 0, 0);

    amount_input_page->label_prefix = lv_label_create(cont_amount);
    lv_label_set_text(amount_input_page->label_prefix, "$");
    lv_obj_set_style_text_color(amount_input_page->label_prefix, lv_color_hex(AMOUNT_TEXT_COLOR), 0);
    lv_obj_set_style_text_font(amount_input_page->label_prefix, &lv_font_montserrat_48, 0);

    ui_input_box_data_t input_box_data = {
        .height = 57,
        .width = 130,
        .bg_color = 0xFFFFFF,
        .bg_opa = (int)LV_OPA_TRANSP,
        .text_color = AMOUNT_TEXT_COLOR,
        .text_font = amount_input_data->input_box_text_font,
        .input_type = INPUT_TYPE_NUM,
        .width_content = 0,
        .max_len = 12,
        .min_len = 0,
    };
    strncpy(input_box_data.placeholder, (const char *)amount_input_data->init_amount,
            sizeof(input_box_data.placeholder) - 1);
    input_box_data.placeholder[sizeof(input_box_data.placeholder) - 1] = '\0';

    amount_input_page->input_box = ui_input_box_create(cont_amount);
    if (amount_input_page->input_box != NULL) {
        (void)ui_input_box_init(amount_input_page->input_box, &input_box_data);
        ui_input_box_set_text(amount_input_page->input_box, (const char *)amount_input_data->init_amount);
    }

    /* 底部操作栏 (res/button/*.bmp) */
    amount_input_page->cont_bottom_bar = lv_obj_create(cont);
    lv_obj_set_size(amount_input_page->cont_bottom_bar, lv_pct(100), 48);
    lv_obj_set_layout(amount_input_page->cont_bottom_bar, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(amount_input_page->cont_bottom_bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(amount_input_page->cont_bottom_bar, LV_FLEX_ALIGN_SPACE_EVENLY,
                         LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(amount_input_page->cont_bottom_bar, 0, 0);
    lv_obj_set_style_bg_opa(amount_input_page->cont_bottom_bar, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(amount_input_page->cont_bottom_bar, 0, 0);
    lv_obj_align(amount_input_page->cont_bottom_bar, LV_ALIGN_BOTTOM_MID, 0, -10);

    amount_input_page->btn_cancel = create_action_button(amount_input_page->cont_bottom_bar,
        AMOUNT_BTN_CANCEL_BG, UI_RES_IMG_BTN_CANCEL, LV_SYMBOL_CLOSE, "Cancel", 24);
    amount_input_page->btn_delete = create_action_button(amount_input_page->cont_bottom_bar,
        AMOUNT_BTN_DELETE_BG, UI_RES_IMG_BTN_DELETE, LV_SYMBOL_BACKSPACE, "Delete", 24);
    amount_input_page->btn_enter = create_action_button(amount_input_page->cont_bottom_bar,
        AMOUNT_BTN_ENTER_BG, UI_RES_IMG_BTN_ENTER, LV_SYMBOL_OK, "Enter", 24);

    lv_obj_add_event_cb(cont, on_amount_input_page_key_event, LV_EVENT_KEY, amount_input_page);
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

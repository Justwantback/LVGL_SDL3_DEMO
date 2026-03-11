/**
 * trans_method_select - 支付方式选择页
 * 蓝湖设计: Card (image_id=acad0d1f), 320x240
 * 链接: https://lanhuapp.com/web/#/item/project/detailDetach?tid=2ce55f5e-efe6-4e84-a02f-6c00c29d2c99&pid=83714801-94d6-4b65-ab58-af0db826ddb1&image_id=acad0d1f-f11f-4f72-aefc-70c9b8ef117b
 */
#include "trans_method_select.h"
#include "../ui_cfg.h"
#include "page.h"
#include "ui_launcher.h"
#include <stdlib.h>
#include <string.h>
#include "lvgl.h"

/* 蓝湖设计稿颜色 (Card - Select Payment Method, 320x240) */
#define TRANS_AMOUNT_COLOR      0x000000   /* text_1 rgba(0,0,0,1) */
#define TRANS_LABEL_CARD_COLOR 0x005FDB   /* text_3 选中 Card rgba(0,95,219,1) */
#define TRANS_LABEL_COLOR      0x000000   /* text_5/text_7 rgba(0,0,0,1) */
#define TRANS_TITLE_COLOR      0x000000   /* text_8 rgba(0,0,0,1) */
#define TRANS_HINT_COLOR       0x444F60   /* text_9 rgba(68,79,96,1) */
#define TRANS_CHECK_BG         0x3BCF5B   /* block_6 rgba(59,207,91,1) */
#define TRANS_GROUP_BORDER     0x005FDB   /* group_1 选中边框 rgba(0,95,219,1) */
#define TRANS_GROUP_SEL_BG     0xDDEAFF   /* 选中项背景色 */
#define TRANS_GROUP_INIT_BG    0xFFFFFF   /* 初始项白色背景 */
#define TRANS_GROUP_BG_OPA     (255 * 60 / 100)   /* 背景不透明度 60% */
#define TRANS_BADGE_BG         0x005FDB   /* text-wrapper 徽章 rgba(0,95,219,1) */
#define TRANS_BADGE_TEXT       0xFFFFFF   /* 徽章数字 rgba(255,255,255,1) */

/* 蓝湖设计稿坐标 (page 320x240) */
#define LANHU_AMOUNT_X     100   /* text_1 margin 26 0 0 100 */
#define LANHU_AMOUNT_Y     26
#define LANHU_BOX2_X       23    /* box_2 margin 10 0 8 23 */
#define LANHU_BOX2_Y       71    /* 26+35+10 */
#define LANHU_GROUP_W      86
#define LANHU_GROUP_H      84
#define LANHU_GROUP_GAP    8     /* group_7/16 margin 0 0 0 8 */
#define LANHU_BADGE_W      18
#define LANHU_BADGE_H      13
#define LANHU_SECTION4_Y   162   /* section_4 */
#define LANHU_TITLE_X      64    /* text_8 margin 3 0 0 64 */
#define LANHU_TITLE_Y      (LANHU_SECTION4_Y + 3)
#define LANHU_SECTION5_Y   (LANHU_TITLE_Y + 21 + 6)
#define LANHU_CHECK_X     133   /* block_6 margin 12 0 0 133 */
#define LANHU_HINT_X       87    /* text_9 left 87 */
#define LANHU_HINT_Y       (LANHU_SECTION5_Y + 16)

struct ui_trans_method_select_page {
    ui_page_t page;
    lv_obj_t *img_below_bg;
    lv_obj_t *label_amount;
    lv_obj_t *label_title;
    lv_obj_t *check_indicator;
    lv_obj_t *label_hint;
};

static int ui_trans_method_select_page_init_impl(ui_page_t *base, const void *data);
static int ui_trans_method_select_page_update_impl(ui_page_t *base, const void *update_data);
static int ui_trans_method_select_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param);
static int ui_trans_method_select_page_deinit_impl(ui_page_t *base);
static int ui_trans_method_select_page_destroy_impl(ui_page_t *base);

static const ui_page_ops_t s_trans_method_select_page_ops = {
    .init = ui_trans_method_select_page_init_impl,
    .update = ui_trans_method_select_page_update_impl,
    .on_disp_event = ui_trans_method_select_page_on_disp_event_impl,
    .deinit = ui_trans_method_select_page_deinit_impl,
    .destroy = ui_trans_method_select_page_destroy_impl,
};

ui_trans_method_select_page_data_t ui_trans_method_select_page_get_default_data(void)
{
    ui_trans_method_select_page_data_t data = {0};
    data.bg_color = 0xFFFFFF;
    data.bg_opa = (int)LV_OPA_COVER;
    return data;
}

ui_trans_method_select_page_t *ui_trans_method_select_page_create(lv_obj_t *parent)
{
    if (parent == NULL) return NULL;

    ui_trans_method_select_page_t *page = (ui_trans_method_select_page_t *)ui_page_create(parent, sizeof(ui_trans_method_select_page_t));
    if (page == NULL) return NULL;

    (void)ui_page_bind_ops(&page->page, UI_PAGE_ID_TRANS_METHOD_SELECT, &s_trans_method_select_page_ops);
    return page;
}

/* 创建支付方式项：徽章 + 图标 + 文字，垂直布局，图标与文字分开不叠加 */
static lv_obj_t *create_method_item(lv_obj_t *parent, int x, int y, const char *icon_path,
                                    const char *label_text, lv_color_t label_color,
                                    const char *badge_num, int is_selected)
{
    lv_obj_t *item = lv_obj_create(parent);
    lv_obj_set_pos(item, x, y);
    lv_obj_set_size(item, LANHU_GROUP_W, LANHU_GROUP_H);
    lv_obj_set_layout(item, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(item, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(item, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(item, 0, 0);
    lv_obj_set_style_pad_row(item, 5, 0);
    lv_obj_set_style_radius(item, 12, 0);   /* 圆角 12dp */
    if (is_selected) {
        lv_obj_set_style_bg_color(item, lv_color_hex(TRANS_GROUP_SEL_BG), 0);
        lv_obj_set_style_bg_opa(item, (lv_opa_t)TRANS_GROUP_BG_OPA, 0);
        lv_obj_set_style_border_width(item, 1, 0);
        lv_obj_set_style_border_color(item, lv_color_hex(TRANS_GROUP_BORDER), 0);
        lv_obj_set_style_border_opa(item, LV_OPA_COVER, 0);   /* 外框不透明 */
    } else {
        lv_obj_set_style_bg_color(item, lv_color_hex(TRANS_GROUP_INIT_BG), 0);
        lv_obj_set_style_bg_opa(item, (lv_opa_t)TRANS_GROUP_BG_OPA, 0);
        lv_obj_set_style_border_width(item, 0, 0);
    }

    /* 徽章 text-wrapper: 18x13, 圆角 3dp, 蓝色背景, 白色数字 */
    lv_obj_t *badge = lv_obj_create(item);
    lv_obj_set_size(badge, LANHU_BADGE_W, LANHU_BADGE_H);
    lv_obj_set_style_bg_color(badge, lv_color_hex(TRANS_BADGE_BG), 0);
    lv_obj_set_style_radius(badge, 3, 0);   /* 圆角 3dp */
    lv_obj_set_style_pad_all(badge, 0, 0);
    lv_obj_set_style_border_width(badge, 0, 0);
    lv_obj_set_style_shadow_width(badge, 0, 0);
    lv_obj_t *badge_lbl = lv_label_create(badge);
    lv_label_set_text(badge_lbl, badge_num);
    lv_obj_set_style_text_color(badge_lbl, lv_color_hex(TRANS_BADGE_TEXT), 0);
    lv_obj_set_style_text_font(badge_lbl, &lv_font_montserrat_14, 0);
    lv_obj_center(badge_lbl);

    /* 图标 block_1/group_8/block_5: 24x24 - 使用真实图片资源 res/transaction/ */
#ifdef _WIN32
    lv_obj_t *img = lv_img_create(item);
    lv_img_set_src(img, icon_path);
    lv_obj_set_style_img_recolor_opa(img, LV_OPA_TRANSP, 0);
#else
    (void)icon_path;
    lv_obj_t *img = lv_label_create(item);
    lv_label_set_text(img, LV_SYMBOL_IMAGE);
    lv_obj_set_style_text_color(img, lv_color_hex(TRANS_LABEL_CARD_COLOR), 0);
    lv_obj_set_style_text_font(img, &lv_font_montserrat_20, 0);
#endif

    /* 文字 text_3/5/7: 16pt - 图标与文字分开布局 */
    lv_obj_t *lbl = lv_label_create(item);
    lv_label_set_text(lbl, label_text);
    lv_obj_set_style_text_color(lbl, label_color, 0);
    lv_obj_set_style_text_font(lbl, &lv_font_montserrat_20, 0);

    return item;
}

static int ui_trans_method_select_page_init_impl(ui_page_t *base, const void *data)
{
    ui_trans_method_select_page_t *trans_page = (ui_trans_method_select_page_t *)base;
    const ui_trans_method_select_page_data_t *trans_data = (const ui_trans_method_select_page_data_t *)data;

    if (trans_page == NULL || ui_page_get_container(&trans_page->page) == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    (void)trans_data;
    lv_obj_t *cont = ui_page_get_container(&trans_page->page);
    lv_obj_set_size(cont, UI_SCREEN_MAIN_WIDTH, UI_SCREEN_MAIN_HEIGHT);
    lv_obj_set_style_bg_color(cont, lv_color_hex(GLOBAL_BG_COLOR), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)GLOBAL_BG_OPA, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    /* 背景图 (res/background/bg_below.bmp) - 设计稿下半部分莲花和波浪图案 */
    trans_page->img_below_bg = lv_img_create(cont);
    if (trans_page->img_below_bg != NULL) {
        lv_img_set_src(trans_page->img_below_bg, UI_RES_IMG_BELOW_BG_PATH);
        lv_obj_align(trans_page->img_below_bg, LV_ALIGN_BOTTOM_MID, 0, 0);
    }

    /* text_1: $ 600.00 - margin 26 0 0 100, fontSize 30 */
    trans_page->label_amount = lv_label_create(cont);
    lv_obj_set_pos(trans_page->label_amount, LANHU_AMOUNT_X, LANHU_AMOUNT_Y);
    lv_label_set_text(trans_page->label_amount, "$ 600.00");
    lv_obj_set_style_text_color(trans_page->label_amount, lv_color_hex(TRANS_AMOUNT_COLOR), 0);
    lv_obj_set_style_text_font(trans_page->label_amount, &lv_font_montserrat_22, 0);

    /* box_2: 三种支付方式 - group_1(Card选中) group_7(QR) group_16(Scan) */
    create_method_item(cont, LANHU_BOX2_X, LANHU_BOX2_Y,
                      UI_RES_IMG_TRANS_CARD, "Card", lv_color_hex(TRANS_LABEL_CARD_COLOR), "1", 1);
    create_method_item(cont, LANHU_BOX2_X + LANHU_GROUP_W + LANHU_GROUP_GAP, LANHU_BOX2_Y,
                      UI_RES_IMG_TRANS_QR, "QR", lv_color_hex(TRANS_LABEL_COLOR), "2", 0);
    create_method_item(cont, LANHU_BOX2_X + (LANHU_GROUP_W + LANHU_GROUP_GAP) * 2, LANHU_BOX2_Y,
                      UI_RES_IMG_TRANS_SCAN, "Scan", lv_color_hex(TRANS_LABEL_COLOR), "3", 0);

    /* text_8: Select Payment Method - 水平居中, fontSize 18 */
    trans_page->label_title = lv_label_create(cont);
    lv_obj_align(trans_page->label_title, LV_ALIGN_TOP_MID, 0, LANHU_TITLE_Y);
    lv_label_set_text(trans_page->label_title, "Select Payment Method");
    lv_obj_set_style_text_color(trans_page->label_title, lv_color_hex(TRANS_TITLE_COLOR), 0);
    lv_obj_set_style_text_font(trans_page->label_title, &lv_font_montserrat_20, 0);

    /* section_5: Press [icon] to Confirm - 图标与文字并排，整体水平居中 */
    lv_obj_t *hint_row = lv_obj_create(cont);
    lv_obj_set_pos(hint_row, 0, LANHU_HINT_Y);
    lv_obj_set_size(hint_row, UI_SCREEN_MAIN_WIDTH, 24);
    lv_obj_set_layout(hint_row, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(hint_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(hint_row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(hint_row, 8, 0);
    lv_obj_set_style_pad_all(hint_row, 0, 0);
    lv_obj_set_style_bg_opa(hint_row, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(hint_row, 0, 0);

    lv_obj_t *lbl_press = lv_label_create(hint_row);
    lv_label_set_text(lbl_press, "Press");
    lv_obj_set_style_text_color(lbl_press, lv_color_hex(TRANS_HINT_COLOR), 0);
    lv_obj_set_style_text_font(lbl_press, &lv_font_montserrat_14, 0);

    /* block_6: 24x24, 使用 btn_enter.bmp 资源 */
    trans_page->check_indicator = lv_img_create(hint_row);
    lv_img_set_src(trans_page->check_indicator, UI_RES_IMG_BTN_ENTER);
    lv_obj_set_size(trans_page->check_indicator, 24, 24);

    trans_page->label_hint = lv_label_create(hint_row);
    lv_label_set_text(trans_page->label_hint, "to Confirm");
    lv_obj_set_style_text_color(trans_page->label_hint, lv_color_hex(TRANS_HINT_COLOR), 0);
    lv_obj_set_style_text_font(trans_page->label_hint, &lv_font_montserrat_14, 0);

    return UI_RET_OK;
}

static int ui_trans_method_select_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param)
{
    return ui_trans_method_select_page_update_impl(base, (const void *)param);
}

static int ui_trans_method_select_page_update_impl(ui_page_t *base, const void *update_data)
{
    ui_trans_method_select_page_t *trans_page = (ui_trans_method_select_page_t *)base;
    const ui_trans_method_select_page_param_t *param = (const ui_trans_method_select_page_param_t *)update_data;

    if (trans_page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    (void)param;
    return UI_RET_OK;
}

static int ui_trans_method_select_page_deinit_impl(ui_page_t *base)
{
    ui_trans_method_select_page_t *trans_page = (ui_trans_method_select_page_t *)base;
    if (trans_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    lv_obj_clean(ui_page_get_container(&trans_page->page));
    return UI_RET_OK;
}

static int ui_trans_method_select_page_destroy_impl(ui_page_t *base)
{
    ui_trans_method_select_page_t *trans_page = (ui_trans_method_select_page_t *)base;
    if (trans_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return UI_RET_OK;
}

int ui_trans_method_select_page_init(ui_trans_method_select_page_t *page, const ui_trans_method_select_page_data_t *data)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_init(&page->page, data);
}

int ui_trans_method_select_page_update(ui_trans_method_select_page_t *page, const ui_trans_method_select_page_param_t *param)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_update(&page->page, param);
}

int ui_trans_method_select_page_destroy(ui_trans_method_select_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_destroy(&page->page);
}

int ui_trans_method_select_page_deinit(ui_trans_method_select_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_deinit(&page->page);
}

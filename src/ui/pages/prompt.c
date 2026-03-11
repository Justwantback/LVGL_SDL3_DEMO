/**
 * prompt - 提示页
 * 蓝湖设计: image_id=8230c537(成功), c72f492c(错误), bc0a9879(信息), 320x240
 * 链接: https://lanhuapp.com/web/#/item/project/detailDetach?pid=83714801-94d6-4b65-ab58-af0db826ddb1&image_id=...
 * 图标枚举映射到 res/prompt/ 本地资源 (ui_cfg.h)，图标下文字通过 param 传入
 */
#include "prompt.h"
#include "../ui_cfg.h"
#include "page.h"
#include "ui_launcher.h"
#include <stdlib.h>
#include <string.h>
#include "lvgl.h"

/* 蓝湖设计稿颜色 (320x240) */
#define PROMPT_TEXT_COLOR  0x000000   /* 图标下文字 rgba(0,0,0,1) */

/* 蓝湖设计稿坐标 (page 320x240) */
#define LANHU_ICON_SIZE    48
#define LANHU_ICON_Y       60       /* 图标区域 top */
#define LANHU_TEXT_GAP     12       /* 图标与文字间距 */
#define LANHU_TEXT_FONT    (&lv_font_montserrat_20)   /* 18pt 对应 */
#define PROMPT_BG_W        260      /* 白色背景区域 */
#define PROMPT_BG_H        180
#define PROMPT_BG_OPA      (255 * 60 / 100)   /* 60% 不透明度 */

struct ui_prompt_page {
    ui_page_t page;
    lv_obj_t *img_icon;
    lv_obj_t *label_text;
};

static int ui_prompt_page_init_impl(ui_page_t *base, const void *data);
static int ui_prompt_page_update_impl(ui_page_t *base, const void *update_data);
static int ui_prompt_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param);
static int ui_prompt_page_deinit_impl(ui_page_t *base);
static int ui_prompt_page_destroy_impl(ui_page_t *base);

static const ui_page_ops_t s_prompt_page_ops = {
    .init = ui_prompt_page_init_impl,
    .update = ui_prompt_page_update_impl,
    .on_disp_event = ui_prompt_page_on_disp_event_impl,
    .deinit = ui_prompt_page_deinit_impl,
    .destroy = ui_prompt_page_destroy_impl,
};

/** 图标枚举 → res/prompt/ 本地资源路径 */
static const char *get_icon_path(ui_prompt_icon_t icon)
{
    switch (icon) {
    case UI_PROMPT_ICON_SUCCESS: return UI_RES_IMG_PROMPT_SUCCESS;
    case UI_PROMPT_ICON_ERROR:   return UI_RES_IMG_PROMPT_ERROR;
    case UI_PROMPT_ICON_PROCESS:    return UI_RES_IMG_PROMPT_PROCESS;
    default:                     return UI_RES_IMG_PROMPT_PROCESS;
    }
}

ui_prompt_page_data_t ui_prompt_page_get_default_data(void)
{
    ui_prompt_page_data_t data = {0};
    data.bg_color = GLOBAL_BG_COLOR;
    data.bg_opa = (int)GLOBAL_BG_OPA;
    data.default_icon = UI_PROMPT_ICON_SUCCESS;
    data.default_text = "Success";
    return data;
}

ui_prompt_page_t *ui_prompt_page_create(lv_obj_t *parent)
{
    if (parent == NULL) return NULL;

    ui_prompt_page_t *page = (ui_prompt_page_t *)ui_page_create(parent, sizeof(ui_prompt_page_t));
    if (page == NULL) return NULL;

    (void)ui_page_bind_ops(&page->page, UI_PAGE_ID_PROMPT, &s_prompt_page_ops);
    return page;
}

static int ui_prompt_page_init_impl(ui_page_t *base, const void *data)
{
    ui_prompt_page_t *prompt_page = (ui_prompt_page_t *)base;
    const ui_prompt_page_data_t *prompt_data = (const ui_prompt_page_data_t *)data;

    if (prompt_page == NULL || ui_page_get_container(&prompt_page->page) == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    lv_obj_t *cont = ui_page_get_container(&prompt_page->page);
    lv_obj_set_size(cont, UI_SCREEN_MAIN_WIDTH, UI_SCREEN_MAIN_HEIGHT);
    lv_obj_set_style_bg_color(cont, lv_color_hex(prompt_data->bg_color), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)prompt_data->bg_opa, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    /* 背景图 (res/background/bg_below.bmp) */
    lv_obj_t *img_bg = lv_img_create(cont);
    lv_img_set_src(img_bg, UI_RES_IMG_BELOW_BG_PATH);
    lv_obj_align(img_bg, LV_ALIGN_BOTTOM_MID, 0, 0);

    /* 260x180 白色背景，居中，不透明度 60% */
    lv_obj_t *white_bg = lv_obj_create(cont);
    lv_obj_set_size(white_bg, PROMPT_BG_W, PROMPT_BG_H);
    lv_obj_center(white_bg);
    lv_obj_set_style_bg_color(white_bg, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_bg_opa(white_bg, (lv_opa_t)PROMPT_BG_OPA, 0);
    lv_obj_set_style_border_width(white_bg, 0, 0);
    lv_obj_set_style_pad_all(white_bg, 0, 0);
    lv_obj_set_style_radius(white_bg, 12, 0);

    /* 图标 + 文字容器：垂直布局，水平居中（置于白色背景内） */
    lv_obj_t *content = lv_obj_create(white_bg);
    lv_obj_set_size(content, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_center(content);
    lv_obj_set_layout(content, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(content, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(content, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(content, LANHU_TEXT_GAP, 0);
    lv_obj_set_style_pad_all(content, 0, 0);
    lv_obj_set_style_bg_opa(content, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(content, 0, 0);

    /* 图标：使用 res/prompt/ 资源，图标与文字分开布局 */
    ui_prompt_icon_t icon = prompt_data->default_icon;
    const char *text = prompt_data->default_text != NULL ? prompt_data->default_text : "Success";

    prompt_page->img_icon = lv_img_create(content);
    lv_img_set_src(prompt_page->img_icon, get_icon_path(icon));

    /* 文字：图标下的文字 */
    prompt_page->label_text = lv_label_create(content);
    lv_label_set_text(prompt_page->label_text, text);
    lv_obj_set_style_text_color(prompt_page->label_text, lv_color_hex(PROMPT_TEXT_COLOR), 0);
    lv_obj_set_style_text_font(prompt_page->label_text, LANHU_TEXT_FONT, 0);

    return UI_RET_OK;
}

static int ui_prompt_page_update_impl(ui_page_t *base, const void *update_data)
{
    ui_prompt_page_t *prompt_page = (ui_prompt_page_t *)base;
    const ui_prompt_page_param_t *param = (const ui_prompt_page_param_t *)update_data;

    if (prompt_page == NULL || param == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    /* 更新图标 */
    if (prompt_page->img_icon != NULL) {
        lv_img_set_src(prompt_page->img_icon, get_icon_path(param->icon));
    }

    /* 更新图标下文字 */
    if (prompt_page->label_text != NULL && param->text != NULL) {
        lv_label_set_text(prompt_page->label_text, param->text);
    }

    return UI_RET_OK;
}

static int ui_prompt_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param)
{
    return ui_prompt_page_update_impl(base, (const void *)param);
}

static int ui_prompt_page_deinit_impl(ui_page_t *base)
{
    ui_prompt_page_t *prompt_page = (ui_prompt_page_t *)base;
    if (prompt_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    lv_obj_clean(ui_page_get_container(&prompt_page->page));
    return UI_RET_OK;
}

static int ui_prompt_page_destroy_impl(ui_page_t *base)
{
    ui_prompt_page_t *prompt_page = (ui_prompt_page_t *)base;
    if (prompt_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return UI_RET_OK;
}

int ui_prompt_page_init(ui_prompt_page_t *page, const ui_prompt_page_data_t *data)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_init(&page->page, data);
}

int ui_prompt_page_update(ui_prompt_page_t *page, const ui_prompt_page_param_t *param)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_update(&page->page, param);
}

int ui_prompt_page_destroy(ui_prompt_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_destroy(&page->page);
}

int ui_prompt_page_deinit(ui_prompt_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_prompt_page_deinit(&page->page);
}

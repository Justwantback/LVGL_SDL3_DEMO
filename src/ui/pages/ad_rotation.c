#include "ad_rotaion.h"
#include "../ui_cfg.h"
#include "page.h"
#include "lvgl.h"
#include <stdlib.h>
#include <string.h>

#define AD_ROTATION_IMG_SLIDE_DURATION  450
#define AD_ROTATION_IMG_SLIDE_PATH      lv_anim_path_ease_out

struct ui_ad_rotation_page {
    ui_page_t page;
    ui_ad_rotation_page_data_t data;
    lv_obj_t *ad_img_a;   /* 双缓冲：交替作为当前/下一张 */
    lv_obj_t *ad_img_b;
    int       ad_img_active; /* 0=a 当前, 1=b 当前 */
    lv_timer_t *ad_rotation_timer;
};

static int ui_ad_rotation_page_init_impl(ui_page_t *base, const void *data);
static int ui_ad_rotation_page_update_impl(ui_page_t *base, const void *update_data);
static int ui_ad_rotation_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param);
static int ui_ad_rotation_page_deinit_impl(ui_page_t *base);
static int ui_ad_rotation_page_destroy_impl(ui_page_t *base);

/* 双图衔接切换：out 下滑出，in 从上方滑入，同步进行 */
static void ad_rotation_switch_anim_cb(void *var, int32_t value)
{
    ui_ad_rotation_page_t *ad_page = (ui_ad_rotation_page_t *)var;
    lv_obj_t *cont = lv_obj_get_parent(ad_page->ad_img_a);
    int32_t h = lv_obj_get_height(cont);
    lv_obj_t *out = ad_page->ad_img_active ? ad_page->ad_img_b : ad_page->ad_img_a;
    lv_obj_t *in  = ad_page->ad_img_active ? ad_page->ad_img_a : ad_page->ad_img_b;
    lv_obj_set_y(out, value);       /* 0 -> h 下滑出 */
    lv_obj_set_y(in, value - h);    /* -h -> 0 从上方滑入 */
}

static void ad_rotation_switch_anim_completed_cb(lv_anim_t *a)
{
    ui_ad_rotation_page_t *ad_page = (ui_ad_rotation_page_t *)lv_anim_get_user_data(a);
    if (ad_page == NULL) return;
    lv_obj_t *cont = lv_obj_get_parent(ad_page->ad_img_a);
    int32_t h = lv_obj_get_height(cont);
    if (h <= 0) h = 128;
    lv_obj_t *out = ad_page->ad_img_active ? ad_page->ad_img_b : ad_page->ad_img_a;
    ad_page->ad_img_active = !ad_page->ad_img_active;
    lv_obj_set_y(out, -h);  /* 重置到上方，下次作为 in 使用 */
}

static const ui_page_ops_t s_ad_rotation_page_ops = {
    .init = ui_ad_rotation_page_init_impl,
    .update = ui_ad_rotation_page_update_impl,
    .on_disp_event = ui_ad_rotation_page_on_disp_event_impl,
    .deinit = ui_ad_rotation_page_deinit_impl,
    .destroy = ui_ad_rotation_page_destroy_impl,
};

ui_ad_rotation_page_data_t ui_ad_rotation_page_get_default_data(void)
{
    ui_ad_rotation_page_data_t data = {0};
    data.ad_rotation_interval = 2000;
    data.ad_rotation_img_index = 0;
    data.ad_rotation_img_count = 4;
    strcpy(data.ad_rotation_img_path[0], UI_RES_IMG_ADV_0);
    strcpy(data.ad_rotation_img_path[1], UI_RES_IMG_ADV_1);
    strcpy(data.ad_rotation_img_path[2], UI_RES_IMG_ADV_2);
    strcpy(data.ad_rotation_img_path[3], UI_RES_IMG_ADV_3);
    return data;
}

ui_ad_rotation_page_t *ui_ad_rotation_page_create(lv_obj_t *parent)
{
    if (parent == NULL) return NULL;

    ui_ad_rotation_page_t *page = (ui_ad_rotation_page_t *)ui_page_create(parent, sizeof(ui_ad_rotation_page_t));
    if (page == NULL) return NULL;

    (void)ui_page_bind_ops(&page->page, UI_PAGE_ID_AD_ROTATION, &s_ad_rotation_page_ops);
    return page;
}

static void ui_ad_rotation_page_timer_callback(lv_timer_t *timer)
{
    ui_ad_rotation_page_t *ad_page = (ui_ad_rotation_page_t *)lv_timer_get_user_data(timer);
    if (ad_page == NULL || ad_page->ad_img_a == NULL || ad_page->data.ad_rotation_img_count <= 1) return;

    ad_page->data.ad_rotation_img_index++;
    if (ad_page->data.ad_rotation_img_index >= ad_page->data.ad_rotation_img_count) {
        ad_page->data.ad_rotation_img_index = 0;
    }

    lv_obj_t *in = ad_page->ad_img_active ? ad_page->ad_img_a : ad_page->ad_img_b;
    lv_obj_t *cont = lv_obj_get_parent(in);
    int32_t h = lv_obj_get_height(cont);
    if (h <= 0) h = 128;

    /* in 预加载下一张，置于上方 */
    lv_image_set_src(in, ad_page->data.ad_rotation_img_path[ad_page->data.ad_rotation_img_index]);
    lv_obj_set_y(in, -h);

    /* 双图同步滑动：out 下滑出，in 从上方滑入 */
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, ad_page);
    lv_anim_set_exec_cb(&a, ad_rotation_switch_anim_cb);
    lv_anim_set_values(&a, 0, h);
    lv_anim_set_duration(&a, AD_ROTATION_IMG_SLIDE_DURATION);
    lv_anim_set_path_cb(&a, AD_ROTATION_IMG_SLIDE_PATH);
    lv_anim_set_user_data(&a, ad_page);
    lv_anim_set_completed_cb(&a, ad_rotation_switch_anim_completed_cb);
    lv_anim_start(&a);
}

static int ui_ad_rotation_page_init_impl(ui_page_t *base, const void *data)
{
    ui_ad_rotation_page_t *ad_page = (ui_ad_rotation_page_t *)base;
    const ui_ad_rotation_page_data_t *ad_data = (const ui_ad_rotation_page_data_t *)data;

    if (ad_page == NULL || ui_page_get_container(&ad_page->page) == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    (void)ad_data;
    lv_obj_t *cont = ui_page_get_container(&ad_page->page);
    lv_obj_set_size(cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(cont, lv_color_hex(GLOBAL_BG_COLOR), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)GLOBAL_BG_OPA, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(cont, LV_OBJ_FLAG_OVERFLOW_VISIBLE);  /* 允许子对象滑出可见 */

    int32_t h = lv_obj_get_height(lv_obj_get_parent(cont));
    if (h <= 0) h = 128;

    lv_obj_t *img_a = lv_image_create(cont);
    lv_image_set_src(img_a, ad_data->ad_rotation_img_path[ad_data->ad_rotation_img_index]);
    lv_obj_align(img_a, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_y(img_a, 0);

    lv_obj_t *img_b = lv_image_create(cont);
    lv_obj_align(img_b, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_y(img_b, -h);  /* 预置于上方，切换时滑入 */

    ad_page->ad_img_a = img_a;
    ad_page->ad_img_b = img_b;
    ad_page->ad_img_active = 0;  /* a 为当前 */
    memcpy(&ad_page->data, ad_data, sizeof(ui_ad_rotation_page_data_t));

    ad_page->ad_rotation_timer = lv_timer_create(ui_ad_rotation_page_timer_callback, ad_data->ad_rotation_interval, ad_page);

    return UI_RET_OK;
}

static int ui_ad_rotation_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param)
{
    return ui_ad_rotation_page_update_impl(base, (const void *)param);
}

static int ui_ad_rotation_page_update_impl(ui_page_t *base, const void *update_data)
{
    ui_ad_rotation_page_t *ad_page = (ui_ad_rotation_page_t *)base;
    const ui_ad_rotation_page_param_t *param = (const ui_ad_rotation_page_param_t *)update_data;

    if (ad_page == NULL || param == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    (void)param;
    return UI_RET_OK;
}

static int ui_ad_rotation_page_deinit_impl(ui_page_t *base)
{
    ui_ad_rotation_page_t *ad_page = (ui_ad_rotation_page_t *)base;
    if (ad_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    if (ad_page->ad_rotation_timer != NULL) {
        lv_timer_delete(ad_page->ad_rotation_timer);
        ad_page->ad_rotation_timer = NULL;
    }
    lv_obj_clean(ui_page_get_container(&ad_page->page));
    return UI_RET_OK;
}

static int ui_ad_rotation_page_destroy_impl(ui_page_t *base)
{
    ui_ad_rotation_page_t *ad_page = (ui_ad_rotation_page_t *)base;
    if (ad_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return UI_RET_OK;
}

int ui_ad_rotation_page_init(ui_ad_rotation_page_t *page, const ui_ad_rotation_page_data_t *data)
{
    if (page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return ui_page_init(&page->page, data);
}

int ui_ad_rotation_page_update(ui_ad_rotation_page_t *page, const ui_ad_rotation_page_param_t *param)
{
    if (page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return ui_page_update(&page->page, param);
}

int ui_ad_rotation_page_destroy(ui_ad_rotation_page_t *page)
{
    if (page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return ui_page_destroy(&page->page);
}

int ui_ad_rotation_page_deinit(ui_ad_rotation_page_t *page)
{
    if (page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return ui_page_deinit(&page->page);
}

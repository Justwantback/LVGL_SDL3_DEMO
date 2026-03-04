#include "ad_rotaion.h"
#include "../ui_cfg.h"
#include "page.h"
#include <stdlib.h>
#include <string.h>

struct ui_ad_rotation_page {
    ui_page_t page;
    ui_ad_rotation_page_data_t data;
    lv_obj_t *ad_active_img;
    lv_timer_t *ad_rotation_timer;
};

static int ui_ad_rotation_page_init_impl(ui_page_t *base, const void *data);
static int ui_ad_rotation_page_update_impl(ui_page_t *base, const void *update_data);
static int ui_ad_rotation_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param);
static int ui_ad_rotation_page_deinit_impl(ui_page_t *base);
static int ui_ad_rotation_page_destroy_impl(ui_page_t *base);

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
    if (ad_page == NULL || ad_page->ad_active_img == NULL || ad_page->data.ad_rotation_img_count <= 1) return;
    ad_page->data.ad_rotation_img_index++;
    if (ad_page->data.ad_rotation_img_index >= ad_page->data.ad_rotation_img_count) {
        ad_page->data.ad_rotation_img_index = 0;
    }
    printf("switch to image: %s\n", ad_page->data.ad_rotation_img_path[ad_page->data.ad_rotation_img_index]);
    lv_image_set_src(ad_page->ad_active_img, ad_page->data.ad_rotation_img_path[ad_page->data.ad_rotation_img_index]);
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

    lv_obj_t *ad_active_img = lv_image_create(cont);
    lv_image_set_src(ad_active_img, ad_data->ad_rotation_img_path[ad_data->ad_rotation_img_index]);
    lv_obj_align(ad_active_img, LV_ALIGN_CENTER, 0, 0);
    ad_page->ad_active_img = ad_active_img;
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

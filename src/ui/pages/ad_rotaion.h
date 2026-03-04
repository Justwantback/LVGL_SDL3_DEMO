#ifndef __UI_PAGE_AD_ROTATION_H__
#define __UI_PAGE_AD_ROTATION_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "page.h"
#include "comps.h"
#include "lvgl/lvgl.h"
#include "app_events.h"

#define UI_AD_ROTATION_IMG_PATH_MAX 5
#define UI_AD_ROTATION_IMG_PATH_SIZE 64


typedef struct ui_ad_rotation_page ui_ad_rotation_page_t;

typedef struct ui_ad_rotation_page_param {
    /* 预留 */
} ui_ad_rotation_page_param_t;

typedef struct ui_ad_rotation_page_data {
    int ad_rotation_interval;
    int ad_rotation_img_index;
    int ad_rotation_img_count;
    unsigned char ad_rotation_img_path[UI_AD_ROTATION_IMG_PATH_MAX][UI_AD_ROTATION_IMG_PATH_SIZE];
} ui_ad_rotation_page_data_t;


ui_ad_rotation_page_t *ui_ad_rotation_page_create(lv_obj_t *parent);
int ui_ad_rotation_page_init(ui_ad_rotation_page_t *page, const ui_ad_rotation_page_data_t *data);
int ui_ad_rotation_page_update(ui_ad_rotation_page_t *page, const ui_ad_rotation_page_param_t *param);
int ui_ad_rotation_page_destroy(ui_ad_rotation_page_t *page);
int ui_ad_rotation_page_deinit(ui_ad_rotation_page_t *page);
ui_ad_rotation_page_data_t ui_ad_rotation_page_get_default_data(void);

#ifdef __cplusplus
}
#endif

#endif

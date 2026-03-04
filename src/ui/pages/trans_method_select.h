#ifndef __UI_PAGE_TRANS_METHOD_SELECT_H__
#define __UI_PAGE_TRANS_METHOD_SELECT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "page.h"
#include "comps.h"
#include "lvgl/lvgl.h"
#include "app_events.h"

typedef struct ui_trans_method_select_page ui_trans_method_select_page_t;

typedef struct ui_trans_method_select_page_param {
    /* 预留 */
} ui_trans_method_select_page_param_t;

typedef struct ui_trans_method_select_page_data {
    int bg_color;
    int bg_opa;
    /* 预留 */
} ui_trans_method_select_page_data_t;

ui_trans_method_select_page_t *ui_trans_method_select_page_create(lv_obj_t *parent);
int ui_trans_method_select_page_init(ui_trans_method_select_page_t *page, const ui_trans_method_select_page_data_t *data);
int ui_trans_method_select_page_update(ui_trans_method_select_page_t *page, const ui_trans_method_select_page_param_t *param);
int ui_trans_method_select_page_destroy(ui_trans_method_select_page_t *page);
int ui_trans_method_select_page_deinit(ui_trans_method_select_page_t *page);
ui_trans_method_select_page_data_t ui_trans_method_select_page_get_default_data(void);

#ifdef __cplusplus
}
#endif

#endif

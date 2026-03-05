#ifndef __UI_PAGE_FUNC_MENU_H__
#define __UI_PAGE_FUNC_MENU_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "page.h"
#include "comps.h"
#include "lvgl/lvgl.h"
#include "app_events.h"
#include "menulist.h"

typedef struct ui_func_menu_page ui_func_menu_page_t;

typedef struct ui_func_menu_page_param {
    char title[16];
    int item_count;
    
} ui_func_menu_page_param_t;

typedef struct ui_func_menu_page_data {
    int bg_color;
    int bg_opa;
    
} ui_func_menu_page_data_t;

ui_func_menu_page_t *ui_func_menu_page_create(lv_obj_t *parent);
int ui_func_menu_page_init(ui_func_menu_page_t *page, const ui_func_menu_page_data_t *data);
int ui_func_menu_page_update(ui_func_menu_page_t *page, const ui_func_menu_page_param_t *param);
int ui_func_menu_page_destroy(ui_func_menu_page_t *page);
int ui_func_menu_page_deinit(ui_func_menu_page_t *page);
ui_func_menu_page_data_t ui_func_menu_page_get_default_data(void);

#ifdef __cplusplus
}
#endif

#endif

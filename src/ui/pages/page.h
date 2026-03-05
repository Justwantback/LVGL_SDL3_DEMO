#ifndef __UI_PAGE_H__
#define __UI_PAGE_H__

#include <stddef.h>
#include "lvgl.h"
#include "app_events.h"

typedef enum ui_page_id {
    UI_PAGE_ID_START = 0,
    UI_PAGE_ID_DESKTOP = UI_PAGE_ID_START,
    UI_PAGE_ID_AD_ROTATION = UI_PAGE_ID_START + 1,
    UI_PAGE_ID_FUNC_MENU = UI_PAGE_ID_START + 2,
    UI_PAGE_ID_GOODS_ADD = UI_PAGE_ID_START + 3,
    UI_PAGE_ID_PROMPT = UI_PAGE_ID_START + 4,
    UI_PAGE_ID_PIN_ENTRY = UI_PAGE_ID_START + 5,
    UI_PAGE_ID_TRANS_METHOD_SELECT = UI_PAGE_ID_START + 6,
    UI_PAGE_ID_AMOUNT_INPUT = UI_PAGE_ID_START + 7,
    UI_PAGE_ID_MAX,
} ui_page_id_t;

typedef struct ui_page ui_page_t;

typedef struct ui_page_ops {
    int (*init)(ui_page_t *page, const void *init_data);
    int (*update)(ui_page_t *page, const void *update_data);
    int (*on_disp_event)(ui_page_t *page, const ui_disp_param_t *param);
    int (*deinit)(ui_page_t *page);
    int (*destroy)(ui_page_t *page);
} ui_page_ops_t;

struct ui_page {
    int page_id;
    lv_obj_t *container;
    const ui_page_ops_t *ops;
};

extern ui_page_t* global_ui_pages[UI_PAGE_ID_MAX];


ui_page_t *ui_page_create(lv_obj_t *parent, size_t page_size);
int ui_page_bind_ops(ui_page_t *page, int page_id, const ui_page_ops_t *ops);
int ui_page_init(ui_page_t *page, const void *init_data);
int ui_page_update(ui_page_t *page, const void *update_data);
int ui_page_on_disp_event(ui_page_t *page, const void *param);
int ui_page_deinit(ui_page_t *page);
int ui_page_destroy(ui_page_t *page);
lv_obj_t *ui_page_get_container(const ui_page_t *page);

#endif

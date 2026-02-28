#ifndef __UI_PAGE_H__
#define __UI_PAGE_H__
#include "lvgl.h"

typedef struct ui_page{
    lv_obj_t *container;
}ui_page_t;


ui_page_t *ui_page_create(lv_obj_t *parent);

int ui_page_init(ui_page_t *page);

lv_obj_t *ui_page_get_container(ui_page_t *page);


#endif

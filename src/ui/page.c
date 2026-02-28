#include "../../third_party/lvgl/lvgl.h"
#include "components/statusbar.h"
#include <stdio.h>
#include "page.h"
#include "ui_cfg.h"
#include <stdlib.h>


ui_page_t *ui_page_create(lv_obj_t *parent)
{
    ui_page_t *page = (ui_page_t *)malloc(sizeof(ui_page_t));
    if(!page)
        return NULL;
    page->container = lv_obj_create(parent);
    return page;
}

int ui_page_init(ui_page_t *page)
{
    if(!page)
        return UI_RET_ERR_INVALID_PARAM;
    
    return UI_RET_OK;
}

lv_obj_t *ui_page_get_container(ui_page_t *page)
{
    if(!page)
    {
        return NULL;
    }
    return page->container;
}

int ui_page_destroy(ui_page_t *page)
{
    if(!page)
        return UI_RET_ERR_INVALID_PARAM;
    free(page);
    return UI_RET_OK;
}
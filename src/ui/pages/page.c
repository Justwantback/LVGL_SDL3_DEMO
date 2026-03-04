#include "page.h"
#include "../ui_cfg.h"
#include <stdlib.h>
#include <string.h>

ui_page_t* global_ui_pages[UI_PAGE_ID_MAX] = {0};

ui_page_t *ui_page_create(lv_obj_t *parent, size_t page_size)
{
    if (parent == NULL || page_size < sizeof(ui_page_t)) {
        return NULL;
    }

    ui_page_t *page = (ui_page_t *)malloc(page_size);
    if (page == NULL) {
        return NULL;
    }
    memset(page, 0, page_size);

    page->container = lv_obj_create(parent);
    if (page->container == NULL) {
        free(page);
        return NULL;
    }
    // default invisible
    lv_obj_add_flag(page->container, LV_OBJ_FLAG_HIDDEN);

    return page;
}

int ui_page_bind_ops(ui_page_t *page, int page_id, const ui_page_ops_t *ops)
{
    if (page == NULL || ops == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    page->page_id = page_id;
    page->ops = ops;
    return UI_RET_OK;
}

int ui_page_init(ui_page_t *page, const void *init_data)
{
    if (page == NULL || page->ops == NULL || page->ops->init == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    // after init , set visible
    lv_obj_clear_flag(page->container, LV_OBJ_FLAG_HIDDEN);
    return page->ops->init(page, init_data);
}

int ui_page_update(ui_page_t *page, const void *update_data)
{
    if (page == NULL || page->ops == NULL || page->ops->update == NULL || update_data == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return page->ops->update(page, update_data);
}

int ui_page_deinit(ui_page_t *page)
{
    if (page == NULL || page->ops == NULL || page->ops->deinit == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    // before deinit , set invisible
    lv_obj_add_flag(page->container, LV_OBJ_FLAG_HIDDEN);
    return page->ops->deinit(page);
}

int ui_page_on_disp_event(ui_page_t *page, const void *param)
{
    if (page == NULL || page->ops == NULL || param == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    if (page->ops->on_disp_event != NULL) {
        return page->ops->on_disp_event(page, param);
    }
    if (page->ops->update != NULL) {
        return page->ops->update(page, param);
    }

    return UI_RET_ERR_INVALID_PARAM;
}

int ui_page_destroy(ui_page_t *page)
{
    if (page == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    if (page->ops != NULL && page->ops->destroy != NULL) {
        (void)page->ops->destroy(page);
    }

    if (page->container != NULL) {
        lv_obj_delete(page->container);
        page->container = NULL;
    }
    free(page);
    return UI_RET_OK;
}

lv_obj_t *ui_page_get_container(const ui_page_t *page)
{
    if (page == NULL) {
        return NULL;
    }
    return page->container;
}
#include "comps.h"
#include <stdio.h>
#include <stdlib.h>
#include "ui_cfg.h"

/* --- Component Base Implementation --- */

ui_component_t *ui_component_create(lv_obj_t *parent, int mem_size)
{
    ui_component_t *comp = (ui_component_t *)malloc(mem_size);
    if (!comp) return NULL;

    comp->container = lv_obj_create(parent);
    if (!comp->container) {
        free(comp);
        return NULL;
    }
    return comp;
}

int ui_component_init(ui_component_t *comp)
{
    int i = 0;
    if(!comp)
        return UI_RET_ERR_INVALID_PARAM;
    return UI_RET_OK;
}

void ui_component_delete(ui_component_t *comp)
{
    if (!comp) return;

    if (lv_obj_is_valid(comp->container)) {
        lv_obj_delete(comp->container);
    }
    
    free(comp);
}


void *ui_component_get_container(ui_component_t *comp)
{
    if(!comp)
        return NULL;
    return comp->container;
}


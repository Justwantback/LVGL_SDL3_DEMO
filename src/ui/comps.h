#ifndef __COMPS_H__
#define __COMPS_H__

#include "../../third_party/lvgl/lvgl.h"
#include <stdint.h>

/**********************
 *      TYPEDEFS
 **********************/

/* 组件容器，作为 Widget 的管理器 */
typedef struct {
    lv_obj_t *container;        /* 组件自身的 LVGL 容器 */
} ui_component_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * 创建一个基础 Component
 * @param parent 父对象
 * @return 组件句柄
 */
ui_component_t *ui_component_create(lv_obj_t *parent, int mem_size);

/**
 * 销毁组件及其所有注册的 Widget
 */
void ui_component_delete(ui_component_t *comp);

void *ui_component_get_container(ui_component_t *comp);

#endif /* __COMPS_H__ */

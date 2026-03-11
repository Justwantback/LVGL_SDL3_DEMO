# 新建页面参考模板

## 1. app_events.h 修改

在 `EVT_UI_DISP_AMOUNT_INPUT` / `EVT_UI_UPDATE_AMOUNT_INPUT` 之后、`EVT_UI_DISP_MAX` 之前添加：

```c
    EVT_UI_DISP_PAGE_NAME,           // 显示 PAGE_NAME 页面
    EVT_UI_UPDATE_PAGE_NAME,        // 更新 PAGE_NAME 页面
```

## 2. page.h 修改

在 `ui_page_id` 枚举中，在最后一个 `UI_PAGE_ID_xxx` 之后、`UI_PAGE_ID_MAX` 之前添加：

```c
    UI_PAGE_ID_PAGE_NAME = UI_PAGE_ID_START + N,  // N 为当前最大序号+1
```

## 3. page_name.h 模板

```c
#ifndef __UI_PAGE_PAGE_NAME_H__
#define __UI_PAGE_PAGE_NAME_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "page.h"
#include "comps.h"
#include "lvgl/lvgl.h"
#include "app_events.h"

typedef struct ui_page_name_page ui_page_name_page_t;

/* 更新时传入的参数 */
typedef struct ui_page_name_page_param {
    /* 预留：如 int value; const char *text; */
} ui_page_name_page_param_t;

/* 初始化时传入的数据 */
typedef struct ui_page_name_page_data {
    int bg_color;
    int bg_opa;
    /* 预留 */
} ui_page_name_page_data_t;

ui_page_name_page_t *ui_page_name_page_create(lv_obj_t *parent);
int ui_page_name_page_init(ui_page_name_page_t *page, const ui_page_name_page_data_t *data);
int ui_page_name_page_update(ui_page_name_page_t *page, const ui_page_name_page_param_t *param);
int ui_page_name_page_destroy(ui_page_name_page_t *page);
int ui_page_name_page_deinit(ui_page_name_page_t *page);
ui_page_name_page_data_t ui_page_name_page_get_default_data(void);

#ifdef __cplusplus
}
#endif

#endif
```

## 4. page_name.c 模板

```c
#include "page_name.h"
#include "../ui_cfg.h"
#include "page.h"
#include <stdlib.h>
#include <string.h>
#include "lvgl.h"

struct ui_page_name_page {
    ui_page_t page;
    /* 预留：子组件等 */
};

static int ui_page_name_page_init_impl(ui_page_t *base, const void *data);
static int ui_page_name_page_update_impl(ui_page_t *base, const void *update_data);
static int ui_page_name_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param);
static int ui_page_name_page_deinit_impl(ui_page_t *base);
static int ui_page_name_page_destroy_impl(ui_page_t *base);

static const ui_page_ops_t s_page_name_page_ops = {
    .init = ui_page_name_page_init_impl,
    .update = ui_page_name_page_update_impl,
    .on_disp_event = ui_page_name_page_on_disp_event_impl,
    .deinit = ui_page_name_page_deinit_impl,
    .destroy = ui_page_name_page_destroy_impl,
};

ui_page_name_page_data_t ui_page_name_page_get_default_data(void)
{
    ui_page_name_page_data_t data = {0};
    data.bg_color = 0xFFFFFF;
    data.bg_opa = (int)LV_OPA_COVER;
    return data;
}

ui_page_name_page_t *ui_page_name_page_create(lv_obj_t *parent)
{
    if (parent == NULL) return NULL;

    ui_page_name_page_t *page = (ui_page_name_page_t *)ui_page_create(parent, sizeof(ui_page_name_page_t));
    if (page == NULL) return NULL;

    (void)ui_page_bind_ops(&page->page, UI_PAGE_ID_PAGE_NAME, &s_page_name_page_ops);
    return page;
}

static int ui_page_name_page_init_impl(ui_page_t *base, const void *data)
{
    ui_page_name_page_t *page_name_page = (ui_page_name_page_t *)base;
    const ui_page_name_page_data_t *page_data = (const ui_page_name_page_data_t *)data;

    if (page_name_page == NULL || ui_page_get_container(&page_name_page->page) == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }

    (void)page_data;
    lv_obj_t *cont = ui_page_get_container(&page_name_page->page);
    lv_obj_set_size(cont, lv_pct(100), lv_pct(100));
    lv_obj_set_style_bg_color(cont, lv_color_hex(GLOBAL_BG_COLOR), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)GLOBAL_BG_OPA, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);

    /* 预留：创建子组件 */

    return UI_RET_OK;
}

static int ui_page_name_page_on_disp_event_impl(ui_page_t *base, const ui_disp_param_t *param)
{
    return ui_page_name_page_update_impl(base, (const void *)param);
}

static int ui_page_name_page_update_impl(ui_page_t *base, const void *update_data)
{
    ui_page_name_page_t *page_name_page = (ui_page_name_page_t *)base;
    const ui_page_name_page_param_t *param = (const ui_page_name_page_param_t *)update_data;

    if (page_name_page == NULL || param == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    (void)param;
    /* 预留：更新逻辑 */
    return UI_RET_OK;
}

static int ui_page_name_page_deinit_impl(ui_page_t *base)
{
    ui_page_name_page_t *page_name_page = (ui_page_name_page_t *)base;
    if (page_name_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    lv_obj_clean(ui_page_get_container(&page_name_page->page));
    return UI_RET_OK;
}

static int ui_page_name_page_destroy_impl(ui_page_t *base)
{
    ui_page_name_page_t *page_name_page = (ui_page_name_page_t *)base;
    if (page_name_page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return UI_RET_OK;
}

int ui_page_name_page_init(ui_page_name_page_t *page, const ui_page_name_page_data_t *data)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_init(&page->page, data);
}

int ui_page_name_page_update(ui_page_name_page_t *page, const ui_page_name_page_param_t *param)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_update(&page->page, param);
}

int ui_page_name_page_destroy(ui_page_name_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_destroy(&page->page);
}

int ui_page_name_page_deinit(ui_page_name_page_t *page)
{
    if (page == NULL) return UI_RET_ERR_INVALID_PARAM;
    return ui_page_deinit(&page->page);
}
```

## 5. ui_launcher.c 修改

### 5.1 添加 include

```c
#include "pages/page_name.h"
```

### 5.2 在 state_init 中 SMEV_SUB

在 `SMEV_SUB(&launcher->sm, EVT_UI_UPDATE_AMOUNT_INPUT);` 之后添加：

```c
        SMEV_SUB(&launcher->sm, EVT_UI_DISP_PAGE_NAME);
        SMEV_SUB(&launcher->sm, EVT_UI_UPDATE_PAGE_NAME);
```

### 5.3 在 state_page_disp_handler 的 switch 中添加 case

```c
    case EVT_UI_DISP_PAGE_NAME: {
        ui_page_name_page_data_t page_data = ui_page_name_page_get_default_data();
        ui_launcher_switch_main_screen_page(launcher, UI_PAGE_ID_PAGE_NAME, &page_data);
        if (e->data != NULL) {
            ui_launcher_update_page(launcher, UI_PAGE_ID_PAGE_NAME, e->data);
        }
        return SMEV_RET_HANDLED;
    }
    case EVT_UI_UPDATE_PAGE_NAME:
        ui_launcher_update_page(launcher, UI_PAGE_ID_PAGE_NAME, e->data);
        return SMEV_RET_HANDLED;
```

若为**副屏**：用 `ui_launcher_switch_sub_screen_page` 替换 `ui_launcher_switch_main_screen_page`。

### 5.4 在 ui_launcher_init_pages 中注册

主屏页面（在 `main_scr` 分支内）：

```c
        tmp = ui_page_name_page_create(launcher->main_scr);
        if (tmp != NULL) {
            global_ui_pages[UI_PAGE_ID_PAGE_NAME] = tmp;
        }
```

副屏页面（在 `sub_scr` 分支内）：

```c
        tmp = ui_page_name_page_create(launcher->sub_scr);
        if (tmp != NULL) {
            global_ui_pages[UI_PAGE_ID_PAGE_NAME] = tmp;
        }
```

## 6. Logic 层触发示例

```c
ui_page_name_page_data_t data = ui_page_name_page_get_default_data();
smev_pub_to(ui_actor, EVT_UI_DISP_PAGE_NAME, &data, sizeof(data));

// 或仅更新
ui_page_name_page_param_t param = {0};
smev_pub_to(ui_actor, EVT_UI_UPDATE_PAGE_NAME, &param, sizeof(param));
```

## 7. 替换规则

将 `page_name` / `PAGE_NAME` 替换为实际页面名（如 `settings`、`SETTINGS`）：
- 文件名：`page_name.h` → `settings.h`
- 类型名：`ui_page_name_page_t` → `ui_settings_page_t`
- 事件名：`EVT_UI_DISP_PAGE_NAME` → `EVT_UI_DISP_SETTINGS`
- ID：`UI_PAGE_ID_PAGE_NAME` → `UI_PAGE_ID_SETTINGS`

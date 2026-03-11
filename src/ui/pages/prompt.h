#ifndef __UI_PAGE_PROMPT_H__
#define __UI_PAGE_PROMPT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "page.h"
#include "comps.h"
#include "lvgl/lvgl.h"
#include "app_events.h"

typedef struct ui_prompt_page ui_prompt_page_t;

/** 图标枚举，映射到 res/prompt/ 下的本地资源图 (见 ui_cfg.h UI_RES_IMG_PROMPT_*) */
typedef enum ui_prompt_icon {
    UI_PROMPT_ICON_SUCCESS = 0,
    UI_PROMPT_ICON_ERROR,
    UI_PROMPT_ICON_PROCESS,
    UI_PROMPT_ICON_MAX,
} ui_prompt_icon_t;

typedef struct ui_prompt_page_param {
    ui_prompt_icon_t icon;   /**< 图标枚举，映射到本地资源图 */
    const char *text;       /**< 图标下的文字 */
} ui_prompt_page_param_t;

typedef struct ui_prompt_page_data {
    int bg_color;
    int bg_opa;
    ui_prompt_icon_t default_icon;  /**< 初始图标 */
    const char *default_text;       /**< 初始文字 */
} ui_prompt_page_data_t;

ui_prompt_page_t *ui_prompt_page_create(lv_obj_t *parent);
int ui_prompt_page_init(ui_prompt_page_t *page, const ui_prompt_page_data_t *data);
int ui_prompt_page_update(ui_prompt_page_t *page, const ui_prompt_page_param_t *param);
int ui_prompt_page_destroy(ui_prompt_page_t *page);
int ui_prompt_page_deinit(ui_prompt_page_t *page);
ui_prompt_page_data_t ui_prompt_page_get_default_data(void);

#ifdef __cplusplus
}
#endif

#endif

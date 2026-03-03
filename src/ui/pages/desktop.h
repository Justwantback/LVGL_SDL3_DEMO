#ifndef __UI_PAGE_DESKTOP_H__
#define __UI_PAGE_DESKTOP_H__


#ifdef __cplusplus
extern "C" {
#endif
#include "page.h"
#include "comps.h"
#include "lvgl/lvgl.h"
#include "app_events.h"

typedef struct ui_desktop_page ui_desktop_page_t;

typedef struct ui_desktop_page_param{
    char time_text[16];
    int counter;
    int logic_tick;
}ui_desktop_page_param_t;

typedef struct ui_desktop_page_data{
    int bg_color;
    int bg_opa;
    int time_text_color;
    int time_text_size;
    int date_text_color;
    int date_text_size;
    unsigned char bg_img_path[128];
} ui_desktop_page_data_t;

ui_desktop_page_t *ui_desktop_page_create(lv_obj_t *parent);
int ui_desktop_page_init(ui_desktop_page_t *desktop_page, const ui_desktop_page_data_t *data);
int ui_desktop_page_update(ui_desktop_page_t *desktop_page, const ui_desktop_page_param_t *param);
int ui_desktop_page_destroy(ui_desktop_page_t *desktop_page);
int ui_desktop_page_deinit(ui_desktop_page_t *desktop_page);
ui_desktop_page_data_t ui_desktop_page_get_default_data(void);







#ifdef __cplusplus
}
#endif

#endif

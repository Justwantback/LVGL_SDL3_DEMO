#ifndef __UI_PAGE_AMOUNT_INPUT_H__
#define __UI_PAGE_AMOUNT_INPUT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "page.h"
#include "comps.h"
#include "lvgl/lvgl.h"
#include "app_events.h"

#define UI_AMOUNT_INPUT_PAGE_INPUT_BOX_TEXT_FONT           (&lv_font_montserrat_48)

typedef struct ui_amount_input_page ui_amount_input_page_t;

typedef struct ui_amount_input_page_param {
    


} ui_amount_input_page_param_t;

typedef struct ui_amount_input_page_data {
    int bg_color;
    int bg_opa;
    const lv_font_t *input_box_text_font;
    unsigned char init_amount[16];
    unsigned char bg_img_path[128];
} ui_amount_input_page_data_t;

ui_amount_input_page_t *ui_amount_input_page_create(lv_obj_t *parent);
int ui_amount_input_page_init(ui_amount_input_page_t *page, const ui_amount_input_page_data_t *data);
int ui_amount_input_page_update(ui_amount_input_page_t *page, const ui_amount_input_page_param_t *param);
int ui_amount_input_page_destroy(ui_amount_input_page_t *page);
int ui_amount_input_page_deinit(ui_amount_input_page_t *page);
ui_amount_input_page_data_t ui_amount_input_page_get_default_data(void);

#ifdef __cplusplus
}
#endif

#endif

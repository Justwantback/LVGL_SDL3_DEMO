#include "input_box.h"
#include "ui_cfg.h"
#include "lvgl.h"
#include <stdlib.h>
#include <string.h>
#include "input_runner_num.h"
#include "input_runner_num_char.h"
#include "input_runner_ip.h"
#include "stdbool.h"
#include "../../../../include/app_events.h"

int input_box_text_is_greater_than_min_len(lv_obj_t *textarea, int min_len)
{
    if (!textarea || min_len <= 0)
    {
        return 1;
    }
    const char *text = lv_textarea_get_text(textarea);
    if (strlen(text) < min_len)
    {
        printf("Input text length is below minimum required length: %d", min_len);
        return 0;
    }
    return 1;
}

int input_box_text_is_less_than_max_len(lv_obj_t *textarea, int max_len)
{
    if (!textarea || max_len <=0)
    {
        return true;
    }
    const char *text = lv_textarea_get_text(textarea);
    if (strlen(text) >= max_len)
    {
        printf("Input text length exceeds maximum allowed length: %d", max_len);
        return false;
    }
    return true;
}

int input_box_input_check(ui_input_box_t *input_box, int key)
{
    if(input_box->data.input_type == INPUT_TYPE_IP)
    {
        return true;
    }
    printf("input_box_input_check, input_type: %d, max_len = %d", input_box->data.input_type, input_box->data.max_len);
    return input_box_text_is_less_than_max_len(input_box->textarea, input_box->data.max_len);
}

int input_box_output_check(ui_input_box_t *input_box)
{
    if(input_box->runner_output_check)
    {
        return input_box->runner_output_check(input_box);
    }
    printf("input_box_output_check, input_type: %d, min_len = %d", input_box->data.input_type, input_box->data.min_len);
    return input_box_text_is_greater_than_min_len(input_box->textarea, input_box->data.min_len);
}

static void on_input_box_delete(lv_event_t *e)
{
    ui_input_box_t *input_box = (ui_input_box_t *)lv_event_get_user_data(e);
    if (input_box != NULL) {
        input_box->textarea = NULL;
        free(input_box);
    }
}

static void on_input_box_key_event(lv_event_t *e)
{
    int publish_event = 0;
    int pub_ev_type = 0;
    ui_input_box_t *input_box = (ui_input_box_t *)lv_event_get_user_data(e);
    if (input_box != NULL) {
        lv_event_code_t code = lv_event_get_code(e);
        uint16_t key = (uint16_t)lv_event_get_key(e);

        // 对关心的按键输入使用runner处理
        //input_box_print_input_ctx(input_box, key);
        if(input_box->runner_callback && input_box->runner_key_accepter && input_box->runner_input_check
           && input_box->runner_key_accepter(key) && input_box->runner_input_check(input_box, key))
        {
            input_box->runner_callback(input_box, key);
            key = -1; // 处理过的按键不再继续处理
        }

        //其它通用事件
        switch(key)
        {
            case ROS_KEY_ENTER:
                if (!input_box_output_check(input_box)){
                    break;
                }
                publish_event = true;
                pub_ev_type = EVT_PUB_ENTER;
                break;
            case ROS_KEY_ESC:
                publish_event = true;
                pub_ev_type = EVT_PUB_CANCEL;
                break;
            case ROS_KEY_CLEAR:
                lv_textarea_delete_char(input_box->textarea);
                break;
        }
        if(publish_event)
        {

        }
    }
}

ui_input_box_t *ui_input_box_create(lv_obj_t *parent)
{
    if (parent == NULL) return NULL;

    ui_input_box_t *input_box = (ui_input_box_t *)ui_component_create(parent, sizeof(ui_input_box_t));
    if (input_box == NULL) return NULL;

    input_box->textarea = NULL;
    memset(&input_box->data, 0, sizeof(input_box->data));
    lv_obj_add_event_cb(ui_component_get_container((ui_component_t *)input_box), on_input_box_key_event, LV_EVENT_KEY, input_box);
    return input_box;
}

ui_input_box_data_t ui_input_box_get_default_data(void)
{
    ui_input_box_data_t data = {0};
    data.height = UI_PRESET_INPUT_BOX_HEIGHT;
    data.width = 0;
    data.bg_color = UI_PRESET_INPUT_BOX_BG_COLOR;
    data.bg_opa = UI_PRESET_INPUT_BOX_BG_OPA;
    data.radius = 12;
    data.text_color = UI_PRESET_INPUT_BOX_TEXT_COLOR;
    data.text_font = NULL;
    data.input_type = UI_PRESET_INPUT_BOX_INPUT_TYPE;
    data.max_len = UI_PRESET_INPUT_BOX_TEXT_MAX_LEN;
    data.min_len = UI_PRESET_INPUT_BOX_TEXT_MIN_LEN;
    strncpy(data.placeholder, UI_PRESET_INPUT_BOX_TEXT_PLACEHOLDER, sizeof(data.placeholder) - 1);
    return data;
}

int ui_input_box_init(ui_input_box_t *input_box, const ui_input_box_data_t *data)
{
    if (input_box == NULL) return UI_RET_ERR_INVALID_PARAM;

    if (data != NULL) {
        input_box->data = *data;
    } else {
        input_box->data = ui_input_box_get_default_data();
    }

    lv_obj_t *cont = ui_component_get_container((ui_component_t *)input_box);
    lv_obj_set_height(cont, input_box->data.height);
    if (input_box->data.width > 0) {
        lv_obj_set_width(cont, input_box->data.width);
    } else {
        lv_obj_set_width(cont, lv_pct(100));
    }
    if(input_box->data.width_content == 1) {
        lv_obj_set_width(cont, LV_SIZE_CONTENT);
    }
    lv_obj_set_style_bg_color(cont, lv_color_hex(input_box->data.bg_color), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)input_box->data.bg_opa, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_set_style_pad_all(cont, 0, 0);
    lv_obj_set_style_radius(cont, input_box->data.radius, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);


    if (input_box->textarea != NULL && lv_obj_is_valid(input_box->textarea)) {
        lv_obj_delete(input_box->textarea);
    }
    input_box->textarea = lv_textarea_create(cont);
    lv_obj_t *ta = input_box->textarea;
    lv_textarea_set_max_length(ta, input_box->data.max_len);
    lv_textarea_set_placeholder_text(ta, input_box->data.placeholder);
    lv_textarea_set_text(ta, input_box->data.placeholder[0] ? input_box->data.placeholder : "");
    lv_obj_set_style_text_color(ta, lv_color_hex(input_box->data.text_color), 0);
    lv_obj_set_style_text_font(ta, input_box->data.text_font ? input_box->data.text_font : LV_FONT_DEFAULT, 0);
    lv_textarea_set_one_line(ta, true);
    /* width_content 时：textarea 宽度用 LV_SIZE_CONTENT 随文本扩展，避免 label 超出可见区导致异常水平滚动 */
    /* 否则：填满容器 */
    if (input_box->data.width_content == 1) {
        lv_obj_set_width(ta, LV_SIZE_CONTENT);
        lv_obj_set_height(ta, lv_pct(100));
    } else {
        lv_obj_set_size(ta, lv_pct(100), lv_pct(100));
    }
    lv_obj_set_style_bg_opa(ta, LV_OPA_TRANSP, 0);
    lv_obj_set_style_pad_all(ta, 0, 0);
    lv_obj_set_style_border_width(ta, 0, 0);
    lv_obj_set_style_text_align(lv_textarea_get_label(ta), LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(ta);

    /* 关闭 textarea 的滚动，避免异常垂直/水平滚动 */
    lv_obj_remove_flag(ta, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollbar_mode(ta, LV_SCROLLBAR_MODE_OFF);

    // Init input_box by input_type
    ui_input_box_init_by_type(input_box);

    return UI_RET_OK;
}

void ui_input_box_delete(ui_input_box_t *input_box)
{
    if (input_box == NULL) return;
    lv_obj_t *cont = ui_component_get_container((ui_component_t *)input_box);
    if (lv_obj_is_valid(cont)) {
        lv_obj_delete(cont);
        /* on_input_box_delete 回调会 free input_box */
    } else {
        free(input_box);
    }
}

int ui_input_box_set_text(ui_input_box_t *input_box, const char *text)
{
    if (input_box == NULL || input_box->textarea == NULL) return UI_RET_ERR_INVALID_PARAM;
    lv_textarea_set_text(input_box->textarea, text != NULL ? text : "");
    return UI_RET_OK;
}

const char *ui_input_box_get_text(ui_input_box_t *input_box)
{
    if (input_box == NULL || input_box->textarea == NULL) return "";
    return lv_textarea_get_text(input_box->textarea);
}

int ui_input_box_clear(ui_input_box_t *input_box)
{
    return ui_input_box_set_text(input_box, "");
}

int ui_input_box_init_by_type(ui_input_box_t *input_box)
{
    int ret = 0;
    input_box->output_src = NULL;
    input_box->runner_output_check = NULL;
    input_box->runner_input_check = NULL;
    switch (input_box->data.input_type)
    {
        case INPUT_TYPE_NUM:
            ret = input_runner_num_init(input_box);
            input_box->runner_callback = input_runner_num;
            input_box->runner_key_accepter = input_runner_num_key_accepter;
            input_box->runner_input_check = input_box_input_check;
            break;

        case INPUT_TYPE_NUMCHAR:
            ret = input_runner_numchar_init(input_box, 1000); // 1000ms timer period
            input_box->runner_callback = input_runner_numchar;
            input_box->runner_key_accepter = input_runner_numchar_key_accepter;
            input_box->runner_input_check = input_runner_numchar_input_check;
            break;
        case INPUT_TYPE_IP:
            ret = input_runner_ip_init(input_box);
            input_box->runner_callback = input_runner_ip;
            input_box->runner_key_accepter = input_runner_ip_key_accepter;
            input_box->runner_input_check = input_box_input_check;
            input_box->runner_output_check = input_runner_ip_output_check;
            input_box->output_src = input_box->ip_ctx.ip_str; // 设置输出源为上下文的IP字符串
            break;
        default:
            return 0;
    }
    return ret;
}





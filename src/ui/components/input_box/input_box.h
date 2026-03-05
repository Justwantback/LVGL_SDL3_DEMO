#ifndef __UI_COMPONENT_INPUT_BOX_H__
#define __UI_COMPONENT_INPUT_BOX_H__

#include "../comps.h"
#include "lvgl.h"
#include "ui_cfg.h"

typedef enum {
    INPUT_TYPE_NUMCHAR = 0,
    INPUT_TYPE_NUM = 1,
    INPUT_TYPE_IP = 2,
    INPUT_TYPE_MAX,
} ui_input_type_t;

#if defined(_WIN32)
#define ROS_KEY_RESERVED		0x00
#define ROS_KEY_CANCEL 			0x03
#define ROS_KEY_BACKSPACE		0x08
#define ROS_KEY_CLEAR			0x0C
#define ROS_KEY_ENTER			0x0D
#define ROS_KEY_CAPS_LOCK		0x14
#define ROS_KEY_ALPHA			ROS_KEY_CAPS_LOCK
#define ROS_KEY_ESC				0x1B

#define ROS_KEY_END				0x23
#define ROS_KEY_HOME			0x24
#define ROS_KEY_LEFT			0x25
#define ROS_KEY_UP				0x26
#define ROS_KEY_RIGHT			0x27
#define ROS_KEY_DOWN			0x28
#define ROS_KEY_DELETE			0x2E

#define ROS_KEY_0				0x30
#define ROS_KEY_1				0x31
#define ROS_KEY_2				0x32
#define ROS_KEY_3				0x33
#define ROS_KEY_4				0x34
#define ROS_KEY_5				0x35
#define ROS_KEY_6				0x36
#define ROS_KEY_7				0x37
#define ROS_KEY_8				0x38
#define ROS_KEY_9				0x39


#define ROS_KEY_FUNC			0x5B /* windows meta key */
#define ROS_KEY_MENU			0x5D /* Contex Menu */

#define ROS_KEY_00				0xE4
#define ROS_KEY_POWER			0xE9 	/* System Power Down */
#define ROS_KEY_ASTERISK		0xAA
#define ROS_KEY_PLUS			0xAB
#define ROS_KEY_PERIOD			0xBE

#endif

/* 预设 */
#define UI_PRESET_INPUT_BOX_HEIGHT              48
#define UI_PRESET_INPUT_BOX_BG_COLOR            0xFFFFFF
#define UI_PRESET_INPUT_BOX_BG_OPA              255
#define UI_PRESET_INPUT_BOX_TEXT_COLOR          0x000000
#define UI_PRESET_INPUT_BOX_TEXT_SIZE           24
#define UI_PRESET_INPUT_BOX_TEXT_MAX_LEN        32
#define UI_PRESET_INPUT_BOX_TEXT_PLACEHOLDER    "0.00"
#define UI_PRESET_INPUT_BOX_INPUT_TYPE          INPUT_TYPE_NUMCHAR
#define UI_PRESET_INPUT_BOX_BORDER_WIDTH        1
#define UI_PRESET_INPUT_BOX_TEXT_MIN_LEN        0

typedef struct ui_input_box ui_input_box_t;

typedef void (*input_runner_callback_t)(ui_input_box_t *input_box, int key);
typedef int (*input_runner_key_accepter_t)(int key);
typedef int (*input_runner_output_check_t)(ui_input_box_t *input_box);
typedef int (*input_runner_input_check_t)(ui_input_box_t *input_box, int key);

typedef struct {
    int  height;
    int  width;
    int  bg_color;
    int  bg_opa;
    int  text_color;
    int  text_size;
    int  max_len;
    int  min_len;
    int  width_content;
    char placeholder[32];
    ui_input_type_t input_type;
    
} ui_input_box_data_t;

typedef struct input_ctx_numchar
{
    int last_key;
    int need_update_last_key;
    int num_key_offset;

    lv_timer_t *input_timer;
} input_ctx_numchar_t;

typedef struct input_ctx_ip {
    unsigned char ip_part[4][4 + 1]; // 每个IP段的字符串
    int ip_part_index;               // 当前输入的IP段索引
    unsigned char ip_str[16 + 1];    // 完整的IP字符串
} input_ctx_ip_t;

struct ui_input_box{
    ui_component_t component;
    lv_obj_t      *textarea;
    const char *output_src;  
    ui_input_box_data_t data;
    input_ctx_numchar_t numchar_ctx;
    input_ctx_ip_t ip_ctx;
    input_runner_callback_t runner_callback;
    input_runner_key_accepter_t runner_key_accepter;
    input_runner_output_check_t runner_output_check;
    input_runner_input_check_t runner_input_check;
} ;

/**
 * 创建输入框组件
 */
ui_input_box_t *ui_input_box_create(lv_obj_t *parent);

/**
 * 初始化输入框
 */
int ui_input_box_init(ui_input_box_t *input_box, const ui_input_box_data_t *data);

/**
 * 销毁输入框
 */
void ui_input_box_delete(ui_input_box_t *input_box);

/**
 * 获取默认配置
 */
ui_input_box_data_t ui_input_box_get_default_data(void);

/**
 * 设置文本
 */
int ui_input_box_set_text(ui_input_box_t *input_box, const char *text);

/**
 * 获取文本
 */
const char *ui_input_box_get_text(ui_input_box_t *input_box);


/**
 * 清空文本
 */
int ui_input_box_clear(ui_input_box_t *input_box);

#endif /* __UI_COMPONENT_INPUT_BOX_H__ */

/*		
 * ===========================================================================================
 * = COPYRIGHT		          
 *          PAX Computer Technology(Shenzhen) CO., LTD PROPRIETARY INFORMATION		
 *   This software is supplied under the terms of a license agreement or nondisclosure 	
 *   agreement with PAX Computer Technology(Shenzhen) CO., LTD and may not be copied or 
 *   disclosed except in accordance with the terms in that agreement.   		
 *     Copyright (C) YYYY-? PAX Computer Technology(Shenzhen) CO., LTD All rights reserved.
 * Description: // Detail description about the function of this module,		
 *             // interfaces with the other modules, and dependencies. 		
 * Revision History:		
 * Date	                 Author	                Action
 * 20250610  	         ZhongYu           		Create
 * ===========================================================================================
 */

 #include "input_box.h"
 #include "lvgl.h"
 
 
 #ifdef RUN_CPL
 #include <runthos/devio/dev_input.h>
 #endif


typedef struct num_keyboard_ref{
    int key_id; // 键盘键值
    char *words;
} num_keyboard_ref_t;


static num_keyboard_ref_t num_keyboard_ref[] = {
    {ROS_KEY_1, "1QZqz"},
    {ROS_KEY_2, "2ABCabc"},
    {ROS_KEY_3, "3DEFdef"},
    {ROS_KEY_4, "4GHIghi"},
    {ROS_KEY_5, "5JKLjkl"},
    {ROS_KEY_6, "6MNOmno"},
    {ROS_KEY_7, "7PRSprs"},
    {ROS_KEY_8, "8TUVtuv"},
    {ROS_KEY_9, "9WXYwxy"},
    {ROS_KEY_0, "0,*#: ~`!@$%^&-+=(){}[]<>_|\\;\"\'?/"},
    {ROS_KEY_PERIOD, "."},
};

static num_keyboard_ref_t num_ket_board_char_only_ref[] = {
    {ROS_KEY_1, "QZqz"},
    {ROS_KEY_2, "ABCabc"},
    {ROS_KEY_3, "DEFdef"},
    {ROS_KEY_4, "GHIghi"},
    {ROS_KEY_5, "JKLjkl"},
    {ROS_KEY_6, "MNOmno"},
    {ROS_KEY_7, "PRSprs"},
    {ROS_KEY_8, "TUVtuv"},
    {ROS_KEY_9, "WXYwxy"},
    {ROS_KEY_0, ",*#: ~`!@$%^&-+=(){}[]<>_|\\;\"\'?/"},
    {ROS_KEY_PERIOD, "."},
};

char num_keyboard_get_char(int key_id, int index)
{
    if (index < 0 || key_id < 0)
    {
        return '\0';
    }
    for (int i = 0; i < sizeof(num_keyboard_ref) / sizeof(num_keyboard_ref_t); i++)
    {
        if (num_keyboard_ref[i].key_id == key_id)
        {
            index = index % strlen(num_keyboard_ref[i].words); // 确保索引在范围内
            return num_keyboard_ref[i].words[index];
        }
    }
    return '\0';
}

int input_runner_numchar_update_last_char(lv_obj_t *textarea, int key_id, int index)
{
    lv_textarea_delete_char(textarea);
    char ch = num_keyboard_get_char(key_id, index);
    if (ch != '\0')
    {
        lv_textarea_add_char(textarea, ch);
    }
    return 0;
}

int input_runner_numchar_add_last_char(lv_obj_t *textarea, int key_id, int index)
{
    char ch = num_keyboard_get_char(key_id, index);
    if (ch != '\0')
    {
        lv_textarea_add_char(textarea, ch);
    }
    return 0;
}

int input_runner_numchar_add_char(lv_obj_t *textarea, int key_id, int index, int update_last)
{
    if (update_last)
    {
        return input_runner_numchar_update_last_char(textarea, key_id, index);
    }
    else
    {
        return input_runner_numchar_add_last_char(textarea, key_id, index);
    }
}


void input_runner_numchar_timer_cb(lv_timer_t *timer)
{
    input_ctx_numchar_t *ctx = (input_ctx_numchar_t *)lv_timer_get_user_data(timer);
    
    printf("input_runner_numchar_timer_cb attached...");

    ctx->last_key = -1;            // 重置last_key
    ctx->num_key_offset = 0;       // 重置偏移
    ctx->need_update_last_key = 0; // 重置标志
}

int input_runner_numchar_init(ui_input_box_t *input_box, int timer_period)
{
    input_ctx_numchar_t *ctx = &input_box->numchar_ctx;

    ctx->last_key = -1;            // 初始化last_key
    ctx->num_key_offset = 0;       // 初始化偏移
    ctx->need_update_last_key = 0; // 初始化标志

    // 创建定时器,用于重置上下文
    ctx->input_timer = lv_timer_create(input_runner_numchar_timer_cb, timer_period, ctx);

    return 0;
}

int input_runner_numchar_cursor_move(ui_input_box_t *input_box, int key)
{   
    if(!input_box || key != ROS_KEY_UP && key != ROS_KEY_DOWN)
    {
        return -1;
    }
    lv_textarea_set_cursor_pos(input_box->textarea, lv_textarea_get_cursor_pos(input_box->textarea) + (key == ROS_KEY_UP ? 1 : -1));
    return 0;
}

int input_runner_numchar_deinit(ui_input_box_t *input_box)
{
    input_ctx_numchar_t *ctx = &input_box->numchar_ctx;

    if (ctx->input_timer)
    {
        lv_timer_del(ctx->input_timer);
        ctx->input_timer = NULL;
    }

    ctx->last_key = -1;            // 重置last_key
    ctx->num_key_offset = 0;       // 重置偏移
    ctx->need_update_last_key = 0; // 重置标志

    return 0;
}

int input_runner_numchar_key_accepter(int key)
{
//    if (key >= ROS_KEY_0 && key <= ROS_KEY_9 || (key == ROS_KEY_UP || key == ROS_KEY_DOWN || key == ROS_KEY_PERIOD))
//    {
//        return 1;
//    }
	if ((key >= ROS_KEY_0 && key <= ROS_KEY_9) || (key == ROS_KEY_PERIOD))
    {
        return 1;
    }
	return 0;
}


int input_runner_numchar_input_check(ui_input_box_t *input_box, int key)
{
    if(!input_box )
    {
        return 1;
    }
    input_ctx_numchar_t *ctx = &input_box->numchar_ctx;
    if(input_box->data.max_len == strlen( lv_textarea_get_text(input_box->textarea)) && ctx->need_update_last_key == 0)
    {
        return 0;
    }
    return 1;
}

void input_runner_numchar(ui_input_box_t *input_box, int key)
{

    input_ctx_numchar_t *ctx = &input_box->numchar_ctx;

    if(ctx->last_key != key)
    {
        ctx->last_key = key;
        ctx->num_key_offset = 0;
        ctx->need_update_last_key = 0;
        input_runner_numchar_add_char(input_box->textarea, key, ctx->num_key_offset, ctx->need_update_last_key);
        ctx->need_update_last_key = 1;
    }
    else
    {
        ctx->num_key_offset++;  
        input_runner_numchar_add_char(input_box->textarea, key, ctx->num_key_offset, ctx->need_update_last_key);
    }
    //重置定时器,等待一个周期后重置上下文
    lv_timer_reset(ctx->input_timer);
    ctx->need_update_last_key = 1;
}







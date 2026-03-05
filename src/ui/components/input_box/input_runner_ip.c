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
 #include <ctype.h>
 #include <stdlib.h>
 #include <string.h>
 

 #ifdef RUN_CPL
 #include <runthos/devio/dev_input.h>
 #endif


int is_valid_ip_part(const char *part) {
    // 检查是否为空或超过3位
    if (part == NULL || *part == '\0' || strlen(part) > 3)
        return 0;
    // 检查是否全是数字
    for (const char *p = part; *p; p++) {
        if (!isdigit((unsigned char)*p))
            return 0;
    }
    // 转换为整数检查范围
    int num = atoi(part);
    return (num >= 0 && num <= 255);
}

void input_runner_ip_parse_ip(const char *ip_str, input_ctx_ip_t *ctx) {
    if (!ip_str || !ctx) return;

    char ip_copy[32];
    strncpy(ip_copy, ip_str, sizeof(ip_copy) - 1);
    ip_copy[sizeof(ip_copy) - 1] = '\0';

    char *token = strtok(ip_copy, ".");
    int i = 0, valid = 1;

    while (token && i < 4) {
        if (!is_valid_ip_part(token)) { valid = 0; break; }
        strncpy((char *)ctx->ip_part[i], token, sizeof(ctx->ip_part[i]) - 1);
        ctx->ip_part[i][sizeof(ctx->ip_part[i]) - 1] = '\0';
        token = strtok(NULL, ".");
        i++;
    }

    if (i != 4 || token != NULL) valid = 0;

    if (!valid) {
        for (int j = 0; j < 4; j++) strcpy((char *)ctx->ip_part[j], "0");
    }

    ctx->ip_part_index = 3; // 最后段的下标
}

int input_runner_ip_init(ui_input_box_t *input_box)
{
    input_ctx_ip_t *ctx = (input_ctx_ip_t *)&input_box->ip_ctx;
    // 使用input_box的字符串初始化ip_part
    const char *ip_text = lv_textarea_get_text(input_box->textarea);
    if(ip_text == NULL) {
        printf("Failed to get text from input box");
        return -1;
    }
    input_runner_ip_parse_ip(ip_text, ctx);
    // 移除重复的ip_part_index设置，parse_ip函数已经设置了
    input_runner_ip_format_print(input_box);

    // 改变input_box布局，取消边框，textarea文本居中显示
    lv_obj_set_style_border_width(input_box->textarea, 0, 0);
    lv_obj_set_style_text_align(input_box->textarea, LV_TEXT_ALIGN_CENTER, 0);


    return 0;
}

int input_runner_ip_key_accepter(int key)
{
    if (key >= ROS_KEY_0 && key <= ROS_KEY_9)
    {
        return 1;
    }
    else if(key == ROS_KEY_PERIOD || key == ROS_KEY_CLEAR)
    {
        return 1;
    }
    return 0;
}

int input_runner_ip_deinit(ui_input_box_t *input_box)
{

    return 0;
}

int input_runner_ip_part_to_prev_part(input_ctx_ip_t *ctx)
{
    if(ctx->ip_part_index <= 0)
    {
        printf("IP part index is already at the first part: %d", ctx->ip_part_index);
        return -1;
    }
    ctx->ip_part_index--;
    return 0;
}

int input_runner_ip_part_to_next_part(input_ctx_ip_t *ctx)
{
    if(ctx->ip_part_index >= 3)
    {
        printf("IP part index is already at the last part: %d", ctx->ip_part_index);
        return -1;
    }
    ctx->ip_part_index++;
    return 0;
}

int input_runner_ip_part_delete(input_ctx_ip_t *ctx)
{
    if(ctx->ip_part_index < 0 || ctx->ip_part_index > 3)
    {
        printf("IP part index out of range: %d", ctx->ip_part_index);
        return -1;
    }
    char *ip_part = (char *)ctx->ip_part[ctx->ip_part_index];
    int len = strlen(ip_part);

    if(len > 0)
    {
        ip_part[len - 1] = '\0'; // 删除最后一个字符
    }
    else
    {
        if(ctx->ip_part_index == 0)
        {
            printf("Cannot delete from the first part, already empty: %d", ctx->ip_part_index);
            return -1; // 已经是第一部分，不能删除
        }
        input_runner_ip_part_to_prev_part(ctx); // 如果当前部分已为空，移动到前一部分
        return input_runner_ip_part_delete(ctx); // 递归调用删除前一部分的最后一个字符
    }
    return 0;
}

int input_runner_ip_part_add_char(input_ctx_ip_t *ctx, int key)
{
    if(ctx->ip_part_index < 0 || ctx->ip_part_index > 3)
    {
        printf("IP part index out of range: %d", ctx->ip_part_index);
        return -1;
    }
    char *ip_part = (char *)ctx->ip_part[ctx->ip_part_index];
    int len = strlen(ip_part);

    if(len == 3)
    {
        if(ctx->ip_part_index == 3)
        {
            printf("IP part index is already at the last part: %d", ctx->ip_part_index);
            return -1; // 已经是最后一部分，不能再添加字符
        }
        if(input_runner_ip_part_to_next_part(ctx) != 0) {
            return -1; // 移动失败
        }
        ip_part = (char *)ctx->ip_part[ctx->ip_part_index]; // 更新指针
        return input_runner_ip_part_add_char(ctx, key); // 递归调用添加字符
    }

    switch(key)
    {
        case ROS_KEY_PERIOD:
            if(len > 0)
            {
                input_runner_ip_part_to_next_part(ctx); // 移动到下一部分
            }
            break;
        case ROS_KEY_0:
            if(len == 0)
            {
                ip_part[0] = '0';
                input_runner_ip_part_to_next_part(ctx); // 移动到下一部分
                break;
            }
            else if(ip_part[0] == '0' && len == 1)
            {
                // 如果当前部分只有一个字符且是0，直接跳过
                input_runner_ip_part_to_next_part(ctx); // 移动到下一部分
                break;
            }
        default:
            if(len < 3) // 确保不超过当前部分的最大长度
            {

                ip_part[len] = key - ROS_KEY_0 + '0'; // 将数字键转换为字符
                ip_part[len + 1] = '\0'; // 添加字符串结束符

                if(atoi(ip_part) > 255)
                {
                    printf("IP part exceeds 255: %s", ip_part);
                    ip_part[len] = '\0'; // 如果超过255，清空当前部分
                    return -1;
                }
            }
            break;
    }
    return 0;
}

int input_runner_ip_print_part(ui_input_box_t *input_box)
{
    input_ctx_ip_t *ctx = (input_ctx_ip_t *)&input_box->ip_ctx;
    printf("part[0] = %s", ctx->ip_part[0]);
    printf("part[1] = %s", ctx->ip_part[1]);
    printf("part[2] = %s", ctx->ip_part[2]); 
    printf("part[3] = %s", ctx->ip_part[3]);
    return 0;
}

int input_runner_ip_format_print(ui_input_box_t *input_box)
{
    unsigned char ip_str[16 + 1] = {0};
    input_ctx_ip_t *ctx = (input_ctx_ip_t *)&input_box->ip_ctx;
    memset(ctx->ip_str, 0, sizeof(ctx->ip_str));
    for(int i = 0; i < 4; i++)
    {
        int current_len = strlen((char *)ip_str);
        int remaining = sizeof(ip_str) - current_len - 1;
        if(remaining > 0) {
            snprintf((char *)ip_str + current_len, remaining, "%s%3s", 
                    i == 0 ? "" : ".", 
                    strlen((char *)ctx->ip_part[i]) > 0 ? (char *)ctx->ip_part[i] : " ");
        }
        
        current_len = strlen((char *)ctx->ip_str);
        remaining = sizeof(ctx->ip_str) - current_len - 1;
        if(remaining > 0) {
            snprintf((char *)ctx->ip_str + current_len, remaining, "%s%s", 
                    i == 0 ? "" : ".", 
                    strlen((char *)ctx->ip_part[i]) > 0 ? (char *)ctx->ip_part[i] : "0");
        }
    }
    lv_textarea_set_text(input_box->textarea, (const char *)ip_str);

    printf("Formatted IP: %s", ip_str);
    return 0;
}

int input_runner_ip_output_check(ui_input_box_t *input_box)
{
    input_ctx_ip_t *ctx = (input_ctx_ip_t *)&input_box->ip_ctx;
    // 确保每个IP段都有内容且不超过255
    for(int i = 0; i < 4; i++)
    {
        if(strlen((char *)ctx->ip_part[i]) == 0 || atoi((char *)ctx->ip_part[i]) > 255)
        {
            printf("Invalid IP part at index %d: %s", i, ctx->ip_part[i]);
            return 0; // 返回0表示检查失败
        }
    }
    return 1;
}

void input_runner_ip(ui_input_box_t *input_box, int key)
{
    input_ctx_ip_t *ctx = (input_ctx_ip_t *)&input_box->ip_ctx;
    if(ctx->ip_part_index < 0 || ctx->ip_part_index > 3)
    {
        printf("IP part index out of range: %d", ctx->ip_part_index);
        return;
    }

    if(key == ROS_KEY_CLEAR)
    {
        input_runner_ip_part_delete(ctx); // 删除当前部分的最后一个字符
    }
    else if(input_runner_ip_part_add_char(ctx, key) != 0)
    {
        printf("Failed to add character to IP part");
        return;
    }
    input_runner_ip_print_part(input_box);
    input_runner_ip_format_print(input_box); // 更新输入框显示的IP地址
}





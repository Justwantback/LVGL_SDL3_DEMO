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


int input_runner_num_init(ui_input_box_t *input_box)
{

    return 0;
}

int input_runner_num_key_accepter(int key)
{
    if (key >= ROS_KEY_0 && key <= ROS_KEY_9)
    {
        return 1;
    }
    else if(key == ROS_KEY_PERIOD)          // CS85 小数点键
    {
        return 1;
    }
    return 0;
}

int input_runner_num_deinit(ui_input_box_t *input_box)
{

    return 0;
}

void input_runner_num(ui_input_box_t *input_box, int key)
{
    lv_textarea_add_char(input_box->textarea, key - ROS_KEY_0 + '0');
}







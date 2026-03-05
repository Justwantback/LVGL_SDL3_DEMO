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

#ifndef __INPUT_RUNNER_NUM_H__
#define __INPUT_RUNNER_NUM_H__

#include "input_box.h"

int input_runner_num_init(ui_input_box_t *input_box);
int input_runner_num_deinit(ui_input_box_t *input_box);
void input_runner_num(ui_input_box_t *input_box, int key);
int input_runner_num_key_accepter(int key);

#endif /* __INPUT_RUNNER_NUM_H__ */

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

#ifndef __INPUT_RUNNER_NUMCHAR_H__
#define __INPUT_RUNNER_NUMCHAR_H__

#include "input_box.h"

int input_runner_numchar_init(ui_input_box_t *input_box, int timer_period);
int input_runner_numchar_deinit(ui_input_box_t *input_box);
int input_runner_numchar_key_accepter(int key);
void input_runner_numchar(ui_input_box_t *input_box, int key);
int input_runner_numchar_input_check(ui_input_box_t *input_box, int key);

#endif /* __INPUT_RUNNER_NUMCHAR_H__ */

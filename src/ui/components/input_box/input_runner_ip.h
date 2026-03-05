#ifndef __INPUT_RUNNER_IP_H_
#define __INPUT_RUNNER_IP_H_

#include "input_box.h"

int input_runner_ip_format_print(ui_input_box_t *input_box);

void input_runner_ip(ui_input_box_t *input_box, int key);

int input_runner_ip_key_accepter(int key);

int input_runner_ip_output_check(ui_input_box_t *input_box);

#endif

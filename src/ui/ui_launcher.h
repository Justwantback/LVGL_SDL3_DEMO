#ifndef __UI_LAUNCHER_H__
#define __UI_LAUNCHER_H__

#include "lvgl/lvgl.h"
#include "smev/smev.h"

#define UI_SCREEN_MAIN_WIDTH  320
#define UI_SCREEN_MAIN_HEIGHT 240
#define UI_SCREEN_SUB_WIDTH  160
#define UI_SCREEN_SUB_HEIGHT 128


#define UI_LAUNCHER_DISPLAY_SCR_COUNT   2


int ui_launcher_start(void);
smev_actor_t *ui_launcher_get_actor(void);


#endif
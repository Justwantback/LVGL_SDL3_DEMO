#include <stdbool.h>
#include <stdio.h>
#include "SDL3/SDL.h"
#include "lvgl/lvgl.h"
#include "sdl2lvgl/sdl2lvgl.h"
#include "ui/ui_launcher.h"
#include "logic/logic.h"








/* =========================================================
 * 主函数
 * ========================================================= */
int main(int argc, char *argv[])
{
    int ret = 0;
    lv_init();

    /* 1920x1080：主窗口中上偏右，副屏居主窗口右侧无间隔 */
    const sdl2lvgl_display_cfg_t displays[2] = {
        {
            .window_name = "MQ80_UI_Demo Main",
            .width = 320,
            .height = 240,
            .window_x = (1920 - 320) / 2 + 60,
            .window_y = 300,
            .buf_height = SDL2LVGL_DEFAULT_BUF_HEIGHT,
            .enable_pointer = true,
            .enable_keyboard = true,
            .always_on_top = true
        },
        {
            .window_name = "MQ80_UI_Demo Sub",
            .width =  160,
            .height = 128,
            .window_x = (1920 - 320) / 2 + 60 + 320 + 10,
            .window_y = 300,
            .buf_height = SDL2LVGL_DEFAULT_BUF_HEIGHT,
            .enable_pointer = true,
            .enable_keyboard = true,
            .always_on_top = true
        }
    };
    if (sdl2lvgl_init(displays, 2) != 0) return -1;

    ret = ui_launcher_start();
    printf("ui_launcher_start ret: %d\n", ret);
    logic_start();
    sdl2lvgl_loop();
    logic_stop();
    sdl2lvgl_shutdown();
    return 0;
}

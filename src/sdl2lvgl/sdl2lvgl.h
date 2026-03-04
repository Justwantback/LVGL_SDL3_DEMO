#ifndef __SDL2LVGL_H__
#define __SDL2LVGL_H__

#include "lvgl/lvgl.h"
#include "SDL3/SDL.h"
#include <stdint.h>
#include <stdbool.h>

/* 最多支持两块显示屏 */
#define SDL2LVGL_MAX_DISPLAYS 2
#define SDL2LVGL_DEFAULT_BUF_HEIGHT 40
#define SDL2LVGL_WINDOW_POS_AUTO (-1)

typedef struct sdl2lvgl_display_cfg {
    const char *window_name;
    int32_t width;
    int32_t height;
    int32_t window_x;
    int32_t window_y;
    uint16_t buf_height;
    bool enable_pointer;
    bool enable_keyboard;
    bool always_on_top;  /**< 窗口始终置顶，不被其它窗口遮挡 */
} sdl2lvgl_display_cfg_t;

typedef void (*sdl2lvgl_per_frame_cb_t)(void);

int sdl2lvgl_init(const sdl2lvgl_display_cfg_t *cfgs, uint8_t display_count);
void sdl2lvgl_set_per_frame_cb(sdl2lvgl_per_frame_cb_t cb);
void sdl2lvgl_loop(void);
void sdl2lvgl_stop(void);
void sdl2lvgl_shutdown(void);

lv_display_t *sdl2lvgl_get_display(uint8_t index);
uint8_t sdl2lvgl_get_display_count(void);

/* 兼容旧接口（单屏） */
int sdl_init(void);
void lv_port_disp_init(void);
void lv_port_input_init(void);
void sdl_handler_loop(void);

#endif

#include "sdl2lvgl.h"
#include "core/lv_group.h"

#define SDL2LVGL_BPP (LV_COLOR_FORMAT_GET_SIZE(LV_COLOR_FORMAT_ARGB8888))
#define KEYBOARD_BUFFER_SIZE 32

typedef struct sdl2lvgl_display_ctx {
    sdl2lvgl_display_cfg_t cfg;
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_WindowID window_id;

    lv_display_t *lv_disp;
    lv_indev_t *pointer_indev;
    lv_indev_t *keyboard_indev;

    uint8_t *buf1;
    uint8_t *buf2;
    uint32_t buf_size;

    int16_t mouse_x;
    int16_t mouse_y;
    bool mouse_pressed;

    uint32_t keyboard_buf[KEYBOARD_BUFFER_SIZE];
    uint8_t keyboard_head;
    uint8_t keyboard_tail;
    bool keyboard_dummy_read;
} sdl2lvgl_display_ctx_t;

static sdl2lvgl_display_ctx_t g_displays[SDL2LVGL_MAX_DISPLAYS];
static uint8_t g_display_count = 0;
static bool g_running = false;
static bool g_initialized = false;
static sdl2lvgl_per_frame_cb_t g_per_frame_cb = NULL;

void sdl2lvgl_set_per_frame_cb(sdl2lvgl_per_frame_cb_t cb)
{
    g_per_frame_cb = cb;
}

static sdl2lvgl_display_ctx_t *find_display_by_window(SDL_WindowID window_id)
{
    for (uint8_t i = 0; i < g_display_count; i++) {
        if (g_displays[i].window_id == window_id) {
            return &g_displays[i];
        }
    }
    return NULL;
}

static bool keyboard_buf_empty(const sdl2lvgl_display_ctx_t *ctx)
{
    return ctx->keyboard_head == ctx->keyboard_tail;
}

static bool keyboard_buf_push(sdl2lvgl_display_ctx_t *ctx, uint32_t key)
{
    uint8_t next = (uint8_t)((ctx->keyboard_tail + 1U) % KEYBOARD_BUFFER_SIZE);
    if (next == ctx->keyboard_head) {
        return false;
    }
    ctx->keyboard_buf[ctx->keyboard_tail] = key;
    ctx->keyboard_tail = next;
    return true;
}

static uint32_t keyboard_buf_pop(sdl2lvgl_display_ctx_t *ctx)
{
    if (keyboard_buf_empty(ctx)) {
        return 0;
    }
    uint32_t key = ctx->keyboard_buf[ctx->keyboard_head];
    ctx->keyboard_head = (uint8_t)((ctx->keyboard_head + 1U) % KEYBOARD_BUFFER_SIZE);
    return key;
}

static void keyboard_push_utf8(sdl2lvgl_display_ctx_t *ctx, const char *text)
{
    if (text == NULL) {
        return;
    }

    while (*text) {
        uint32_t cp = 0;
        unsigned char c = (unsigned char)*text++;
        if (c < 0x80U) {
            cp = c;
        }
        else if ((c & 0xE0U) == 0xC0U) {
            cp = c & 0x1FU;
            if (*text) {
                cp = (cp << 6) | ((unsigned char)*text++ & 0x3FU);
            }
        }
        else if ((c & 0xF0U) == 0xE0U) {
            cp = c & 0x0FU;
            if (*text) {
                cp = (cp << 6) | ((unsigned char)*text++ & 0x3FU);
            }
            if (*text) {
                cp = (cp << 6) | ((unsigned char)*text++ & 0x3FU);
            }
        }
        else if ((c & 0xF8U) == 0xF0U) {
            cp = c & 0x07U;
            if (*text) {
                cp = (cp << 6) | ((unsigned char)*text++ & 0x3FU);
            }
            if (*text) {
                cp = (cp << 6) | ((unsigned char)*text++ & 0x3FU);
            }
            if (*text) {
                cp = (cp << 6) | ((unsigned char)*text++ & 0x3FU);
            }
        }

        if (cp != 0U) {
            (void)keyboard_buf_push(ctx, cp);
        }
    }
}

static uint32_t keycode_to_lv_key(SDL_Keycode sdl_key)
{
    switch (sdl_key) {
    case SDLK_RIGHT:
    case SDLK_KP_PLUS:
        return LV_KEY_RIGHT;
    case SDLK_LEFT:
    case SDLK_KP_MINUS:
        return LV_KEY_LEFT;
    case SDLK_UP:
        return LV_KEY_UP;
    case SDLK_DOWN:
        return LV_KEY_DOWN;
    case SDLK_ESCAPE:
        return LV_KEY_ESC;
    case SDLK_BACKSPACE:
        return LV_KEY_BACKSPACE;
    case SDLK_DELETE:
        return LV_KEY_DEL;
    case SDLK_KP_ENTER:
    case SDLK_RETURN:
        return LV_KEY_ENTER;
    case SDLK_TAB:
    case SDLK_PAGEDOWN:
        return LV_KEY_NEXT;
    case SDLK_PAGEUP:
        return LV_KEY_PREV;
    case SDLK_HOME:
        return LV_KEY_HOME;
    case SDLK_END:
        return LV_KEY_END;
    default:
        return 0;
    }
}

static void flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    sdl2lvgl_display_ctx_t *ctx = (sdl2lvgl_display_ctx_t *)lv_display_get_user_data(disp);
    if (ctx == NULL || ctx->texture == NULL) {
        lv_display_flush_ready(disp);
        return;
    }

    SDL_Rect rect;
    rect.x = area->x1;
    rect.y = area->y1;
    rect.w = area->x2 - area->x1 + 1;
    rect.h = area->y2 - area->y1 + 1;

    SDL_UpdateTexture(ctx->texture, &rect, px_map, rect.w * SDL2LVGL_BPP);
    lv_display_flush_ready(disp);
}

static void pointer_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    sdl2lvgl_display_ctx_t *ctx = (sdl2lvgl_display_ctx_t *)lv_indev_get_user_data(indev);
    if (ctx == NULL) {
        data->state = LV_INDEV_STATE_RELEASED;
        return;
    }

    data->point.x = ctx->mouse_x;
    data->point.y = ctx->mouse_y;
    data->state = ctx->mouse_pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

static void keyboard_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    sdl2lvgl_display_ctx_t *ctx = (sdl2lvgl_display_ctx_t *)lv_indev_get_user_data(indev);
    if (ctx == NULL) {
        data->state = LV_INDEV_STATE_RELEASED;
        return;
    }

    if (ctx->keyboard_dummy_read) {
        ctx->keyboard_dummy_read = false;
        data->state = LV_INDEV_STATE_RELEASED;
    }
    else if (!keyboard_buf_empty(ctx)) {
        ctx->keyboard_dummy_read = true;
        data->state = LV_INDEV_STATE_PRESSED;
        data->key = keyboard_buf_pop(ctx);
    }
    else {
        data->state = LV_INDEV_STATE_RELEASED;
    }
}

static void keyboard_flush_to_lvgl(sdl2lvgl_display_ctx_t *ctx)
{
    if (ctx == NULL || ctx->keyboard_indev == NULL) {
        return;
    }

    while (!keyboard_buf_empty(ctx)) {
        lv_indev_read(ctx->keyboard_indev);
        lv_indev_read(ctx->keyboard_indev);
    }
}

static int create_one_display(sdl2lvgl_display_ctx_t *ctx, uint8_t index)
{
    const char *title = ctx->cfg.window_name ? ctx->cfg.window_name : "LVGL SDL3 Display";
    uint16_t buf_height = ctx->cfg.buf_height == 0U ? SDL2LVGL_DEFAULT_BUF_HEIGHT : ctx->cfg.buf_height;
    int32_t window_x = ctx->cfg.window_x;
    int32_t window_y = ctx->cfg.window_y;

    if (window_x == SDL2LVGL_WINDOW_POS_AUTO) {
        window_x = 80 + ((int32_t)index * 60);
    }
    if (window_y == SDL2LVGL_WINDOW_POS_AUTO) {
        window_y = 80 + ((int32_t)index * 60);
    }

    ctx->window = SDL_CreateWindow(
        title,
        ctx->cfg.width,
        ctx->cfg.height,
        SDL_WINDOW_HIGH_PIXEL_DENSITY
    );
    if (ctx->window == NULL) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return -1;
    }

    SDL_SetWindowPosition(ctx->window, window_x, window_y);
    SDL_SetWindowBordered(ctx->window, true);
    SDL_SetWindowResizable(ctx->window, false);
    if (ctx->cfg.always_on_top) {
        SDL_SetWindowAlwaysOnTop(ctx->window, true);
    }

    ctx->renderer = SDL_CreateRenderer(ctx->window, NULL);
    if (ctx->renderer == NULL) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return -1;
    }

    ctx->texture = SDL_CreateTexture(
        ctx->renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        ctx->cfg.width,
        ctx->cfg.height
    );
    if (ctx->texture == NULL) {
        SDL_Log("SDL_CreateTexture failed: %s", SDL_GetError());
        return -1;
    }

    ctx->buf_size = (uint32_t)(ctx->cfg.width * buf_height * SDL2LVGL_BPP);
    ctx->buf1 = (uint8_t *)SDL_malloc(ctx->buf_size);
    ctx->buf2 = (uint8_t *)SDL_malloc(ctx->buf_size);
    if (ctx->buf1 == NULL || ctx->buf2 == NULL) {
        SDL_Log("SDL_malloc display buffers failed");
        return -1;
    }

    ctx->lv_disp = lv_display_create(ctx->cfg.width, ctx->cfg.height);
    if (ctx->lv_disp == NULL) {
        SDL_Log("lv_display_create failed");
        return -1;
    }
    lv_display_set_color_format(ctx->lv_disp, LV_COLOR_FORMAT_ARGB8888);
    lv_display_set_user_data(ctx->lv_disp, ctx);
    lv_display_set_flush_cb(ctx->lv_disp, flush_cb);
    lv_display_set_buffers(ctx->lv_disp, ctx->buf1, ctx->buf2, ctx->buf_size, LV_DISPLAY_RENDER_MODE_PARTIAL);

    ctx->window_id = SDL_GetWindowID(ctx->window);
    SDL_StartTextInput(ctx->window);

    if (ctx->cfg.enable_pointer) {
        ctx->pointer_indev = lv_indev_create();
        lv_indev_set_type(ctx->pointer_indev, LV_INDEV_TYPE_POINTER);
        lv_indev_set_user_data(ctx->pointer_indev, ctx);
        lv_indev_set_read_cb(ctx->pointer_indev, pointer_read_cb);
        lv_indev_set_display(ctx->pointer_indev, ctx->lv_disp);
    }

    if (ctx->cfg.enable_keyboard) {
        ctx->keyboard_indev = lv_indev_create();
        lv_indev_set_type(ctx->keyboard_indev, LV_INDEV_TYPE_KEYPAD);
        lv_indev_set_user_data(ctx->keyboard_indev, ctx);
        lv_indev_set_read_cb(ctx->keyboard_indev, keyboard_read_cb);
        lv_indev_set_display(ctx->keyboard_indev, ctx->lv_disp);
        lv_indev_set_mode(ctx->keyboard_indev, LV_INDEV_MODE_EVENT);
    }

    return 0;
}

static void handle_sdl_event(const SDL_Event *e)
{
    sdl2lvgl_display_ctx_t *ctx = NULL;

    switch (e->type) {
    case SDL_EVENT_QUIT:
        g_running = false;
        break;

    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        g_running = false;
        break;

    case SDL_EVENT_MOUSE_MOTION:
        ctx = find_display_by_window(e->motion.windowID);
        if (ctx != NULL) {
            ctx->mouse_x = (int16_t)e->motion.x;
            ctx->mouse_y = (int16_t)e->motion.y;
        }
        break;

    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        ctx = find_display_by_window(e->button.windowID);
        if (ctx != NULL) {
            ctx->mouse_pressed = true;
        }
        break;

    case SDL_EVENT_MOUSE_BUTTON_UP:
        ctx = find_display_by_window(e->button.windowID);
        if (ctx != NULL) {
            ctx->mouse_pressed = false;
        }
        break;

    case SDL_EVENT_KEY_DOWN: {
        ctx = find_display_by_window(e->key.windowID);
        if (ctx == NULL) {
            break;
        }
        uint32_t lv_key = keycode_to_lv_key(e->key.key);
        if (lv_key != 0U) {
            (void)keyboard_buf_push(ctx, lv_key);
            keyboard_flush_to_lvgl(ctx);
        }
        break;
    }

    case SDL_EVENT_TEXT_INPUT:
        ctx = find_display_by_window(e->text.windowID);
        if (ctx != NULL) {
            keyboard_push_utf8(ctx, e->text.text);
            keyboard_flush_to_lvgl(ctx);
        }
        break;

    default:
        break;
    }
}

int sdl2lvgl_init(const sdl2lvgl_display_cfg_t *cfgs, uint8_t display_count)
{
    if (g_initialized || cfgs == NULL || display_count == 0U || display_count > SDL2LVGL_MAX_DISPLAYS) {
        return -1;
    }

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_Log("SDL init failed: %s", SDL_GetError());
        return -1;
    }

    for (uint8_t i = 0; i < display_count; i++) {
        if (cfgs[i].width <= 0 || cfgs[i].height <= 0) {
            SDL_Log("Invalid display size at index %u", i);
            sdl2lvgl_shutdown();
            return -1;
        }

        g_displays[i].cfg = cfgs[i];
        if (create_one_display(&g_displays[i], i) != 0) {
            sdl2lvgl_shutdown();
            return -1;
        }
    }

    g_display_count = display_count;
    g_running = true;
    g_initialized = true;
    return 0;
}

void sdl2lvgl_stop(void)
{
    g_running = false;
}

void sdl2lvgl_loop(void)
{
    if (!g_initialized) {
        return;
    }

    uint32_t last_tick = SDL_GetTicks();
    while (g_running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            handle_sdl_event(&e);
        }

        uint32_t now = SDL_GetTicks();
        lv_tick_inc(now - last_tick);
        last_tick = now;

        lv_timer_handler();

        if (g_per_frame_cb != NULL) {
            g_per_frame_cb();
        }

        for (uint8_t i = 0; i < g_display_count; i++) {
            sdl2lvgl_display_ctx_t *ctx = &g_displays[i];
            if (ctx->renderer == NULL || ctx->texture == NULL) {
                continue;
            }
            SDL_RenderClear(ctx->renderer);
            SDL_RenderTexture(ctx->renderer, ctx->texture, NULL, NULL);
            SDL_RenderPresent(ctx->renderer);
        }

        SDL_Delay(1);
    }
}

void sdl2lvgl_shutdown(void)
{
    for (uint8_t i = 0; i < SDL2LVGL_MAX_DISPLAYS; i++) {
        if (g_displays[i].texture != NULL) {
            SDL_DestroyTexture(g_displays[i].texture);
            g_displays[i].texture = NULL;
        }
        if (g_displays[i].renderer != NULL) {
            SDL_DestroyRenderer(g_displays[i].renderer);
            g_displays[i].renderer = NULL;
        }
        if (g_displays[i].window != NULL) {
            SDL_DestroyWindow(g_displays[i].window);
            g_displays[i].window = NULL;
        }
        if (g_displays[i].buf1 != NULL) {
            SDL_free(g_displays[i].buf1);
            g_displays[i].buf1 = NULL;
        }
        if (g_displays[i].buf2 != NULL) {
            SDL_free(g_displays[i].buf2);
            g_displays[i].buf2 = NULL;
        }
        g_displays[i].lv_disp = NULL;
        g_displays[i].pointer_indev = NULL;
        g_displays[i].keyboard_indev = NULL;
        g_displays[i].window_id = 0;
        g_displays[i].buf_size = 0;
        g_displays[i].keyboard_head = 0;
        g_displays[i].keyboard_tail = 0;
        g_displays[i].keyboard_dummy_read = false;
    }

    g_display_count = 0;
    g_running = false;
    if (g_initialized) {
        SDL_Quit();
    }
    g_initialized = false;
}

lv_display_t *sdl2lvgl_get_display(uint8_t index)
{
    if (!g_initialized || index >= g_display_count) {
        return NULL;
    }
    return g_displays[index].lv_disp;
}

uint8_t sdl2lvgl_get_display_count(void)
{
    return g_display_count;
}

/* ---------- 兼容旧接口（单屏） ---------- */
int sdl_init(void)
{
    static const sdl2lvgl_display_cfg_t default_cfg = {
        .window_name = "MQ80_UI_Demo LVGL9.2",
        .width = 320,
        .height = 240,
        .window_x = SDL2LVGL_WINDOW_POS_AUTO,
        .window_y = SDL2LVGL_WINDOW_POS_AUTO,
        .buf_height = SDL2LVGL_DEFAULT_BUF_HEIGHT,
        .enable_pointer = true,
        .enable_keyboard = true
    };
    return sdl2lvgl_init(&default_cfg, 1);
}

void lv_port_disp_init(void)
{
    /* 已在 sdl_init/sdl2lvgl_init 中完成 */
}

void lv_port_input_init(void)
{
    /* 已在 sdl_init/sdl2lvgl_init 中完成 */
}

void sdl_handler_loop(void)
{
    sdl2lvgl_loop();
    sdl2lvgl_shutdown();
}
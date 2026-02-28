#include "sdl2lvgl.h"
#include "SDL3/SDL.h"
#include "lvgl/lvgl.h"
#include "core/lv_group.h"

/* ================= SDL 全局 ================= */
static SDL_Window   *g_window   = NULL;
static SDL_Renderer *g_renderer = NULL;
static SDL_Texture  *g_texture  = NULL;
static bool running = true;

/* ================= 输入状态 ================= */
static int16_t mouse_x = 0;
static int16_t mouse_y = 0;
static bool mouse_pressed = false;

/* ================= 键盘状态 ================= */
#define KEYBOARD_BUFFER_SIZE 32
static uint32_t keyboard_buf[KEYBOARD_BUFFER_SIZE];
static uint8_t  keyboard_buf_head = 0;
static uint8_t  keyboard_buf_tail = 0;
static bool     keyboard_dummy_read = false;  /* 用于发送 RELEASED 状态 */
static lv_indev_t *g_keyboard_indev = NULL;

static bool keyboard_buf_push(uint32_t key);
static uint32_t keyboard_buf_pop(void);

/* 将 UTF-8 字符串中的字符依次推入键盘缓冲（支持多字节） */
static void keyboard_push_utf8(const char *text)
{
    if (!text) return;
    while (*text) {
        uint32_t cp = 0;
        unsigned char c = (unsigned char)*text++;
        if (c < 0x80) {
            cp = c;
        } else if ((c & 0xE0) == 0xC0) {
            cp = c & 0x1F;
            if (*text) { cp = (cp << 6) | (*text++ & 0x3F); }
        } else if ((c & 0xF0) == 0xE0) {
            cp = c & 0x0F;
            if (*text) { cp = (cp << 6) | (*text++ & 0x3F); }
            if (*text) { cp = (cp << 6) | (*text++ & 0x3F); }
        } else if ((c & 0xF8) == 0xF0) {
            cp = c & 0x07;
            if (*text) { cp = (cp << 6) | (*text++ & 0x3F); }
            if (*text) { cp = (cp << 6) | (*text++ & 0x3F); }
            if (*text) { cp = (cp << 6) | (*text++ & 0x3F); }
        }
        if (cp) keyboard_buf_push(cp);
    }
}

/* SDL 键码转 LV_KEY_* 控制键 */
static uint32_t keycode_to_lv_key(SDL_Keycode sdl_key)
{
    switch(sdl_key) {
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
            return 0;  /* 非控制键，由 TEXT_INPUT 处理 */
    }
}


/* =========================================================
 * SDL 初始化
 * ========================================================= */
int sdl_init(void)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_Log("SDL init failed: %s", SDL_GetError());
        return -1;
    }

    g_window = SDL_CreateWindow(
        WINDOW_NAME,
        WIDTH, HEIGHT,
        SDL_WINDOW_HIGH_PIXEL_DENSITY
    );

    g_renderer = SDL_CreateRenderer(g_window, NULL);
    g_texture  = SDL_CreateTexture(
        g_renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        WIDTH, HEIGHT
    );

    if (!g_window || !g_renderer || !g_texture) {
        SDL_Log("SDL create failed: %s", SDL_GetError());
        return -1;
    }

    /* SDL3 要求传入窗口参数才能接收 SDL_EVENT_TEXT_INPUT */
    SDL_StartTextInput(g_window);

    return 0;
}

/* =========================================================
 * LVGL 显示刷新
 * ========================================================= */
void disp_flush(
    lv_display_t *disp,
    const lv_area_t *area,
    uint8_t *px_map
)
{
    SDL_Rect rect = {
        .x = area->x1,
        .y = area->y1,
        .w = area->x2 - area->x1 + 1,
        .h = area->y2 - area->y1 + 1
    };

    int pitch = rect.w * BYTE_PER_PIXEL;

    SDL_UpdateTexture(
        g_texture,
        &rect,
        px_map,
        pitch
    );

    lv_display_flush_ready(disp);
}


/* =========================================================
 * LVGL 显示设备初始化
 * ========================================================= */
void lv_port_disp_init(void)
{
    lv_display_t *disp = lv_display_create(WIDTH, HEIGHT);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_ARGB8888);
    lv_display_set_flush_cb(disp, disp_flush);

    static uint8_t buf1[WIDTH * BUF_HEIGHT * BYTE_PER_PIXEL];
    static uint8_t buf2[WIDTH * BUF_HEIGHT * BYTE_PER_PIXEL];

    lv_display_set_buffers(
        disp,
        buf1,
        buf2,
        sizeof(buf1),
        LV_DISPLAY_RENDER_MODE_PARTIAL
    );
}

/* =========================================================
 * LVGL 输入设备（鼠标）
 * ========================================================= */
void mouse_read_cb(
    lv_indev_t *indev,
    lv_indev_data_t *data
)
{
    data->point.x = mouse_x;
    data->point.y = mouse_y;
    data->state   = mouse_pressed
                        ? LV_INDEV_STATE_PRESSED
                        : LV_INDEV_STATE_RELEASED;
}

/* =========================================================
 * LVGL 输入设备（键盘）
 * ========================================================= */
static bool keyboard_buf_empty(void)
{
    return keyboard_buf_head == keyboard_buf_tail;
}

static bool keyboard_buf_push(uint32_t key)
{
    uint8_t next = (keyboard_buf_tail + 1) % KEYBOARD_BUFFER_SIZE;
    if (next == keyboard_buf_head) return false;  /* 缓冲区满 */
    keyboard_buf[keyboard_buf_tail] = key;
    keyboard_buf_tail = next;
    return true;
}

static uint32_t keyboard_buf_pop(void)
{
    if (keyboard_buf_empty()) return 0;
    uint32_t key = keyboard_buf[keyboard_buf_head];
    keyboard_buf_head = (keyboard_buf_head + 1) % KEYBOARD_BUFFER_SIZE;
    return key;
}

void keyboard_read_cb(
    lv_indev_t *indev,
    lv_indev_data_t *data
)
{
    (void)indev;
    /* LVGL 需要 PRESSED 后跟 RELEASED，用 dummy_read 发送释放 */
    if (keyboard_dummy_read) {
        keyboard_dummy_read = false;
        data->state = LV_INDEV_STATE_RELEASED;
    }
    else if (!keyboard_buf_empty()) {
        keyboard_dummy_read = true;
        data->state = LV_INDEV_STATE_PRESSED;
        data->key = keyboard_buf_pop();
    }
}

void lv_port_input_init(void)
{
    /* 鼠标 */
    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, mouse_read_cb);

    /* 键盘 */
    g_keyboard_indev = lv_indev_create();
    lv_indev_set_type(g_keyboard_indev, LV_INDEV_TYPE_KEYPAD);
    lv_indev_set_read_cb(g_keyboard_indev, keyboard_read_cb);
    lv_indev_set_mode(g_keyboard_indev, LV_INDEV_MODE_EVENT);
}

/* =========================================================
 * SDL 事件处理
 * ========================================================= */
static void keyboard_flush_to_lvgl(void)
{
    /* 将缓冲区的键依次传给 LVGL，每个键需要 PRESSED + RELEASED 两次 read */
    while (!keyboard_buf_empty() && g_keyboard_indev) {
        lv_indev_read(g_keyboard_indev);  /* PRESSED */
        lv_indev_read(g_keyboard_indev);  /* RELEASED (dummy_read) */
    }
}

void sdl_handle_event(SDL_Event *e)
{
    switch (e->type) {
    case SDL_EVENT_QUIT:
        running = false;
        break;

    case SDL_EVENT_MOUSE_MOTION:
        mouse_x = (int16_t)e->motion.x;
        mouse_y = (int16_t)e->motion.y;
        break;

    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        mouse_pressed = true;
        break;

    case SDL_EVENT_MOUSE_BUTTON_UP:
        mouse_pressed = false;
        break;

    case SDL_EVENT_KEY_DOWN: {
        if (e->key.windowID != SDL_GetWindowID(g_window)) break;

        uint32_t lv_key = keycode_to_lv_key(e->key.key);
        if (lv_key) {
            keyboard_buf_push(lv_key);
            keyboard_flush_to_lvgl();
        }
        break;
    }

    case SDL_EVENT_TEXT_INPUT: {
        if (e->text.windowID != SDL_GetWindowID(g_window)) break;

        keyboard_push_utf8(e->text.text);
        keyboard_flush_to_lvgl();
        break;
    }

    default:
        break;
    }
}


void sdl_handler_loop()
{
    
    uint32_t last_tick = SDL_GetTicks();
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            sdl_handle_event(&e);
        }
    
        uint32_t now = SDL_GetTicks();
        lv_tick_inc(now - last_tick);
        last_tick = now;
    
        lv_timer_handler();
    
        SDL_RenderClear(g_renderer);
        SDL_RenderTexture(g_renderer, g_texture, NULL, NULL);
        SDL_RenderPresent(g_renderer);
    
        SDL_Delay(1);
    }

    SDL_DestroyTexture(g_texture);
    SDL_DestroyRenderer(g_renderer);
    SDL_DestroyWindow(g_window);
    SDL_Quit();
}
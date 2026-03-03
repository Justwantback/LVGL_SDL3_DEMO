/*
 * UI Launcher - SMEV 状态机实现
 * 状态：init -> desktop
 */

#include "ui_launcher.h"
#include "ui_cfg.h"
#include "app_events.h"
#include "pages/desktop.h"
#include "smev.h"
#include "sdl2lvgl/sdl2lvgl.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "page.h"

/* ==================== 订阅表 ==================== */
static uint32_t s_smev_sub_table[SMEV_TOPIC_MAX];

/* ==================== UI Launcher 结构 ==================== */
typedef struct ui_launcher {

    lv_obj_t          *main_scr;
    lv_obj_t          *sub_scr;
    smev_sm_t          sm;
    ui_page_t         *page_main;
    ui_page_t         *page_sub;
    lv_timer_t        *timer_500ms;
    int                counter;
    int                last_page_id;
} ui_launcher_t;

static ui_launcher_t *s_launcher = NULL;


static int ui_launcher_clean_main_scr(ui_launcher_t *launcher);
static int ui_launcher_clean_sub_scr(ui_launcher_t *launcher);
static int ui_launcher_init_pages(ui_launcher_t *launcher);
static int ui_launcher_init_screens(ui_launcher_t *launcher);
static int ui_launcher_switch_page(ui_launcher_t *launcher, int page_id, const void *init_data);
static int ui_launcher_update_page(ui_launcher_t *launcher, int page_id, const void *update_data);

static smev_ret_t state_init(smev_sm_t *me, const smev_event_t *e);
static smev_ret_t state_page_disp_handler(smev_sm_t *me, const smev_event_t *e);

#define ME ((ui_launcher_t *)((char *)(me) - offsetof(ui_launcher_t, sm)))




static smev_ret_t state_init(smev_sm_t *me, const smev_event_t *e)
{
    ui_launcher_t *launcher = ME;

    switch (e->topic) {
    case SMEV_EVT_ENTER:
        SMEV_SUB(&launcher->sm, EVT_UI_DISP_DESKTOP);
        return SMEV_TRAN(state_page_disp_handler);
    default:
        return SMEV_SUPER(smev_state_top);
    }
}


static smev_ret_t state_page_disp_handler(smev_sm_t *me, const smev_event_t *e)
{
    int ret = 0;
    ui_launcher_t *launcher = ME;

    switch (e->topic) {
    case SMEV_EVT_ENTER:
        return SMEV_RET_HANDLED;

    case SMEV_EVT_EXIT: 
        return SMEV_RET_HANDLED;

    case EVT_UI_DISP_DESKTOP:
        ui_desktop_page_data_t data = ui_desktop_page_get_default_data();
        ui_launcher_switch_page(launcher, UI_PAGE_ID_DESKTOP, &data);
        ui_launcher_update_page(launcher, UI_PAGE_ID_DESKTOP, e->data);
        return SMEV_RET_HANDLED;
    case EVT_UI_UPDATE_DESKTOP:
        ui_launcher_update_page(launcher, UI_PAGE_ID_DESKTOP, e->data);
        return SMEV_RET_HANDLED;
    case EVT_UI_DISP_ADV:
        ui_launcher_switch_page(launcher, UI_PAGE_ID_ADV, e->data);
        return SMEV_RET_HANDLED;
    case EVT_UI_UPDATE_ADV:
        ui_launcher_update_page(launcher, UI_PAGE_ID_ADV, e->data);
        return SMEV_RET_HANDLED;
    default:
        return SMEV_SUPER(smev_state_top);
    }
}

/* ==================== 每帧回调（供 UI 线程 每帧处理事件） ==================== */
static void ui_launcher_per_frame(void)
{
    if (s_launcher != NULL) {
        /* 每帧处理完 UI actor 队列中所有待处理事件，避免 UI 刷新事件被定时事件挤压 */
        while (smev_actor_once(&s_launcher->sm.super) == 0) {}
    }
}


static int ui_launcher_switch_page(ui_launcher_t *launcher, int page_id, const void *init_data)
{
    if (launcher == NULL || page_id < 0 || init_data == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    if (launcher->last_page_id >= UI_PAGE_ID_START && launcher->last_page_id < UI_PAGE_ID_MAX) {
        ui_page_deinit(global_ui_pages[launcher->last_page_id]);
    }
    if (ui_page_init(global_ui_pages[page_id], init_data) == UI_RET_OK) {
        launcher->last_page_id = page_id;
        return UI_RET_OK;
    }
    return UI_RET_ERR_SWITCH_PAGE_FAILED;
}

static int ui_launcher_update_page(ui_launcher_t *launcher, int page_id, const void *update_data)
{
    if (launcher == NULL || page_id < 0 || update_data == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    return ui_page_update(global_ui_pages[page_id], update_data);
}

static int ui_launcher_clean_sub_scr(ui_launcher_t *launcher)
{
    if (launcher->sub_scr != NULL) {
        lv_obj_clean(launcher->sub_scr);
    }
    return UI_RET_OK;
}

static int ui_launcher_init_pages(ui_launcher_t *launcher)
{
    ui_page_t *tmp = NULL;
    if (launcher->main_scr != NULL) {
        // DESKTOP
        tmp = ui_desktop_page_create(launcher->main_scr);
        if(tmp != NULL){
            global_ui_pages[UI_PAGE_ID_DESKTOP] = tmp;
        }

    }
    if (launcher->sub_scr != NULL) {
        // SUB_ADV
        // tmp = ui_sub_adv_page_create(launcher->sub_scr);
        // if(tmp != NULL){
        //     global_ui_pages[UI_PAGE_ID_SUB_ADV] = tmp;
        // }
    }
    return UI_RET_OK;
}

static int ui_launcher_init_screens(ui_launcher_t *launcher)
{

    uint8_t n = 1;
#if defined(_WIN32)
    n = sdl2lvgl_get_display_count();
#else
    n = UI_LAUNCHER_DISPLAY_SCR_COUNT;
#endif
    if (n >= 1) {
        lv_display_t *disp = sdl2lvgl_get_display(0);
        launcher->main_scr = lv_display_get_screen_active(disp);
    }
    if (n >= 2) {
        lv_display_t *disp = sdl2lvgl_get_display(1);
        launcher->sub_scr = lv_display_get_screen_active(disp);
    }
    if (launcher->main_scr == NULL) {
        return UI_RET_ERR_CREATE_DISPLAY_FAILED;
    }
    return UI_RET_OK;
}


int ui_launcher_start(void)
{
    if (s_launcher != NULL) return UI_RET_OK;

    s_launcher = (ui_launcher_t *)malloc(sizeof(ui_launcher_t));
    if (s_launcher == NULL) return UI_RET_ERR_MALLOC_FAILED;
    memset(s_launcher, 0, sizeof(ui_launcher_t));

    s_launcher->last_page_id = UI_PAGE_ID_START - 1;

    if (ui_launcher_init_screens(s_launcher) != UI_RET_OK) {
        free(s_launcher);
        s_launcher = NULL;
        return UI_RET_ERR_CREATE_DISPLAY_FAILED;
    }

    if (ui_launcher_init_pages(s_launcher) != UI_RET_OK) {
        free(s_launcher);
        s_launcher = NULL;
        return UI_RET_ERR_INIT_PAGES_FAILED;
    }

    smev_init();
    smev_sub_init(s_smev_sub_table, SMEV_TOPIC_MAX);

    smev_sm_init(&s_launcher->sm, 0);
    smev_sm_set_parent(&s_launcher->sm, smev_state_top);
    smev_sm_start(&s_launcher->sm, state_init);

#if defined(_WIN32)
    sdl2lvgl_set_per_frame_cb(ui_launcher_per_frame);
#endif
    return UI_RET_OK;
}

smev_actor_t *ui_launcher_get_actor(void)
{
    return s_launcher != NULL ? &s_launcher->sm.super : NULL;
}

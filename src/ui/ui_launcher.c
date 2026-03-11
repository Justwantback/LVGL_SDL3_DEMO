/*
 * UI Launcher - SMEV 状态机实现
 * 状态：init -> desktop
 */

#include "ui_launcher.h"
#include "ui_cfg.h"
#include "ui_events.h"
#include "app_events.h"
#include "pages/desktop.h"
#include "pages/ad_rotaion.h"
#include "pages/func_menu.h"
#include "pages/goods_add.h"
#include "pages/prompt.h"
#include "pages/pin_entry.h"
#include "pages/trans_method_select.h"
#include "pages/amount_input.h"
#include "smev.h"
#include "sdl2lvgl/sdl2lvgl.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "page.h"
#include "ui_params.h"

/* ==================== 订阅表 ==================== */
static uint32_t s_smev_sub_table[SMEV_TOPIC_MAX];

/* ==================== UI Launcher 结构 ==================== */
typedef struct ui_launcher {

    lv_obj_t          *main_scr;
    lv_obj_t          *sub_scr;
    lv_timer_t        *timer_1000ms;
    smev_sm_t          sm;
    ui_page_t         *page_main;
    ui_page_t         *page_sub;
    lv_timer_t        *timer_500ms;
    int                counter;
    int                last_page_id_main;
    int                last_page_id_sub;
} ui_launcher_t;

static ui_launcher_t *s_launcher = NULL;


static int ui_launcher_clean_main_scr(ui_launcher_t *launcher);
static int ui_launcher_clean_sub_scr(ui_launcher_t *launcher);
static int ui_launcher_init_pages(ui_launcher_t *launcher);
static int ui_launcher_init_screens(ui_launcher_t *launcher);
static int ui_launcher_switch_main_screen_page(ui_launcher_t *launcher, int page_id, const void *init_data);
static int ui_launcher_switch_sub_screen_page(ui_launcher_t *launcher, int page_id, const void *init_data);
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
        SMEV_SUB(&launcher->sm, EVT_UI_UPDATE_DESKTOP);
        SMEV_SUB(&launcher->sm, EVT_UI_DISP_AD_ROTATION);
        SMEV_SUB(&launcher->sm, EVT_UI_DISP_FUNC_MENU);
        SMEV_SUB(&launcher->sm, EVT_UI_UPDATE_FUNC_MENU);
        SMEV_SUB(&launcher->sm, EVT_UI_DISP_GOODS_ADD);
        SMEV_SUB(&launcher->sm, EVT_UI_UPDATE_GOODS_ADD);
        SMEV_SUB(&launcher->sm, EVT_UI_DISP_PROMPT);
        SMEV_SUB(&launcher->sm, EVT_UI_UPDATE_PROMPT);
        SMEV_SUB(&launcher->sm, EVT_UI_DISP_PIN_ENTRY);
        SMEV_SUB(&launcher->sm, EVT_UI_UPDATE_PIN_ENTRY);
        SMEV_SUB(&launcher->sm, EVT_UI_DISP_TRANS_METHOD_SELECT);
        SMEV_SUB(&launcher->sm, EVT_UI_UPDATE_TRANS_METHOD_SELECT);
        SMEV_SUB(&launcher->sm, EVT_UI_DISP_AMOUNT_INPUT);
        SMEV_SUB(&launcher->sm, EVT_UI_UPDATE_AMOUNT_INPUT);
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
        ui_launcher_switch_main_screen_page(launcher, UI_PAGE_ID_DESKTOP, &data);
        ui_launcher_update_page(launcher, UI_PAGE_ID_DESKTOP, e->data);
        return SMEV_RET_HANDLED;

    case EVT_UI_UPDATE_DESKTOP:
        ui_launcher_update_page(launcher, UI_PAGE_ID_DESKTOP, e->data);
        return SMEV_RET_HANDLED;

    case EVT_UI_DISP_AD_ROTATION: {
        ui_ad_rotation_page_data_t ad_data = ui_ad_rotation_page_get_default_data();
        ui_launcher_switch_sub_screen_page(launcher, UI_PAGE_ID_AD_ROTATION, &ad_data);
        return SMEV_RET_HANDLED;
    }
    case EVT_UI_DISP_FUNC_MENU: {
        ui_func_menu_page_data_t func_menu_data = ui_func_menu_page_get_default_data();
        ui_launcher_switch_main_screen_page(launcher, UI_PAGE_ID_FUNC_MENU, &func_menu_data);
        if (e->data != NULL) {
            ui_launcher_update_page(launcher, UI_PAGE_ID_FUNC_MENU, e->data);
        }
        return SMEV_RET_HANDLED;
    }
    case EVT_UI_UPDATE_FUNC_MENU:
        ui_launcher_update_page(launcher, UI_PAGE_ID_FUNC_MENU, e->data);
        return SMEV_RET_HANDLED;
    case EVT_UI_DISP_GOODS_ADD: {
        ui_goods_add_page_data_t goods_add_data = ui_goods_add_page_get_default_data();
        ui_launcher_switch_main_screen_page(launcher, UI_PAGE_ID_GOODS_ADD, &goods_add_data);
        if (e->data != NULL) {
            ui_launcher_update_page(launcher, UI_PAGE_ID_GOODS_ADD, e->data);
        }
        return SMEV_RET_HANDLED;
    }
    case EVT_UI_UPDATE_GOODS_ADD:
        ui_launcher_update_page(launcher, UI_PAGE_ID_GOODS_ADD, e->data);
        return SMEV_RET_HANDLED;
    case EVT_UI_DISP_PROMPT: {
        ui_prompt_page_data_t prompt_data = ui_prompt_page_get_default_data();
        if (e->data != NULL) {
            const ui_prompt_page_param_t *param = (const ui_prompt_page_param_t *)e->data;
            prompt_data.default_icon = param->icon;
            prompt_data.default_text = (param->text != NULL) ? param->text : "Success";
        }
        ui_launcher_switch_main_screen_page(launcher, UI_PAGE_ID_PROMPT, &prompt_data);
        return SMEV_RET_HANDLED;
    }
    case EVT_UI_UPDATE_PROMPT:
        ui_launcher_update_page(launcher, UI_PAGE_ID_PROMPT, e->data);
        return SMEV_RET_HANDLED;
    case EVT_UI_DISP_PIN_ENTRY: {
        ui_pin_entry_page_data_t pin_entry_data = ui_pin_entry_page_get_default_data();
        ui_launcher_switch_main_screen_page(launcher, UI_PAGE_ID_PIN_ENTRY, &pin_entry_data);
        if (e->data != NULL) {
            ui_launcher_update_page(launcher, UI_PAGE_ID_PIN_ENTRY, e->data);
        }
        return SMEV_RET_HANDLED;
    }
    case EVT_UI_UPDATE_PIN_ENTRY:
        ui_launcher_update_page(launcher, UI_PAGE_ID_PIN_ENTRY, e->data);
        return SMEV_RET_HANDLED;
    case EVT_UI_DISP_TRANS_METHOD_SELECT: {
        ui_trans_method_select_page_data_t trans_data = ui_trans_method_select_page_get_default_data();
        ui_launcher_switch_main_screen_page(launcher, UI_PAGE_ID_TRANS_METHOD_SELECT, &trans_data);
        if (e->data != NULL) {
            ui_launcher_update_page(launcher, UI_PAGE_ID_TRANS_METHOD_SELECT, e->data);
        }
        return SMEV_RET_HANDLED;
    }
    case EVT_UI_UPDATE_TRANS_METHOD_SELECT:
        ui_launcher_update_page(launcher, UI_PAGE_ID_TRANS_METHOD_SELECT, e->data);
        return SMEV_RET_HANDLED;

    case EVT_UI_DISP_AMOUNT_INPUT: {
        ui_amount_input_page_data_t amount_input_data = ui_amount_input_page_get_default_data();
        ui_launcher_switch_main_screen_page(launcher, UI_PAGE_ID_AMOUNT_INPUT, &amount_input_data);
        if (e->data != NULL) {
            ui_launcher_update_page(launcher, UI_PAGE_ID_AMOUNT_INPUT, e->data);
        }
        return SMEV_RET_HANDLED;
    }
    case EVT_UI_UPDATE_AMOUNT_INPUT:
        ui_launcher_update_page(launcher, UI_PAGE_ID_AMOUNT_INPUT, e->data);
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

static int ui_launcher_switch_main_screen_page(ui_launcher_t *launcher, int page_id, const void *init_data)
{
    if (launcher == NULL || page_id < 0 || init_data == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    if (launcher->last_page_id_main >= UI_PAGE_ID_START && launcher->last_page_id_main < UI_PAGE_ID_MAX) {
        ui_page_deinit(global_ui_pages[launcher->last_page_id_main]);
    }
    if (ui_page_init(global_ui_pages[page_id], init_data) == UI_RET_OK) {
        launcher->last_page_id_main = page_id;
        launcher->page_main = global_ui_pages[page_id];
        return UI_RET_OK;
    }
    return UI_RET_ERR_SWITCH_PAGE_FAILED;
}

static int ui_launcher_switch_sub_screen_page(ui_launcher_t *launcher, int page_id, const void *init_data)
{
    if (launcher == NULL || page_id < 0 || init_data == NULL) {
        return UI_RET_ERR_INVALID_PARAM;
    }
    if (launcher->last_page_id_sub >= UI_PAGE_ID_START && launcher->last_page_id_sub < UI_PAGE_ID_MAX) {
        ui_page_deinit(global_ui_pages[launcher->last_page_id_sub]);
    }
    if (ui_page_init(global_ui_pages[page_id], init_data) == UI_RET_OK) {
        launcher->last_page_id_sub = page_id;
        launcher->page_sub = global_ui_pages[page_id];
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
        if (tmp != NULL) {
            global_ui_pages[UI_PAGE_ID_DESKTOP] = tmp;
        }
        tmp = ui_func_menu_page_create(launcher->main_scr);
        if (tmp != NULL) {
            global_ui_pages[UI_PAGE_ID_FUNC_MENU] = tmp;
        }
        tmp = ui_goods_add_page_create(launcher->main_scr);
        if (tmp != NULL) {
            global_ui_pages[UI_PAGE_ID_GOODS_ADD] = tmp;
        }
        tmp = ui_prompt_page_create(launcher->main_scr);
        if (tmp != NULL) {
            global_ui_pages[UI_PAGE_ID_PROMPT] = tmp;
        }
        tmp = ui_pin_entry_page_create(launcher->main_scr);
        if (tmp != NULL) {
            global_ui_pages[UI_PAGE_ID_PIN_ENTRY] = tmp;
        }
        tmp = ui_trans_method_select_page_create(launcher->main_scr);
        if (tmp != NULL) {
            global_ui_pages[UI_PAGE_ID_TRANS_METHOD_SELECT] = tmp;
        }
        tmp = ui_amount_input_page_create(launcher->main_scr);
        if (tmp != NULL) {
            global_ui_pages[UI_PAGE_ID_AMOUNT_INPUT] = tmp;
        }
    }
    if (launcher->sub_scr != NULL) {
        // AD ROTATION
        tmp = ui_ad_rotation_page_create(launcher->sub_scr);
        if(tmp != NULL){
            global_ui_pages[UI_PAGE_ID_AD_ROTATION] = tmp;
        }
    }
    return UI_RET_OK;
}

static void ui_launcher_timer_1000ms_callback(lv_timer_t *timer)
{
    int wifi_level = 0;
    static ui_event_param_bat_t bt_param = {0};
    ui_launcher_t *launcher = (ui_launcher_t *)lv_timer_get_user_data(timer);
    // 初始化随机种子，给wifi level赋值随机值0-4, 电池level赋值随机值0-4, lte level赋值随机值0-5
    srand(time(NULL));
    wifi_level = rand() % 5;
    bt_param.level = rand() % 5;
    int lte_level = rand() % 6;
    bt_param.is_charging = rand() % 2 == 0;
    if(launcher->page_main != NULL && launcher->page_main->page_id == UI_PAGE_ID_DESKTOP) {
        lv_obj_send_event(ui_page_get_container(global_ui_pages[UI_PAGE_ID_DESKTOP]), UI_EVENT_WIFI_LEVEL_UPDATE, &wifi_level);
        lv_obj_send_event(ui_page_get_container(global_ui_pages[UI_PAGE_ID_DESKTOP]), UI_EVENT_BATTERY_LEVEL_UPDATE, &bt_param);
        lv_obj_send_event(ui_page_get_container(global_ui_pages[UI_PAGE_ID_DESKTOP]), UI_EVENT_LTE_LEVEL_UPDATE, &lte_level);
    }
}

static int ui_launcher_init_timers(ui_launcher_t *launcher)
{
    if (launcher->timer_1000ms != NULL) {
        lv_timer_delete(launcher->timer_1000ms);
        launcher->timer_1000ms = NULL;
    }
    launcher->timer_1000ms = lv_timer_create(ui_launcher_timer_1000ms_callback, 1000, launcher);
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

    s_launcher->last_page_id_main = UI_PAGE_ID_START - 1;
    s_launcher->last_page_id_sub = UI_PAGE_ID_START - 1;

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

    if (ui_launcher_init_timers(s_launcher) != UI_RET_OK) {
        free(s_launcher);
        s_launcher = NULL;
        return UI_RET_ERR_INIT_TIMERS_FAILED;
    }

    ui_events_init();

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

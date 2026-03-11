/*
 * Logic - 业务逻辑模块
 * 事件源：主线程 LVGL 定时器投递 EVT_LOGIC_TICK
 * 驱动器：logic 线程运行 smev_actor_run，二者分离避免死锁
 */

#include "logic.h"
#include "../../include/app_events.h"
#include "../smev/smev.h"
#include "ui/ui_launcher.h"
#include "lvgl/lvgl.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <pthread.h>
#include "../ui/pages/page.h"
#include "time.h"
#include "../ui/pages/desktop.h"
#include "../ui/pages/func_menu.h"
#include "../ui/pages/amount_input.h"
#include "../ui/pages/ad_rotaion.h"
#include "../ui/pages/goods_add.h"
#include "../ui/pages/prompt.h"
#include "../ui/pages/pin_entry.h"
#include "../ui/pages/trans_method_select.h"

/* ==================== 业务状态机 ==================== */
typedef struct logic_sm {
    smev_sm_t   super;
    pthread_t   thread;
    lv_timer_t *timer_1000ms;
    int         thread_started;
    volatile int running;
    int         tick_count;
    int         counter;
    char        time_text[16];
    int         first_dispatch;
} logic_sm_t;

static logic_sm_t *s_logic = NULL;

#define ME ((logic_sm_t *)((char *)(me) - offsetof(logic_sm_t, super)))

static smev_ret_t state_logic_init(smev_sm_t *me, const smev_event_t *e);
static smev_ret_t state_desktop_running(smev_sm_t *me, const smev_event_t *e);

static void logic_update_time(logic_sm_t *logic)
{
    if (logic == NULL) return;
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    snprintf(logic->time_text, sizeof(logic->time_text), "%02d:%02d:%02d", tm->tm_hour, tm->tm_min, tm->tm_sec);
}

/* 事件源：主线程 LVGL 定时器，每 1s 投递 EVT_LOGIC_TICK */
static void logic_timer_1000ms_callback(lv_timer_t *timer)
{
    logic_sm_t *logic = (logic_sm_t *)lv_timer_get_user_data(timer);
    if (logic == NULL || !logic->running) return;
    smev_pub_to((smev_actor_t *)&logic->super, EVT_LOGIC_TICK, NULL, 0);
}

/* 驱动器：logic 线程仅运行状态机，不投递事件 */
static void *logic_state_machine_thread_proc(void *param)
{
    logic_sm_t *logic = (logic_sm_t *)param;
    smev_actor_t *logic_actor = (smev_actor_t *)&logic->super;

    smev_actor_run(logic_actor);
    return NULL;
}

/* ==================== 状态：init ==================== */
static smev_ret_t state_logic_init(smev_sm_t *me, const smev_event_t *e)
{
    logic_sm_t *logic = ME;

    switch (e->topic) {
    case SMEV_EVT_ENTER:
        logic->running = 1;
        logic->tick_count = 0;
        logic->first_dispatch = 1;
        logic->timer_1000ms = lv_timer_create(logic_timer_1000ms_callback, 1000, logic);
        logic->thread_started = (pthread_create(&logic->thread, NULL, logic_state_machine_thread_proc, logic) == 0) ? 1 : 0;
        /* 立即投递首个 tick，避免启动后 1 秒空白屏 */
        smev_pub_to((smev_actor_t *)&logic->super, EVT_LOGIC_TICK, NULL, 0);
        return SMEV_TRAN(state_desktop_running);

    default:
        return SMEV_SUPER(smev_state_top);
    }
}

static int logic_loop_pages[] = {
    UI_PAGE_ID_DESKTOP,
    UI_PAGE_ID_AMOUNT_INPUT,
};
static void logic_loop_pages_test(logic_sm_t *logic, smev_actor_t *ui_actor, int page_id)
{
    switch(page_id)
    {
        case UI_PAGE_ID_DESKTOP:
            ui_desktop_page_param_t desktop_param = {0};
            desktop_param.logic_tick = logic->tick_count;
            desktop_param.counter = logic->counter;
            memcpy(desktop_param.time_text, logic->time_text, sizeof(desktop_param.time_text));
            smev_pub_to(ui_actor, EVT_UI_DISP_DESKTOP, &desktop_param, sizeof(desktop_param));
            break;
        case UI_PAGE_ID_AD_ROTATION:
            ui_ad_rotation_page_param_t ad_rotation_param = {0};
            smev_pub_to(ui_actor, EVT_UI_DISP_AD_ROTATION, &ad_rotation_param, sizeof(ad_rotation_param));
            break;
        case UI_PAGE_ID_FUNC_MENU:
            break;
        case UI_PAGE_ID_GOODS_ADD:
            break;
        case UI_PAGE_ID_PROMPT:
            ui_prompt_page_param_t prompt_param = {0};
            prompt_param.icon = UI_PROMPT_ICON_PROCESS;
            prompt_param.text = "Processing...";
            smev_pub_to(ui_actor, EVT_UI_DISP_PROMPT, &prompt_param, sizeof(prompt_param));
            break;
        case UI_PAGE_ID_PIN_ENTRY:
            ui_pin_entry_page_param_t pin_entry_param = {0};
            smev_pub_to(ui_actor, EVT_UI_DISP_PIN_ENTRY, &pin_entry_param, sizeof(pin_entry_param));
            break;
        case UI_PAGE_ID_TRANS_METHOD_SELECT:
            ui_trans_method_select_page_param_t trans_method_select_param = {0};
            smev_pub_to(ui_actor, EVT_UI_DISP_TRANS_METHOD_SELECT, &trans_method_select_param, sizeof(trans_method_select_param));
            break;
        case UI_PAGE_ID_AMOUNT_INPUT:
            ui_amount_input_page_data_t amount_input_data = ui_amount_input_page_get_default_data();
            smev_pub_to(ui_actor, EVT_UI_DISP_AMOUNT_INPUT, &amount_input_data, sizeof(amount_input_data));
            break;
        default:
            break;
    }
}

/* ==================== 状态：running ==================== */
static smev_ret_t state_desktop_running(smev_sm_t *me, const smev_event_t *e)
{
    logic_sm_t *logic = ME;
    smev_actor_t *ui_actor = ui_launcher_get_actor();
    printf("enter state desktop running, topic = %d\n", e->topic);
    switch (e->topic) {
    case SMEV_EVT_ENTER:
        return SMEV_RET_HANDLED;

    case SMEV_EVT_EXIT:
        return SMEV_RET_HANDLED;

    case EVT_LOGIC_TICK:
        if (ui_actor != NULL) {
            ui_desktop_page_param_t desktop_param = {0};
            logic->tick_count++;
            logic_update_time(logic);
            desktop_param.logic_tick = logic->tick_count;
            desktop_param.counter = logic->counter;
            memcpy(desktop_param.time_text, logic->time_text, sizeof(desktop_param.time_text));
            logic_loop_pages_test(logic, ui_actor, UI_PAGE_ID_PROMPT);
            if (logic->first_dispatch) {
                // smev_pub_to(ui_actor, EVT_UI_DISP_DESKTOP, &desktop_param, sizeof(desktop_param));
                // smev_pub_to(ui_actor, EVT_UI_DISP_AD_ROTATION, NULL, 0);
                logic->first_dispatch = 0;
            } else {
                if(logic->tick_count % 5 == 0) {
                    //logic_loop_pages_test(logic, ui_actor, logic_loop_pages[(logic->tick_count/5) % (sizeof(logic_loop_pages) / sizeof(logic_loop_pages[0]))]);
                }
                //smev_pub_to(ui_actor, EVT_UI_UPDATE_DESKTOP, &desktop_param, sizeof(desktop_param));
            }
            
        }
        return SMEV_RET_HANDLED;

    case EVT_FUNC_MENU_PRESSED:
        if(ui_actor != NULL) {
            ui_func_menu_page_param_t func_menu_param = {0};
            smev_pub_to(ui_actor, EVT_UI_DISP_FUNC_MENU, &func_menu_param, sizeof(func_menu_param));
        }
        return SMEV_RET_HANDLED;
    case EVT_NUMBER_BUTTON_PRESSED:
        if(ui_actor != NULL) {
            if(e->data != NULL) {
                // Get data 
            }
        }
    default:
        return SMEV_SUPER(smev_state_top);
    }
}

/* ==================== 公开 API ==================== */
int logic_start(void)
{
    if (s_logic != NULL) return 0;

    s_logic = (logic_sm_t *)malloc(sizeof(logic_sm_t));
    if (s_logic == NULL) return -1;
    memset(s_logic, 0, sizeof(logic_sm_t));

    smev_sm_init(&s_logic->super, 1);
    smev_sm_set_parent(&s_logic->super, smev_state_top);
    smev_sm_start(&s_logic->super, state_logic_init);

    return 0;
}

void logic_stop(void)
{
    if (s_logic == NULL) return;

    s_logic->running = 0;
    if (s_logic->timer_1000ms != NULL) {
        lv_timer_delete(s_logic->timer_1000ms);
        s_logic->timer_1000ms = NULL;
    }
    smev_sm_stop(&s_logic->super);
    if (s_logic->thread_started) {
        (void)pthread_join(s_logic->thread, NULL);
        s_logic->thread_started = 0;
    }
    free(s_logic);
    s_logic = NULL;
}

smev_actor_t *logic_get_actor(void)
{
    return s_logic != NULL ? &s_logic->super : NULL;
}
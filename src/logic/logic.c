/*
 * Logic - 业务逻辑模块
 * 业务线程 + 业务状态机，每 1s 向 UI 发送 EVT_UI_DISP
 */

#include "logic.h"
#include "app_events.h"
#include "smev.h"
#include "ui/ui_launcher.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "page.h"
#if defined(_WIN32)
#include <windows.h>
#else
#include <unistd.h>
#endif
#include "time.h"
#include "ui/pages/desktop.h"

/* ==================== 业务状态机 ==================== */
typedef struct logic_sm {
    smev_sm_t   super;
    pthread_t   thread;
    int         thread_started;
    volatile int running;
    int         tick_count;
    int         counter;
    char        time_text[16];
} logic_sm_t;

static logic_sm_t *s_logic = NULL;

#define ME ((logic_sm_t *)((char *)(me) - offsetof(logic_sm_t, super)))

static smev_ret_t state_logic_init(smev_sm_t *me, const smev_event_t *e);
static smev_ret_t state_logic_running(smev_sm_t *me, const smev_event_t *e);

static void logic_sleep_1s(void)
{
#if defined(_WIN32)
    Sleep(1000);
#else
    sleep(1);
#endif
}

static void logic_update_time(logic_sm_t *logic)
{
    if (logic == NULL) return;
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    snprintf(logic->time_text, sizeof(logic->time_text), "%02d:%02d:%02d", tm->tm_hour, tm->tm_min, tm->tm_sec);
}

/* ==================== 业务线程 ==================== */
static void *logic_state_machine_thread_proc(void *param)
{
    logic_sm_t *logic = (logic_sm_t *)param;
    ui_desktop_page_param_t desktop_param = {0};
    bool first_dispatch = true;
    while (logic->running) {
        logic_sleep_1s();
        if (!logic->running) break;
        smev_actor_t *ui_actor = ui_launcher_get_actor();
        if (ui_actor != NULL) {
            logic->tick_count++;
            memset(&desktop_param, 0, sizeof(desktop_param));
            logic_update_time(logic);
            desktop_param.logic_tick = logic->tick_count;
            desktop_param.counter = logic->counter;
            memcpy(desktop_param.time_text, logic->time_text, sizeof(desktop_param.time_text));
            if (first_dispatch) {
                smev_pub_to(ui_actor, EVT_UI_DISP_DESKTOP, &desktop_param, sizeof(desktop_param));
                smev_pub_to(ui_actor, EVT_UI_DISP_AD_ROTATION, NULL, 0);
                first_dispatch = false;
            } else {
                smev_pub_to(ui_actor, EVT_UI_UPDATE_DESKTOP, &desktop_param, sizeof(desktop_param));
            }
        }
    }
    return NULL;
}

/* ==================== 状态：init ==================== */
static smev_ret_t state_logic_init(smev_sm_t *me, const smev_event_t *e)
{
    logic_sm_t *logic = ME;

    switch (e->topic) {
    case SMEV_EVT_ENTER:
        //SMEV_SUB(&logic->super, EVT_TRANS_PAGE);
        logic->running = 1;
        logic->tick_count = 0;
        logic->thread_started = (pthread_create(&logic->thread, NULL, logic_state_machine_thread_proc, logic) == 0) ? 1 : 0;
        return SMEV_TRAN(state_logic_running);

    default:
        return SMEV_SUPER(smev_state_top);
    }
}

/* ==================== 状态：running ==================== */
static smev_ret_t state_logic_running(smev_sm_t *me, const smev_event_t *e)
{
    (void)me;
    (void)e;
    return SMEV_RET_HANDLED;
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
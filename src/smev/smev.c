/*
 * SMEV - State Machine + Event
 * 参考 EventOS Nano 实现：HSM、Reactor、可变长事件数据
 */

#include "smev.h"
#include <string.h>

#define SMEV_NULL ((void *)0)
#define SMEV_SUB_BITS 32
#define SMEV_TOPIC_IDX(t) ((t) / SMEV_SUB_BITS)
#define SMEV_TOPIC_BIT(t) (1u << ((t) % SMEV_SUB_BITS))

#define HSM_TRIG(me, s, evt) ((*(s))(me, &s_evt_table[evt]))

static const smev_event_t s_evt_table[] = {
    [SMEV_EVT_NULL]  = { SMEV_EVT_NULL,  SMEV_NULL, 0 },
    [SMEV_EVT_ENTER] = { SMEV_EVT_ENTER, SMEV_NULL, 0 },
    [SMEV_EVT_EXIT]  = { SMEV_EVT_EXIT,  SMEV_NULL, 0 },
    [SMEV_EVT_INIT]  = { SMEV_EVT_INIT,  SMEV_NULL, 0 },
};

/* 队列项（无 target，队列归属已知） */
typedef struct smev_queue_item {
    smev_topic_t   topic;
    uint16_t       size;
    uint8_t        inline_data[SMEV_EVENT_DATA_SIZE];
#if SMEV_USE_HEAP
    void          *heap_data;
#endif
} smev_queue_item_t;

/* 每 actor 独立队列 */
static smev_queue_item_t s_actor_queues[SMEV_MAX_SM][SMEV_ACTOR_QUEUE_SIZE];
static uint8_t s_actor_head[SMEV_MAX_SM];
static uint8_t s_actor_tail[SMEV_MAX_SM];
static uint8_t s_actor_count_arr[SMEV_MAX_SM];
static uint8_t s_last_actor;  /* smev_once 轮询起点 */

static smev_actor_t *s_actor_list[SMEV_MAX_SM];
static uint8_t      s_actor_count;
static uint32_t    *s_sub_table;
static smev_topic_t s_topic_max;
static bool s_running;
static bool s_inited;

#if SMEV_USE_HEAP
/* 简易堆：用于可变长事件数据 */
static uint8_t s_heap[SMEV_HEAP_SIZE];
static uint16_t s_heap_used;

static void *heap_alloc(uint16_t size)
{
    if (size == 0) return SMEV_NULL;
    uint16_t aligned = (size + 3u) & ~3u;
    if (s_heap_used + aligned > SMEV_HEAP_SIZE) return SMEV_NULL;
    void *p = &s_heap[s_heap_used];
    s_heap_used += aligned;
    return p;
}

static void heap_maybe_reset(void)
{
    for (uint8_t i = 0; i < s_actor_count; i++) {
        if (s_actor_count_arr[i] != 0) return;
    }
    s_heap_used = 0;
}
#endif

static void dispatch_to_actor(smev_actor_t *actor, const smev_event_t *e);
static void dispatch_sm(smev_sm_t *sm, const smev_event_t *e);
static int  smev_hsm_tran(smev_sm_t *me, smev_state_fn path[SMEV_HSM_NEST_DEPTH]);

/* 复制事件数据到 item */
static bool copy_event_data(smev_queue_item_t *item, const void *data, uint16_t size)
{
#if !SMEV_USE_HEAP
    if (size > SMEV_EVENT_DATA_SIZE) size = SMEV_EVENT_DATA_SIZE;
#endif
    item->topic = 0;  /* 由调用方设置 */
    item->size  = size;
#if SMEV_USE_HEAP
    item->heap_data = SMEV_NULL;
#endif
    if (data != SMEV_NULL && size > 0) {
        if (size <= SMEV_EVENT_DATA_SIZE) {
            memcpy(item->inline_data, data, size);
        }
#if SMEV_USE_HEAP
        else {
            void *buf = heap_alloc(size);
            if (buf == SMEV_NULL) return false;
            memcpy(buf, data, size);
            item->heap_data = buf;
        }
#endif
    }
    return true;
}

/* 推入指定 actor 的队列 */
static bool actor_queue_push(uint8_t idx, smev_topic_t topic, const void *data, uint16_t size)
{
    if (idx >= s_actor_count) return false;
    if (s_actor_count_arr[idx] >= SMEV_ACTOR_QUEUE_SIZE) return false;

    smev_queue_item_t *item = &s_actor_queues[idx][s_actor_tail[idx]];
    if (!copy_event_data(item, data, size)) return false;
    item->topic = topic;

    s_actor_tail[idx] = (s_actor_tail[idx] + 1) % SMEV_ACTOR_QUEUE_SIZE;
    s_actor_count_arr[idx]++;
    return true;
}

/* 从指定 actor 的队列弹出 */
static bool actor_queue_pop(uint8_t idx, smev_queue_item_t *out)
{
    if (idx >= s_actor_count || s_actor_count_arr[idx] == 0) return false;
    *out = s_actor_queues[idx][s_actor_head[idx]];
    s_actor_head[idx] = (s_actor_head[idx] + 1) % SMEV_ACTOR_QUEUE_SIZE;
    s_actor_count_arr[idx]--;
    return true;
}

static bool actor_subscribed(const smev_actor_t *a, smev_topic_t topic)
{
    if (topic >= s_topic_max) return false;
    uint8_t idx = SMEV_TOPIC_IDX(topic);
    if (idx >= 2) return false;
    return (a->sub_mask[idx] & SMEV_TOPIC_BIT(topic)) != 0;
}

/* ==================== HSM 状态机分发 ==================== */
static void dispatch_sm(smev_sm_t *sm, const smev_event_t *e)
{
    smev_state_fn s = sm->state;
    smev_state_fn t = sm->state;
    smev_ret_t r;

    /* 层次化处理：SUPER 表示交给超状态（state 已设置 me->state） */
    do {
        s = sm->state;
        r = s(sm, e);
        if (r == SMEV_RET_SUPER) continue;
        /* BUBBLE：交给显式 parent_state */
        while (r == SMEV_RET_BUBBLE && sm->parent_state != SMEV_NULL) {
            s = sm->parent_state;
            r = s(sm, e);
        }
        break;
    } while (1);

    if (r != SMEV_RET_TRAN) {
        sm->state = t;  /* 无状态转移时恢复为分发前状态（与 EventOS 一致） */
        return;
    }

    /* 状态转换：计算 LCA，执行 Exit/Enter 链 */
    smev_state_fn path[SMEV_HSM_NEST_DEPTH];
    path[0] = sm->state;  /* 目标 */
    path[1] = t;          /* 原当前 */
    path[2] = s;          /* 原源 */

    /* Exit: 从当前到源 */
    while (t != s) {
        if (HSM_TRIG(sm, t, SMEV_EVT_EXIT) == SMEV_RET_HANDLED) {
            (void)HSM_TRIG(sm, t, SMEV_EVT_NULL);
        }
        t = sm->state;
    }

    int ip = smev_hsm_tran(sm, path);

    /* Enter: 逆序进入路径 */
    for (; ip >= 0; --ip) {
        HSM_TRIG(sm, path[ip], SMEV_EVT_ENTER);
    }
    t = path[0];
    sm->state = t;

    /* Init 链：逐级钻入子状态 */
    while (HSM_TRIG(sm, t, SMEV_EVT_INIT) == SMEV_RET_TRAN) {
        ip = 0;
        path[0] = sm->state;
        (void)HSM_TRIG(sm, sm->state, SMEV_EVT_NULL);
        while (sm->state != t) {
            ip++;
            path[ip] = sm->state;
            (void)HSM_TRIG(sm, sm->state, SMEV_EVT_NULL);
        }
        sm->state = path[0];
        if (ip >= SMEV_HSM_NEST_DEPTH) break;
        do {
            HSM_TRIG(sm, path[ip], SMEV_EVT_ENTER);
        } while (--ip >= 0);
        t = path[0];
    }
    sm->state = t;
}

/* HSM 转换：计算进入路径，返回 entry path 起始索引 */
static int smev_hsm_tran(smev_sm_t *me, smev_state_fn path[SMEV_HSM_NEST_DEPTH])
{
    int ip = -1, iq;
    smev_state_fn t = path[0];
    smev_state_fn s = path[2];
    smev_ret_t r;

    if (s == t) {
        HSM_TRIG(me, s, SMEV_EVT_EXIT);
        return 0;
    }

    (void)HSM_TRIG(me, t, SMEV_EVT_NULL);
    t = me->state;
    if (s == t) return 0;

    (void)HSM_TRIG(me, s, SMEV_EVT_NULL);
    if (me->state == t) {
        HSM_TRIG(me, s, SMEV_EVT_EXIT);
        return 0;
    }
    if (me->state == path[0]) {
        HSM_TRIG(me, s, SMEV_EVT_EXIT);
        return -1;
    }

    iq = 0;
    ip = 1;
    path[1] = t;
    t = me->state;
    r = HSM_TRIG(me, path[1], SMEV_EVT_NULL);
    while (r == SMEV_RET_SUPER) {
        ip++;
        path[ip] = me->state;
        if (me->state == s) {
            iq = 1;
            ip--;
            r = SMEV_RET_HANDLED;
            break;
        }
        r = HSM_TRIG(me, me->state, SMEV_EVT_NULL);
    }

    if (iq == 0) {
        HSM_TRIG(me, s, SMEV_EVT_EXIT);
        iq = ip;
        r = SMEV_RET_NULL;
        do {
            if (t == path[iq]) {
                ip = iq - 1;
                iq = -1;
                break;
            }
            iq--;
        } while (iq >= 0);
        if (iq >= 0) {
            do {
                if (HSM_TRIG(me, t, SMEV_EVT_EXIT) == SMEV_RET_HANDLED) {
                    (void)HSM_TRIG(me, t, SMEV_EVT_NULL);
                }
                t = me->state;
                iq = ip;
                do {
                    if (t == path[iq]) {
                        ip = iq - 1;
                        iq = -1;
                        r = SMEV_RET_HANDLED;
                        break;
                    }
                    iq--;
                } while (iq >= 0);
            } while (r != SMEV_RET_HANDLED);
        }
    }
    return ip;
}

/* ==================== Actor 分发 ==================== */
static void dispatch_to_actor(smev_actor_t *actor, const smev_event_t *e)
{
    if (actor->mode == SMEV_MODE_REACTOR) {
        smev_reactor_t *r = (smev_reactor_t *)actor;
        if (r->handler != SMEV_NULL) {
            r->handler(r, e);
        }
    } else {
        dispatch_sm((smev_sm_t *)actor, e);
    }
}

/* ==================== 框架 ==================== */
void smev_init(void)
{
    memset(s_actor_queues, 0, sizeof(s_actor_queues));
    memset(s_actor_head, 0, sizeof(s_actor_head));
    memset(s_actor_tail, 0, sizeof(s_actor_tail));
    memset(s_actor_count_arr, 0, sizeof(s_actor_count_arr));
    s_actor_count = 0;
    s_last_actor = 0;
    s_sub_table = SMEV_NULL;
    s_topic_max = 0;
    s_running = false;
    s_inited = true;
#if SMEV_USE_HEAP
    s_heap_used = 0;
#endif
}

void smev_sub_init(uint32_t *sub_table, smev_topic_t topic_max)
{
    s_sub_table = sub_table;
    s_topic_max = topic_max;
    if (sub_table != SMEV_NULL && topic_max > 0) {
        memset(sub_table, 0, (size_t)topic_max * sizeof(uint32_t));
    }
}

void smev_stop(void)
{
    s_running = false;
}

/* 处理单个 actor 的 queue 中的一条事件 */
static int do_actor_once(smev_actor_t *actor)
{
    uint8_t idx = actor->index;
    smev_queue_item_t item;

    /* pop 必须在临界区内，与 push 互斥，避免竞态 */
    //printf("getting lock for actor %d\n", idx);
    smev_port_critical_enter();
    if (!actor_queue_pop(idx, &item)) {
        smev_port_critical_exit();
        return -1;
    }
    smev_port_critical_exit();
    //printf("unlocked for actor %d\n", idx);

    smev_event_t evt = {
        .topic = item.topic,
        .size  = item.size
    };
    evt.data = (item.size > 0) ?
#if SMEV_USE_HEAP
        (item.size <= SMEV_EVENT_DATA_SIZE ? item.inline_data : item.heap_data) :
#else
        item.inline_data :
#endif
        SMEV_NULL;

    /* dispatch 不加锁：handler 内可能调用 smev_pub_to，会再次获取锁，非递归锁会死锁 */
    dispatch_to_actor(actor, &evt);

#if SMEV_USE_HEAP
    heap_maybe_reset();
#endif
    return 0;
}

int smev_actor_once(smev_actor_t *actor)
{
    if (!s_inited || actor == SMEV_NULL || !actor->enabled) return -1;
    return do_actor_once(actor);
}

void smev_actor_run(smev_actor_t *actor)
{
    if (!s_inited || actor == SMEV_NULL) return;
    s_running = true;
    while (s_running && actor->enabled) {
        if (smev_actor_once(actor) != 0) {
            smev_port_idle();
        }
    }
}

int smev_once(void)
{
    if (!s_inited || !s_running) return -1;
    if (s_actor_count == 0) return -2;

    /* 轮询：从 s_last_actor 开始找有事件的 actor */
    for (uint8_t n = 0; n < s_actor_count; n++) {
        uint8_t i = (s_last_actor + n) % s_actor_count;
        smev_actor_t *a = s_actor_list[i];
        if (!a->enabled || s_actor_count_arr[i] == 0) continue;
        s_last_actor = (i + 1) % s_actor_count;
        return do_actor_once(a);
    }
    return -3;
}

void smev_run(void)
{
    s_running = true;
    while (s_running) {
        if (smev_once() != 0) {
            smev_port_idle();
        }
    }
}

/* ==================== 状态机 ==================== */
void smev_sm_init(smev_sm_t *sm, smev_priority_t priority)
{
    if (sm == SMEV_NULL || s_actor_count >= SMEV_MAX_SM) return;
    memset(sm, 0, sizeof(smev_sm_t));
    sm->super.priority = priority;
    sm->super.index    = s_actor_count;
    sm->super.mode     = SMEV_MODE_SM;
    sm->super.enabled  = false;
    sm->state          = smev_state_top;
    sm->parent_state   = SMEV_NULL;
    s_actor_list[s_actor_count++] = &sm->super;
}

void smev_sm_start(smev_sm_t *sm, smev_state_fn state_init)
{
    if (sm == SMEV_NULL) return;
    sm->state = state_init;
    sm->super.enabled = true;
    /* 启动时先进入初始状态；若初始状态在 ENTER 中发生 TRAN，
       需要补发目标状态的 ENTER，确保 UI/资源正确创建。 */
    (void)sm->state(sm, &s_evt_table[SMEV_EVT_ENTER]);
    if (!sm->super.enabled) return;

    /* 支持启动阶段连续初始迁移（如 init -> running）。 */
    uint8_t guard = 0;
    while (sm->state != state_init && guard < SMEV_HSM_NEST_DEPTH && sm->super.enabled) {
        smev_state_fn next = sm->state;
        (void)next(sm, &s_evt_table[SMEV_EVT_ENTER]);
        state_init = next;
        guard++;
    }
}

void smev_sm_stop(smev_sm_t *sm)
{
    if (sm == SMEV_NULL) return;

    if (sm->state != smev_state_top) {
        smev_state_fn t = sm->state;
        smev_state_fn s = smev_state_top;

        smev_port_critical_enter();
        while (t != s) {
            if (HSM_TRIG(sm, t, SMEV_EVT_EXIT) == SMEV_RET_HANDLED) {
                (void)HSM_TRIG(sm, t, SMEV_EVT_NULL);
            }
            t = sm->state;
        }
        sm->state = smev_state_top;
        smev_port_critical_exit();
    }

    sm->super.enabled = false;
}

void smev_sm_set_parent(smev_sm_t *sm, smev_state_fn parent)
{
    if (sm != SMEV_NULL) sm->parent_state = parent;
}

smev_ret_t smev_tran(smev_sm_t *me, smev_state_fn target)
{
    if (me == SMEV_NULL) return SMEV_RET_NULL;
    me->state = target;
    return SMEV_RET_TRAN;
}

smev_ret_t smev_super(smev_sm_t *me, smev_state_fn super)
{
    if (me == SMEV_NULL) return SMEV_RET_NULL;
    me->state = super;
    return SMEV_RET_SUPER;
}

smev_ret_t smev_state_top(smev_sm_t *me, const smev_event_t *e)
{
    (void)me;
    (void)e;
    return SMEV_RET_NULL;
}

/* ==================== Reactor ==================== */
void smev_reactor_init(smev_reactor_t *r, smev_priority_t priority)
{
    if (r == SMEV_NULL || s_actor_count >= SMEV_MAX_SM) return;
    memset(r, 0, sizeof(smev_reactor_t));
    r->super.priority = priority;
    r->super.index    = s_actor_count;
    r->super.mode     = SMEV_MODE_REACTOR;
    r->super.enabled  = false;
    r->handler        = SMEV_NULL;
    s_actor_list[s_actor_count++] = &r->super;
}

void smev_reactor_start(smev_reactor_t *r, smev_event_handler handler)
{
    if (r == SMEV_NULL) return;
    r->handler = handler;
    r->super.enabled = true;
}

/* ==================== 订阅 ==================== */
void smev_sub(smev_actor_t *actor, smev_topic_t topic)
{
    if (actor == SMEV_NULL || s_sub_table == SMEV_NULL || topic >= s_topic_max) return;
    if (actor->index >= s_actor_count) return;
    uint8_t idx = SMEV_TOPIC_IDX(topic);
    if (idx >= 2) return;  /* sub_mask 仅支持 topic 0..63 */
    actor->sub_mask[idx] |= SMEV_TOPIC_BIT(topic);
    s_sub_table[topic] |= (1u << actor->index);
}

void smev_unsub(smev_actor_t *actor, smev_topic_t topic)
{
    if (actor == SMEV_NULL || s_sub_table == SMEV_NULL || topic >= s_topic_max) return;
    if (actor->index >= s_actor_count) return;
    uint8_t idx = SMEV_TOPIC_IDX(topic);
    if (idx >= 2) return;
    actor->sub_mask[idx] &= ~SMEV_TOPIC_BIT(topic);
    s_sub_table[topic] &= ~(1u << actor->index);
}

/* ==================== 发布 ==================== */
int smev_pub(smev_topic_t topic, const void *data, uint16_t size)
{
    if (!s_inited || s_sub_table == SMEV_NULL || topic >= s_topic_max) return -1;
    if (s_sub_table[topic] == 0) return -2;
    smev_port_critical_enter();
    for (uint8_t i = 0; i < s_actor_count; i++) {
        if (!actor_subscribed(s_actor_list[i], topic)) continue;
        if (!actor_queue_push(i, topic, data, size)) {
            smev_port_critical_exit();
            return -3;
        }
    }
    smev_port_critical_exit();
    return 0;
}

int smev_pub_to(smev_actor_t *target, smev_topic_t topic, const void *data, uint16_t size)
{
    if (!s_inited || target == SMEV_NULL) return -1;
    if (target->index >= s_actor_count) return -4;  /* target 非已注册 actor */
    smev_port_critical_enter();
    bool ok = actor_queue_push(target->index, topic, data, size);
    smev_port_critical_exit();
    return ok ? 0 : -3;
}

void smev_pub_topic(smev_topic_t topic)
{
    smev_pub(topic, SMEV_NULL, 0);
}

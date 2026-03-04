/*
 * SMEV - State Machine + Event
 * 参考 EventOS Nano 实现，支持：
 *   - 状态切换（含 HSM 层次状态机）
 *   - 事件冒泡（子状态未处理时向父状态传递）
 *   - 定向发布（可指定接收对象）
 *   - Reactor（无状态事件处理）
 *   - 可变长度事件数据（堆分配）
 */

#ifndef SMEV_H__
#define SMEV_H__

#include "smev_config.h"
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ==================== 基础类型 ==================== */
typedef uint16_t smev_topic_t;
typedef uint8_t  smev_priority_t;

/* 状态处理返回值 */
typedef enum smev_ret {
    SMEV_RET_NULL = 0,
    SMEV_RET_HANDLED,   /* 已处理，不冒泡、不跳转 */
    SMEV_RET_BUBBLE,    /* 未处理，向父状态冒泡 */
    SMEV_RET_SUPER,     /* 到超状态（HSM 用，Event_Null 时返回此表示父状态） */
    SMEV_RET_TRAN,      /* 状态跳转 */
} smev_ret_t;

/* 事件结构 */
typedef struct smev_event {
    smev_topic_t topic;
    void       *data;
    uint16_t    size;
} smev_event_t;

/* 状态处理函数类型 */
struct smev_sm;
typedef smev_ret_t (*smev_state_fn)(struct smev_sm *me, const smev_event_t *e);

/* Reactor 事件处理函数类型 */
struct smev_reactor;
typedef void (*smev_event_handler)(struct smev_reactor *me, const smev_event_t *e);

/* 内置事件（用于 Enter/Exit/Init） */
enum {
    SMEV_EVT_NULL = 0,
    SMEV_EVT_ENTER,
    SMEV_EVT_EXIT,
    SMEV_EVT_INIT,
    SMEV_EVT_USER,
};

/* ==================== Actor 基类 ==================== */
typedef enum smev_actor_mode {
    SMEV_MODE_REACTOR = 0,
    SMEV_MODE_SM      = 1,
} smev_actor_mode_t;

typedef struct smev_actor {
    smev_priority_t   priority;
    uint8_t           index;
    smev_actor_mode_t mode;
    uint32_t          sub_mask[2];
    bool              enabled;
} smev_actor_t;

/* ==================== 状态机 ==================== */
typedef struct smev_sm {
    smev_actor_t    super;
    smev_state_fn   state;
    smev_state_fn   parent_state;  /* 用于冒泡；HSM 中通过 Event_Null + SUPER 获取超状态 */
} smev_sm_t;

/* ==================== Reactor ==================== */
typedef struct smev_reactor {
    smev_actor_t       super;
    smev_event_handler handler;
} smev_reactor_t;

/* ==================== 框架 API ==================== */
void smev_init(void);
void smev_sub_init(uint32_t *sub_table, smev_topic_t topic_max);
void smev_run(void);
void smev_stop(void);

/* 状态机 */
void smev_sm_init(smev_sm_t *sm, smev_priority_t priority);
void smev_sm_start(smev_sm_t *sm, smev_state_fn state_init);
void smev_sm_stop(smev_sm_t *sm);
void smev_sm_set_parent(smev_sm_t *sm, smev_state_fn parent);

/* 状态转换宏 */
#define SMEV_TRAN(target)  smev_tran((smev_sm_t *)me, (smev_state_fn)(target))
#define SMEV_SUPER(super)  smev_super((smev_sm_t *)me, (smev_state_fn)(super))
smev_ret_t smev_tran(smev_sm_t *me, smev_state_fn target);
smev_ret_t smev_super(smev_sm_t *me, smev_state_fn super);
smev_ret_t smev_state_top(smev_sm_t *me, const smev_event_t *e);

/* Reactor */
void smev_reactor_init(smev_reactor_t *r, smev_priority_t priority);
void smev_reactor_start(smev_reactor_t *r, smev_event_handler handler);

/* 订阅（actor 可为 smev_sm_t* 或 smev_reactor_t*，首成员为 smev_actor_t） */
void smev_sub(smev_actor_t *actor, smev_topic_t topic);
void smev_unsub(smev_actor_t *actor, smev_topic_t topic);
#define SMEV_SUB(actor, topic)    smev_sub((smev_actor_t*)(actor), topic)
#define SMEV_UNSUB(actor, topic)  smev_unsub((smev_actor_t*)(actor), topic)

/* 发布（支持可变长数据，超过 SMEV_EVENT_DATA_SIZE 时从堆分配） */
int  smev_pub(smev_topic_t topic, const void *data, uint16_t size);
int  smev_pub_to(smev_actor_t *target, smev_topic_t topic, const void *data, uint16_t size);
void smev_pub_topic(smev_topic_t topic);
#define SMEV_PUB_TO(actor, topic, data, size) smev_pub_to((smev_actor_t*)(actor), topic, data, size)

/* 单步执行（全局：轮询所有 actor） */
int smev_once(void);

/* 单 actor 运行：仅处理该 actor 队列中的事件，可在线程内单独调用 */
int smev_actor_once(smev_actor_t *actor);
void smev_actor_run(smev_actor_t *actor);
#define SMEV_SM_RUN(sm)       smev_actor_run((smev_actor_t*)(sm))
#define SMEV_REACTOR_RUN(r)   smev_actor_run((smev_actor_t*)(r))

/* ==================== 移植接口 ==================== */
void smev_port_critical_enter(void);
void smev_port_critical_exit(void);
void smev_port_idle(void);

#ifdef __cplusplus
}
#endif

#endif

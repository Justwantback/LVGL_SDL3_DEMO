/*
 * SMEV - State Machine + Event (参考 EventOS Nano 设计)
 * 支持：状态切换、事件冒泡、定向发布、HSM、Reactor、可变长事件数据
 */

#ifndef SMEV_CONFIG_H__
#define SMEV_CONFIG_H__

#define SMEV_MAX_SM           8
#define SMEV_MAX_TOPIC       64
#define SMEV_EVENT_QUEUE_SIZE 32   /* 全局队列（smev_run 用） */
#define SMEV_ACTOR_QUEUE_SIZE 8   /* 每个 actor 独立队列大小（smev_actor_run 用） */
#define SMEV_HSM_NEST_DEPTH   4

/* 小事件内联大小，不超过此值则用栈内数据 */
#define SMEV_EVENT_DATA_SIZE  64

/* 可变长事件：启用堆，超过 SMEV_EVENT_DATA_SIZE 时从堆分配 */
#define SMEV_USE_HEAP         1
#if SMEV_USE_HEAP
#define SMEV_HEAP_SIZE        4096
#endif

#endif

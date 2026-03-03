/*
 * Logic - 业务逻辑模块
 * 独立业务线程 + 业务状态机，定时向 UI 发送事件
 */

#ifndef LOGIC_H__
#define LOGIC_H__

int logic_start(void);
void logic_stop(void);

#endif

#include "eventos.h"
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

// 静态互斥锁，用于临界区保护
static CRITICAL_SECTION g_eos_critical;

static eos_u32_t eos_get_time(void)
{
    return (eos_u32_t)GetTickCount();
}

void eos_port_critical_enter(void)
{
    EnterCriticalSection(&g_eos_critical);
}

void eos_port_critical_exit(void)
{
    LeaveCriticalSection(&g_eos_critical);
}

void eos_port_assert(eos_u32_t error_id)
{
    printf("------------------------------------\n");
    printf("ASSERT >>> Module: EventOS Nano, ErrorId: %d.\n", error_id);
    printf("------------------------------------\n");

    while (1) {
        Sleep(100);
    }
}

static eos_u32_t eos_time_bkp = 0;
void eos_hook_idle(void)
{
#if (EOS_USE_TIME_EVENT != 0)
    if (eos_time_bkp == 0) {
        eos_time_bkp = eos_get_time();
        Sleep(1);
        return;
    }

    eos_u32_t system_time = eos_get_time();

    if (system_time >= eos_time_bkp) {
        for (eos_u32_t i = 0; i < (system_time - eos_time_bkp); i ++) {
            eos_tick();
        }
        eos_time_bkp = system_time;
    }
    // TODO 此处需要处理时间溢出情况。
#endif

    Sleep(1);
}

void eos_hook_start(void)
{
    // 初始化临界区
    InitializeCriticalSection(&g_eos_critical);
}

void eos_hook_stop(void)
{
    // 删除临界区
    DeleteCriticalSection(&g_eos_critical);
}
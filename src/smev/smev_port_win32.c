/*
 * SMEV Win32 移植
 */

#include "smev.h"
#if defined(_WIN32)
#include <windows.h>

static CRITICAL_SECTION s_critical;
static bool s_critical_inited;

void smev_port_critical_enter(void)
{
    if (!s_critical_inited) {
        InitializeCriticalSection(&s_critical);
        s_critical_inited = true;
    }
    EnterCriticalSection(&s_critical);
}

void smev_port_critical_exit(void)
{
    LeaveCriticalSection(&s_critical);
}

void smev_port_idle(void)
{
    Sleep(1);
}
#endif

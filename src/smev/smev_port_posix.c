/*
 * SMEV POSIX 线程移植
 */

#include "smev.h"
#if !defined(_WIN32)
#include <pthread.h>
#include <unistd.h>

static pthread_mutex_t s_critical = PTHREAD_MUTEX_INITIALIZER;

void smev_port_critical_enter(void)
{
    (void)pthread_mutex_lock(&s_critical);
}

void smev_port_critical_exit(void)
{
    (void)pthread_mutex_unlock(&s_critical);
}

void smev_port_idle(void)
{
    usleep(1000);
}
#endif

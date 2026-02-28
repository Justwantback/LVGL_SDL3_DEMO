#ifndef __UI_EVENTS_H__
#define __UI_EVENTS_H__



#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
// STATUS BAR EVENTS
extern uint32_t UI_EVENT_TIME_UPDATE;
extern uint32_t UI_EVENT_WIFI_LEVEL_UPDATE;
extern uint32_t UI_EVENT_LTE_LEVEL_UPDATE;
extern uint32_t UI_EVENT_BATTERY_LEVEL_UPDATE;
extern uint32_t UI_EVENT_BATTERY_CHARGING_UPDATE;

// Initialize custom UI events
void ui_events_init(void);



#ifdef __cplusplus
}
#endif

#endif


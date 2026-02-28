#include "ui_events.h"
#include "ui_cfg.h"
#include "lvgl/lvgl.h"

// STATUS BAR EVENTS
uint32_t UI_EVENT_TIME_UPDATE;
uint32_t UI_EVENT_WIFI_LEVEL_UPDATE;
uint32_t UI_EVENT_LTE_LEVEL_UPDATE;
uint32_t UI_EVENT_BATTERY_LEVEL_UPDATE;
uint32_t UI_EVENT_BATTERY_CHARGING_UPDATE;


void ui_events_init(void)
{
    // Register custom events to LVGL system
    UI_EVENT_TIME_UPDATE             = lv_event_register_id();
    UI_EVENT_WIFI_LEVEL_UPDATE       = lv_event_register_id();
    UI_EVENT_LTE_LEVEL_UPDATE        = lv_event_register_id();
    UI_EVENT_BATTERY_LEVEL_UPDATE    = lv_event_register_id();
    UI_EVENT_BATTERY_CHARGING_UPDATE = lv_event_register_id();
}







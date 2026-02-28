#include "ui_events.h"
#include "ui_cfg.h"
#include "lvgl/lvgl.h"

// STATUS BAR EVENTS
uint32_t UI_EVENT_TIME_UPDATE;
uint32_t UI_EVENT_WIFI_LEVEL_UPDATE;
uint32_t UI_EVENT_LTE_LEVEL_UPDATE;
uint32_t UI_EVENT_BATTERY_LEVEL_UPDATE;
uint32_t UI_EVENT_BATTERY_CHARGING_UPDATE; 

// stash event source timer & event_source_functions
typedef struct ui_events_source{
    uint32_t event_id;
    void (*event_source_function)(void);
    
}ui_events_source_t;

void ui_events_init(void)
{
    // Register custom events to LVGL system
    UI_EVENT_TIME_UPDATE             = lv_event_register_id();
    UI_EVENT_WIFI_LEVEL_UPDATE       = lv_event_register_id();
    UI_EVENT_LTE_LEVEL_UPDATE        = lv_event_register_id();
    UI_EVENT_BATTERY_LEVEL_UPDATE    = lv_event_register_id();
    UI_EVENT_BATTERY_CHARGING_UPDATE = lv_event_register_id();
}


ui_events_source_t *ui_events_source_create(void)
{
    
}




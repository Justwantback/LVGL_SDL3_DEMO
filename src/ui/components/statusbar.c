#include "statusbar.h"
#include <stdio.h>
#include <stdlib.h>
#include "../ui_params.h"
#include "../ui_events.h"
#include "lvgl/lvgl.h"
#include "../ui_cfg.h"


// resource definitions
static const char *WIFI_ICONS[] = {
    UI_RES_PATH UI_RES_IMG_WIFI_0, UI_RES_PATH UI_RES_IMG_WIFI_1, UI_RES_PATH UI_RES_IMG_WIFI_2, UI_RES_PATH UI_RES_IMG_WIFI_3, UI_RES_PATH UI_RES_IMG_WIFI_4
};
static const char *LTE_ICONS[] = {
    UI_RES_PATH UI_RES_IMG_LTE_0, UI_RES_PATH UI_RES_IMG_LTE_1, UI_RES_PATH UI_RES_IMG_LTE_2, UI_RES_PATH UI_RES_IMG_LTE_3, UI_RES_PATH UI_RES_IMG_LTE_4, UI_RES_PATH UI_RES_IMG_LTE_5
};

static const char *BAT_ICONS[] = {
    UI_RES_PATH UI_RES_IMG_BAT_0, UI_RES_PATH UI_RES_IMG_BAT_1, UI_RES_PATH UI_RES_IMG_BAT_2, UI_RES_PATH UI_RES_IMG_BAT_3, UI_RES_PATH UI_RES_IMG_BAT_4
};

static const char *BAT_CHARGING_ICONS[] = {
    UI_RES_PATH UI_RES_IMG_BAT_CHARGING_0, UI_RES_PATH UI_RES_IMG_BAT_CHARGING_1, UI_RES_PATH UI_RES_IMG_BAT_CHARGING_2, UI_RES_PATH UI_RES_IMG_BAT_CHARGING_3, UI_RES_PATH UI_RES_IMG_BAT_CHARGING_4
};


enum {
    WIFI_LEVEL_MIN = 0,
    WIFI_LEVEL_MAX = 4,
    LTE_LEVEL_MIN = 0,
    LTE_LEVEL_MAX = 5,
    BAT_LEVEL_MIN = 0,
    BAT_LEVEL_MAX = 4
};

static const char *pick_icon_src(const char *file_src, const char *fallback_symbol)
{
#ifndef DEBUG_FILE_ICON
    return file_src;
#else
    (void)fallback_symbol;
    FILE *f = fopen(file_src, "rb");
    if (f != NULL) {
        fclose(f);
        printf("[statusbar] Loaded icon from file: %s\n", file_src);
        return file_src;
    }

    printf("[statusbar] Icon file not found, fallback to symbol. file=%s\n", file_src);
    return fallback_symbol;
#endif
}

static int clamp_level_range(int level, int min_level, int max_level)
{
    if (level < min_level) return min_level;
    if (level > max_level) return max_level;
    return level;
}


static void on_wifi_level_update(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target(e);
    int *level_ptr = (int*)lv_event_get_param(e);
    ui_statusbar_t *statusbar = (ui_statusbar_t *)lv_event_get_user_data(e);
    if (!obj || !statusbar) return;

    int level = clamp_level_range(statusbar->states.wifi_level, WIFI_LEVEL_MIN, WIFI_LEVEL_MAX);
    if (level_ptr) {
        level = clamp_level_range(*level_ptr, WIFI_LEVEL_MIN, WIFI_LEVEL_MAX);
    }
    if (statusbar->states.wifi_level != level) {
        statusbar->states.wifi_level = level;
    }
    int icon_max = (int)(sizeof(WIFI_ICONS) / sizeof(WIFI_ICONS[0])) - 1;
    int icon_index = clamp_level_range(statusbar->states.wifi_level, 0, icon_max);
    lv_image_set_src(obj, pick_icon_src(WIFI_ICONS[icon_index], LV_SYMBOL_WIFI));
}

static void on_lte_level_update(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target(e);
    int *level_ptr = (int*)lv_event_get_param(e);
    ui_statusbar_t *statusbar = (ui_statusbar_t *)lv_event_get_user_data(e);
    if (!obj || !statusbar) return;

    int level = clamp_level_range(statusbar->states.lte_level, LTE_LEVEL_MIN, LTE_LEVEL_MAX);
    if (level_ptr) {
        level = clamp_level_range(*level_ptr, LTE_LEVEL_MIN, LTE_LEVEL_MAX);
    }
    if (statusbar->states.lte_level != level) {
        statusbar->states.lte_level = level;
    }
    int icon_max = (int)(sizeof(LTE_ICONS) / sizeof(LTE_ICONS[0])) - 1;
    int icon_index = clamp_level_range(statusbar->states.lte_level, 0, icon_max);
    lv_image_set_src(obj, pick_icon_src(LTE_ICONS[icon_index], LV_SYMBOL_BARS));
}

// process battery level when not charging
static void on_battery_level_update(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target(e);
    ui_event_param_bat_t *p = (ui_event_param_bat_t *)lv_event_get_param(e);
    ui_statusbar_t *statusbar = (ui_statusbar_t *)lv_event_get_user_data(e);
    if (!obj || !statusbar) return;

    if (p) {
        int new_level = clamp_level_range((int)p->level, BAT_LEVEL_MIN, BAT_LEVEL_MAX);
        statusbar->states.battery_level = new_level;
        statusbar->states.battery_charging = p->is_charging;
    } else {
        statusbar->states.battery_level = clamp_level_range(statusbar->states.battery_level, BAT_LEVEL_MIN, BAT_LEVEL_MAX);
    }

    if (!statusbar->states.battery_charging) {
        lv_image_set_src(obj, pick_icon_src(BAT_ICONS[statusbar->states.battery_level], LV_SYMBOL_BATTERY_FULL));
    }
}

static void on_battery_charging_timer(lv_timer_t *timer)
{
    ui_statusbar_t *statusbar = lv_obj_get_user_data(timer);
    if (!statusbar || !statusbar->battery_icon || !lv_obj_is_valid(statusbar->battery_icon)) {
        if (statusbar) {
            statusbar->battery_anim_timer = NULL;
        }
        lv_timer_delete(timer);
        return;
    }

    if (!statusbar->states.battery_charging) {
        lv_image_set_src(statusbar->battery_icon, pick_icon_src(BAT_ICONS[statusbar->states.battery_level], LV_SYMBOL_BATTERY_FULL));
        lv_timer_delete(timer);
        statusbar->battery_anim_timer = NULL;
        return;
    }

    int icon_count = (int)(sizeof(BAT_CHARGING_ICONS) / sizeof(BAT_CHARGING_ICONS[0]));
    lv_image_set_src(statusbar->battery_icon, pick_icon_src(BAT_CHARGING_ICONS[statusbar->battery_anim_index], LV_SYMBOL_CHARGE));
    statusbar->battery_anim_index = (statusbar->battery_anim_index + 1) % icon_count;
}

// process battery charging when charging, play all 5 charging icons in sequence(change icon index every 500ms)
static void on_battery_charging_update(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_target(e);
    ui_event_param_bat_t *p = (ui_event_param_bat_t *)lv_event_get_param(e);
    ui_statusbar_t *statusbar = (ui_statusbar_t *)lv_event_get_user_data(e);
    if (!obj || !statusbar) return;

    if (p) {
        statusbar->states.battery_charging = p->is_charging;
        statusbar->states.battery_level = clamp_level_range((int)p->level, BAT_LEVEL_MIN, BAT_LEVEL_MAX);
    }

    if (statusbar->states.battery_charging) {
        if (!statusbar->battery_anim_timer) {
            statusbar->battery_anim_index = statusbar->states.battery_level;
            statusbar->battery_anim_timer = lv_timer_create(on_battery_charging_timer, 500, statusbar);
        }
        statusbar->battery_anim_index = clamp_level_range(
            statusbar->battery_anim_index,
            0,
            (int)(sizeof(BAT_CHARGING_ICONS) / sizeof(BAT_CHARGING_ICONS[0])) - 1
        );
        lv_image_set_src(obj, pick_icon_src(BAT_CHARGING_ICONS[statusbar->battery_anim_index], LV_SYMBOL_CHARGE));
    } else {
        if (statusbar->battery_anim_timer) {
            lv_timer_delete(statusbar->battery_anim_timer);
            statusbar->battery_anim_timer = NULL;
        }
        lv_image_set_src(obj, pick_icon_src(BAT_ICONS[statusbar->states.battery_level], LV_SYMBOL_BATTERY_FULL));
    }
}


/* --- 容器收到事件时转发给对应 icon（desktop 父→子转发只到 statusbar 容器） --- */
static void statusbar_cont_forward_event(lv_event_t *e)
{
    ui_statusbar_t *statusbar = (ui_statusbar_t *)lv_event_get_user_data(e);
    if (!statusbar || !statusbar->wifi_icon || !statusbar->lte_icon || !statusbar->battery_icon) return;

    uint32_t code = lv_event_get_code(e);
    void *param = lv_event_get_param(e);

    if (code == UI_EVENT_WIFI_LEVEL_UPDATE) {
        lv_obj_send_event(statusbar->wifi_icon, code, param);
    } else if (code == UI_EVENT_LTE_LEVEL_UPDATE) {
        lv_obj_send_event(statusbar->lte_icon, code, param);
    } else if (code == UI_EVENT_BATTERY_LEVEL_UPDATE || code == UI_EVENT_BATTERY_CHARGING_UPDATE) {
        lv_obj_send_event(statusbar->battery_icon, code, param);
    }
}

/* --- 清理用户数据 --- */
static void on_statusbar_obj_delete(lv_event_t * e)
{
    ui_statusbar_t *statusbar = (ui_statusbar_t *)lv_event_get_user_data(e);
    if (statusbar) {
        if (statusbar->battery_anim_timer) {
            lv_timer_delete(statusbar->battery_anim_timer);
            statusbar->battery_anim_timer = NULL;
        }
        free(statusbar);
    }
}


ui_statusbar_t *ui_statusbar_create(lv_obj_t *parent)
{
    ui_statusbar_t *statusbar = (ui_statusbar_t *)ui_component_create(parent, sizeof(ui_statusbar_t));
    if (!statusbar) return NULL;
    statusbar->battery_anim_timer = NULL;
    statusbar->battery_anim_index = 0;

    /* 将 statusbar 实例绑定到容器，以便随容器销毁时释放内存 */
    lv_obj_add_event_cb(ui_component_get_container(statusbar), on_statusbar_obj_delete, LV_EVENT_DELETE, statusbar);

    lv_obj_t *cont = ui_component_get_container(statusbar);

    statusbar->wifi_icon = lv_image_create(cont);
    statusbar->lte_icon = lv_image_create(cont);
    statusbar->battery_icon = lv_image_create(cont);

    return statusbar;
}

ui_statusbar_data_t ui_statusbar_get_default_data(void)
{
    ui_statusbar_data_t data = {0};
    data.height = UI_PRESET_STATUSBAR_HEIGHT;
    data.bg_color = UI_PRESET_STATUSBAR_BG_COLOR;
    data.bg_opa = UI_PRESET_STATUSBAR_BG_OPA;
    data.text_color = 0xFFFFFF;
    data.left_space = UI_PRESET_STATUSBAR_PADDING_X;
    data.right_space = UI_PRESET_STATUSBAR_PADDING_X;
    return data;
}

ui_statusbar_icon_state_t ui_statusbar_get_default_icon_state(void)
{
    ui_statusbar_icon_state_t state = {0};
    state.wifi_level = 0;
    state.lte_level = 0;
    state.battery_level = 0;
    state.battery_charging = false;
    return state;
}

int ui_statusbar_init(ui_statusbar_t *statusbar, ui_statusbar_data_t *data, ui_statusbar_icon_state_t *icon_state)
{
    if(!statusbar)
        return -1;
    
    if(data)
        statusbar->data = *((ui_statusbar_data_t*)data);
    else
        statusbar->data = ui_statusbar_get_default_data();

    if(icon_state)
        statusbar->states = *icon_state;
    else
        statusbar->states = ui_statusbar_get_default_icon_state();

    statusbar->states.wifi_level = clamp_level_range(statusbar->states.wifi_level, WIFI_LEVEL_MIN, WIFI_LEVEL_MAX);
    statusbar->states.lte_level = clamp_level_range(statusbar->states.lte_level, LTE_LEVEL_MIN, LTE_LEVEL_MAX);
    statusbar->states.battery_level = clamp_level_range(statusbar->states.battery_level, BAT_LEVEL_MIN, BAT_LEVEL_MAX);

    // use statusbar_data_t variables for container
    lv_obj_t *cont = ui_component_get_container(statusbar);
    lv_obj_set_size(cont, lv_pct(100), statusbar->data.height);
    lv_obj_set_style_bg_color(cont, lv_color_hex(statusbar->data.bg_color), 0);
    lv_obj_set_style_bg_opa(cont, (lv_opa_t)statusbar->data.bg_opa, 0);
    lv_obj_set_style_pad_left(cont, statusbar->data.left_space, 0);
    lv_obj_set_style_pad_right(cont, statusbar->data.right_space, 0);
    lv_obj_set_style_border_width(cont, 0, 0);
    lv_obj_set_style_radius(cont, 0, 0);
    

    lv_obj_set_style_pad_column(cont, 0, 0);
    lv_obj_set_style_pad_row(cont, 0, 0);
    lv_obj_remove_flag(cont, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollbar_mode(cont, LV_SCROLLBAR_MODE_OFF);

    /* 容器订阅事件并转发给对应 icon（配合 desktop 父→子转发） */
    lv_obj_add_event_cb(cont, statusbar_cont_forward_event, UI_EVENT_WIFI_LEVEL_UPDATE, statusbar);
    lv_obj_add_event_cb(cont, statusbar_cont_forward_event, UI_EVENT_LTE_LEVEL_UPDATE, statusbar);
    lv_obj_add_event_cb(cont, statusbar_cont_forward_event, UI_EVENT_BATTERY_LEVEL_UPDATE, statusbar);
    lv_obj_add_event_cb(cont, statusbar_cont_forward_event, UI_EVENT_BATTERY_CHARGING_UPDATE, statusbar);

    /* 1. Time Widget (预留) */
    // lv_label_set_text(statusbar->time_label, "00:00");
    // lv_obj_set_style_text_color(statusbar->time_label, lv_color_hex(statusbar->data.text_color), 0);
    // lv_obj_add_event_cb(statusbar->time_label, on_time_update, UI_EVENT_TIME_UPDATE, NULL);

    /* 2. Wifi Widget */
    lv_image_set_src(
        statusbar->wifi_icon,
        pick_icon_src(
            WIFI_ICONS[clamp_level_range(statusbar->states.wifi_level, 0, (int)(sizeof(WIFI_ICONS) / sizeof(WIFI_ICONS[0])) - 1)],
            LV_SYMBOL_WIFI
        )
    );
    lv_obj_set_style_image_recolor(statusbar->wifi_icon, lv_color_hex(statusbar->data.text_color), 0);
    lv_obj_add_event_cb(statusbar->wifi_icon, on_wifi_level_update, UI_EVENT_WIFI_LEVEL_UPDATE, statusbar);

    /* 3. LTE Widget */
    lv_image_set_src(
        statusbar->lte_icon,
        pick_icon_src(
            LTE_ICONS[clamp_level_range(statusbar->states.lte_level, 0, (int)(sizeof(LTE_ICONS) / sizeof(LTE_ICONS[0])) - 1)],
            LV_SYMBOL_BARS
        )
    );
    lv_obj_set_style_image_recolor(statusbar->lte_icon, lv_color_hex(statusbar->data.text_color), 0);
    lv_obj_add_event_cb(statusbar->lte_icon, on_lte_level_update, UI_EVENT_LTE_LEVEL_UPDATE, statusbar);

    /* 4. Battery Widget */
    int battery_icon_index = clamp_level_range(
        statusbar->states.battery_level,
        0,
        (int)(sizeof(BAT_ICONS) / sizeof(BAT_ICONS[0])) - 1
    );
    int battery_charging_icon_index = clamp_level_range(
        statusbar->states.battery_level,
        0,
        (int)(sizeof(BAT_CHARGING_ICONS) / sizeof(BAT_CHARGING_ICONS[0])) - 1
    );
    lv_image_set_src(
        statusbar->battery_icon,
        statusbar->states.battery_charging
            ? pick_icon_src(BAT_CHARGING_ICONS[battery_charging_icon_index], LV_SYMBOL_CHARGE)
            : pick_icon_src(BAT_ICONS[battery_icon_index], LV_SYMBOL_BATTERY_FULL)
    );
    lv_obj_set_style_image_recolor(statusbar->battery_icon, lv_color_hex(statusbar->data.text_color), 0);
    lv_obj_add_event_cb(statusbar->battery_icon, on_battery_level_update, UI_EVENT_BATTERY_LEVEL_UPDATE, statusbar);
    lv_obj_add_event_cb(statusbar->battery_icon, on_battery_charging_update, UI_EVENT_BATTERY_CHARGING_UPDATE, statusbar);

    /* 固定位置：WIFI、LTE 居左，电池居右 */
    lv_obj_align(statusbar->wifi_icon, LV_ALIGN_LEFT_MID, statusbar->data.left_space, 0);
    lv_obj_align_to(statusbar->lte_icon, statusbar->wifi_icon, LV_ALIGN_OUT_RIGHT_MID, UI_PRESET_STATUSBAR_ICON_GAP, 0);
    lv_obj_align(statusbar->battery_icon, LV_ALIGN_RIGHT_MID, -(int32_t)statusbar->data.right_space, 0);

    return 0;
}


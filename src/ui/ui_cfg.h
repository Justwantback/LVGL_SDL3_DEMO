#ifndef __UI_CFG_H__
#define __UI_CFG_H__

// UI Ret Definitions
#define UI_RET_OK                           0
#define UI_RET_BASE                         (-10000)
#define UI_RET_ERR_INVALID_PARAM            (UI_RET_BASE - 1)
#define UI_RET_ERR_MALLOC_FAILED            (UI_RET_BASE - 2)
#define UI_RET_ERR_CREATE_DISPLAY_FAILED    (UI_RET_BASE - 3)
#define UI_RET_ERR_CREATE_SCREEN_FAILED     (UI_RET_BASE - 4)
#define UI_RET_ERR_CREATE_LAUNCHER_FAILED   (UI_RET_BASE - 5)
#define UI_RET_ERR_SWITCH_PAGE_FAILED       (UI_RET_BASE - 6)
#define UI_RET_ERR_INIT_PAGES_FAILED        (UI_RET_BASE - 7)
#define UI_RET_ERR_INIT_TIMERS_FAILED       (UI_RET_BASE - 8)

// UI Resource Path
#ifdef _WIN32
#define UI_RES_PATH                 "../res/"
#define UI_RES_IMG_STATUSBAR_PATH   "statusbar/"
#define UI_RES_IMG_TRANSACTION_PATH "transaction/"
#define UI_RES_IMG_BG_PATH          "background/"
#define UI_RES_IMG_ADV_PATH         "adv/"
#define UI_RES_IMG_BUTTON_PATH     "button/"
#define UI_RES_IMG_PROMPT_PATH     "prompt/"
#else
#define UI_RES_PATH                 ""
#define UI_RES_IMG_STATUSBAR_PATH   ""
#define UI_RES_IMG_TRANSACTION_PATH ""
#define UI_RES_IMG_BG_PATH          ""
#define UI_RES_IMG_ADV_PATH         ""
#define UI_RES_IMG_BUTTON_PATH      ""
#define UI_RES_IMG_PROMPT_PATH     ""
#endif

// Wifi Icons
#define UI_RES_IMG_WIFI_0   UI_RES_IMG_STATUSBAR_PATH "wifi_0.bmp"
#define UI_RES_IMG_WIFI_1   UI_RES_IMG_STATUSBAR_PATH "wifi_1.bmp"
#define UI_RES_IMG_WIFI_2   UI_RES_IMG_STATUSBAR_PATH "wifi_2.bmp"
#define UI_RES_IMG_WIFI_3   UI_RES_IMG_STATUSBAR_PATH "wifi_3.bmp"
#define UI_RES_IMG_WIFI_4   UI_RES_IMG_STATUSBAR_PATH "wifi_4.bmp"

// LTE Icons
#define UI_RES_IMG_LTE_0   UI_RES_IMG_STATUSBAR_PATH "lte_0.bmp"
#define UI_RES_IMG_LTE_1   UI_RES_IMG_STATUSBAR_PATH "lte_1.bmp"
#define UI_RES_IMG_LTE_2   UI_RES_IMG_STATUSBAR_PATH "lte_2.bmp"
#define UI_RES_IMG_LTE_3   UI_RES_IMG_STATUSBAR_PATH "lte_3.bmp"
#define UI_RES_IMG_LTE_4   UI_RES_IMG_STATUSBAR_PATH "lte_4.bmp"
#define UI_RES_IMG_LTE_5   UI_RES_IMG_STATUSBAR_PATH "lte_5.bmp"

// Battery Icons
#define UI_RES_IMG_BAT_0   UI_RES_IMG_STATUSBAR_PATH "bat_0.bmp"
#define UI_RES_IMG_BAT_1   UI_RES_IMG_STATUSBAR_PATH "bat_1.bmp"
#define UI_RES_IMG_BAT_2   UI_RES_IMG_STATUSBAR_PATH "bat_2.bmp"
#define UI_RES_IMG_BAT_3   UI_RES_IMG_STATUSBAR_PATH "bat_3.bmp"
#define UI_RES_IMG_BAT_4   UI_RES_IMG_STATUSBAR_PATH "bat_4.bmp"

// Battery Charging Icon
#define UI_RES_IMG_BAT_CHARGING_0 UI_RES_IMG_STATUSBAR_PATH "bat_cg_0.bmp"
#define UI_RES_IMG_BAT_CHARGING_1 UI_RES_IMG_STATUSBAR_PATH "bat_cg_1.bmp"
#define UI_RES_IMG_BAT_CHARGING_2 UI_RES_IMG_STATUSBAR_PATH "bat_cg_2.bmp"
#define UI_RES_IMG_BAT_CHARGING_3 UI_RES_IMG_STATUSBAR_PATH "bat_cg_3.bmp"
#define UI_RES_IMG_BAT_CHARGING_4 UI_RES_IMG_STATUSBAR_PATH "bat_cg_4.bmp"
#define UI_RES_IMG_BAT_NULL       UI_RES_IMG_STATUSBAR_PATH "bat_null.bmp"

// Bluetooth Icons
#define UI_RES_IMG_BT_ON   UI_RES_IMG_STATUSBAR_PATH "bt_1.bmp"
#define UI_RES_IMG_BT_OFF  UI_RES_IMG_STATUSBAR_PATH "bt_0.bmp"

// Card Icons
#define UI_RES_IMG_CARD_INSERT  UI_RES_IMG_STATUSBAR_PATH "card_insert.bmp"

// Background Images
#define UI_RES_IMG_DESKTOP_BG_PATH UI_RES_PATH UI_RES_IMG_BG_PATH   "bg_desktop.bmp"
#define UI_RES_IMG_BELOW_BG_PATH UI_RES_PATH UI_RES_IMG_BG_PATH     "bg_below.bmp"

// Amount Input Page - Button Icons (Cancel/Delete/Enter)
#define UI_RES_IMG_BTN_CANCEL  UI_RES_PATH UI_RES_IMG_BUTTON_PATH "btn_cancel.bmp"
#define UI_RES_IMG_BTN_DELETE  UI_RES_PATH UI_RES_IMG_BUTTON_PATH "btn_clear.bmp"   /* Delete 使用 btn_clear */
#define UI_RES_IMG_BTN_ENTER   UI_RES_PATH UI_RES_IMG_BUTTON_PATH "btn_enter.bmp"


// Transaction Method Select - Card/QR/Scan icons
#define UI_RES_IMG_TRANS_CARD  UI_RES_PATH UI_RES_IMG_TRANSACTION_PATH "CARD.bmp"
#define UI_RES_IMG_TRANS_QR    UI_RES_PATH UI_RES_IMG_TRANSACTION_PATH "QR.bmp"
#define UI_RES_IMG_TRANS_SCAN  UI_RES_PATH UI_RES_IMG_TRANSACTION_PATH "SCAN.bmp"

// AD Rotation Images
#define UI_RES_IMG_ADV_0 UI_RES_PATH UI_RES_IMG_ADV_PATH "adv_maxstore.bmp"
#define UI_RES_IMG_ADV_1 UI_RES_PATH UI_RES_IMG_ADV_PATH "adv_nebula.bmp"
#define UI_RES_IMG_ADV_2 UI_RES_PATH UI_RES_IMG_ADV_PATH "adv_pos.bmp"
#define UI_RES_IMG_ADV_3 UI_RES_PATH UI_RES_IMG_ADV_PATH "adv_slogan.bmp"

// Prompt Page - 图标资源 (res/prompt/)
#define UI_RES_IMG_PROMPT_SUCCESS  UI_RES_PATH UI_RES_IMG_PROMPT_PATH "prompt_success.bmp"
#define UI_RES_IMG_PROMPT_ERROR    UI_RES_PATH UI_RES_IMG_PROMPT_PATH "prompt_error.bmp"
#define UI_RES_IMG_PROMPT_PROCESS  UI_RES_PATH UI_RES_IMG_PROMPT_PATH "prompt_process.bmp"

#define GLOBAL_BG_COLOR  0xE9F5FE
#define GLOBAL_BG_OPA    255




#endif

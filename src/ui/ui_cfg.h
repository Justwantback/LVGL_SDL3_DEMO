#ifndef __UI_CFG_H__
#define __UI_CFG_H__

// UI Ret Definitions
#define UI_RET_OK                   0
#define UI_RET_BASE                 10000
#define UI_RET_ERR_INVALID_PARAM    (UI_RET_BASE - UI_RET_BASE)
#define UI_RET_ERR_MALLOC_FAILED    (UI_RET_BASE - UI_RET_BASE)

// UI Resource Path
#ifdef _WIN32
#define UI_RES_PATH         "res/"
#else
#define UI_RES_PATH         ""
#endif

// Wifi Icons
#define UI_RES_IMG_WIFI_0   "wifi_0.bmp"
#define UI_RES_IMG_WIFI_1   "wifi_1.bmp"
#define UI_RES_IMG_WIFI_2   "wifi_2.bmp"
#define UI_RES_IMG_WIFI_3   "wifi_3.bmp"
#define UI_RES_IMG_WIFI_4   "wifi_4.bmp"

// LTE Icons
#define UI_RES_IMG_LTE_0   "lte_0.bmp"
#define UI_RES_IMG_LTE_1   "lte_1.bmp"
#define UI_RES_IMG_LTE_2   "lte_2.bmp"
#define UI_RES_IMG_LTE_3   "lte_3.bmp"
#define UI_RES_IMG_LTE_4   "lte_4.bmp"
#define UI_RES_IMG_LTE_5   "lte_5.bmp"

#define UI_RES_IMG_LTE_ERR_0 "lte_err_0.bmp"
#define UI_RES_IMG_LTE_ERR_1 "lte_err_1.bmp"
#define UI_RES_IMG_LTE_ERR_2 "lte_err_2.bmp"
#define UI_RES_IMG_LTE_ERR_3 "lte_err_3.bmp"
#define UI_RES_IMG_LTE_ERR_4 "lte_err_4.bmp"
#define UI_RES_IMG_LTE_ERR_5 "lte_err_5.bmp"

// Battery Icons
#define UI_RES_IMG_BAT_0   "bat_0.bmp"
#define UI_RES_IMG_BAT_1   "bat_1.bmp"
#define UI_RES_IMG_BAT_2   "bat_2.bmp"
#define UI_RES_IMG_BAT_3   "bat_3.bmp"
#define UI_RES_IMG_BAT_4   "bat_4.bmp"

// Battery Charging Icon
#define UI_RES_IMG_BAT_CHARGING_0 "bat_cg_0.bmp"
#define UI_RES_IMG_BAT_CHARGING_1 "bat_cg_1.bmp"
#define UI_RES_IMG_BAT_CHARGING_2 "bat_cg_2.bmp"
#define UI_RES_IMG_BAT_CHARGING_3 "bat_cg_3.bmp"
#define UI_RES_IMG_BAT_CHARGING_4 "bat_cg_4.bmp"

// Bluetooth Icons
#define UI_RES_IMG_BT_ON   "bt_on.bmp"
#define UI_RES_IMG_BT_OFF  "bt_off.bmp"

// Card Icons
#define UI_RES_IMG_CARD_INSERT "card_insert.bmp"




#endif

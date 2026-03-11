---
name: add-new-page
description: Add new UI pages following the LVGL_SDL3_Demo interface framework. Generates DISP/UPDATE events, page ID, data/param structs, and page implementation. Use when adding a new page, creating a new screen, or extending the UI with a new view.
---

# 添加新建页面

按 LVGL_SDL3_Demo 现有页面实现接口框架，生成事件（DISP/UPDATE）、页面 ID、data/param 定义及页面实现骨架。

## 前置条件

- 项目使用 `ui_page_t` + `ui_page_ops_t` 接口
- 事件在 `app_events.h` 定义，由 `ui_launcher.c` 订阅并分发
- 页面在 `src/ui/pages/` 下，每页有 `.c` + `.h`

## 新建页面清单

添加新页面 `PAGE_NAME`（如 `settings`）时，需修改/新建以下内容：

| 序号 | 文件 | 操作 |
|------|------|------|
| 1 | `include/app_events.h` | 添加 `EVT_UI_DISP_PAGE_NAME`、`EVT_UI_UPDATE_PAGE_NAME` |
| 2 | `src/ui/pages/page.h` | 添加 `UI_PAGE_ID_PAGE_NAME` |
| 3 | `src/ui/pages/page_name.h` | 新建：`data_t`、`param_t`、声明 |
| 4 | `src/ui/pages/page_name.c` | 新建：实现 `init`/`update`/`on_disp_event`/`deinit`/`destroy` |
| 5 | `src/ui/ui_launcher.c` | 添加 include、SMEV_SUB、case 分支、`init_pages` 注册 |

## 命名约定

- 页面名：`page_name`（小写+下划线，如 `amount_input`、`func_menu`）
- 事件：`EVT_UI_DISP_PAGE_NAME`、`EVT_UI_UPDATE_PAGE_NAME`（全大写+下划线）
- 类型：`ui_page_name_page_data_t`、`ui_page_name_page_param_t`、`ui_page_name_page_t`

## 主屏 vs 副屏

- **主屏**：`ui_launcher_switch_main_screen_page`，在 `main_scr` 上
- **副屏**：`ui_launcher_switch_sub_screen_page`，在 `sub_scr` 上（如广告轮播）

新建页面时需明确是主屏还是副屏，并在 `ui_launcher_init_pages` 中挂到对应 screen。

## 快速步骤

1. **事件**：在 `app_events.h` 的 `EVT_UI_DISP_MAX` 前插入 `EVT_UI_DISP_PAGE_NAME`、`EVT_UI_UPDATE_PAGE_NAME`
2. **ID**：在 `page.h` 的 `ui_page_id` 中插入 `UI_PAGE_ID_PAGE_NAME`，保持 `UI_PAGE_ID_MAX` 在最后
3. **数据**：新建 `page_name.h`，定义 `ui_page_name_page_data_t`（init 用）、`ui_page_name_page_param_t`（update 用）、`ui_page_name_page_get_default_data()`
4. **实现**：新建 `page_name.c`，实现 `ui_page_ops_t` 五个回调及 `ui_page_name_page_create`
5. **注册**：在 `ui_launcher.c` 中 include、SMEV_SUB、case 分支、`ui_launcher_init_pages` 中 `ui_xxx_page_create` 并赋给 `global_ui_pages[UI_PAGE_ID_xxx]`

## 模板与示例

详见 [reference.md](reference.md)。

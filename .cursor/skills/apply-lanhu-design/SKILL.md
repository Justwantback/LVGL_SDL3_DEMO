---
name: apply-lanhu-design
description: Applies Lanhu design specs to LVGL pages. Strict rules: follow design exactly, no color blocks for images, no missing elements; icon+text must be laid out side-by-side, never overlap; buttons must use res/button/ resources; if local image not found, ask user for confirmation—never substitute. Requires MCP server check first; uses res/ images only when Lanhu data is read; uses input_box for input areas. If Lanhu data cannot be read, exit immediately. Use when applying Lanhu design to a page or converting design mockup to LVGL UI.
---

# 将蓝湖设计应用到 LVGL 页面

根据用户提供的蓝湖 UI 设计链接，将设计图应用到指定页面。**先检查 MCP server 状态**；能正常读取蓝湖数据时，从 `res/` 查找图片资源并应用设计；**无法直接读取蓝湖设计数据时，直接退出当前指令的执行，不再进行功能添加或其它任何处理**。使用与设计稿相近的 LVGL 字体，输入区域使用 `input_box` 控件。

## 设计应用强制规则（必须遵守）

应用页面时**严格按照图片设计**执行，以下规则不可违反：

1. **不得使用色块替代图片**：设计稿中的图片/图标元素必须使用真实图片资源（`lv_img` + `res/` 路径），禁止用纯色块、矩形、背景色等替代。
2. **不得缺少元素**：设计稿中的每个元素（文本、图片、图标、按钮、输入框等）都必须实现，不得遗漏。
3. **缺失图片必须二次确认**：若某元素在 `res/` 及其子目录中**未能找到本地图片资源**，必须：
   - 列出该缺失元素及所需图片信息
   - **询问用户进行二次确认**（如：是否已有该图片需指定路径、是否需用户提供后再继续等）
   - **不得自行以其它替代方式添加**（如色块、占位图、省略该元素等）
4. **图标与文字不得叠加**：设计图中图标与文字共同显示的部分（如按钮操作提示文字+图标），必须分开布局，**不得将文字叠加到图标上**；使用 Flex 或独立容器，按设计稿顺序并排摆放图标与文字。
5. **严格按照设计图布局**：UI 布局必须严格依照设计稿的坐标、尺寸、间距、对齐方式执行，不得自行调整或简化。
6. **按钮使用 res/button 资源**：设计稿中的按钮（如取消、确认、删除、清除等）必须使用 `res/button/` 下的图片资源（如 `btn_cancel.bmp`、`btn_enter.bmp`、`btn_clear.bmp`），通过 `UI_RES_IMG_BTN_*` 宏引用；禁止用色块、LVGL 符号或其它目录的图片替代按钮图标。
7. **元素背景色禁止遗漏**：设计稿中每个具有背景色的元素（容器、卡片、徽章、按钮、输入框等）必须设置对应的背景色（`lv_obj_set_style_bg_color` / `bg_opa`），不得省略或使用默认透明色；透明背景需显式设置 `LV_OPA_TRANSP`。
8. **完成后必须校验**：实现完成后，必须对照设计图逐项检查：元素位置、尺寸、颜色、字体、图片、**背景色**是否与设计稿一致，发现偏差需立即修正。
9. **圆角值严格按照设计图**：设计图中每个元素的圆角值（border-radius）必须严格按照设计稿中的数值设置，使用 `lv_obj_set_style_radius` 或对应样式属性；不得自行估算或使用默认值替代。

## 前置条件

- 用户提供：蓝湖设计链接、目标页面（如 `amount_input.c` 或页面路径）
- 项目使用 LVGL + `ui_page_t` 框架，图片在 `res/` 下

## 工作流程

### 0. 检查 MCP Server 状态（必须先执行）

- **先检查**：尝试调用蓝湖 MCP 工具（如 `lanhu_get_designs`、`lanhu_get_pages`）或访问 `http://localhost:8000/health` 检查服务是否正常
- **如正常**：继续执行步骤 1，使用蓝湖 MCP 工具读取链接数据
- **如不正常**：提示用户重启 MCP server：
  - 本地运行：在 `lanhu-mcp` 目录下执行 `python lanhu_mcp_server.py` 或 `quickstart.bat` / `quickstart.sh`
  - Docker：`docker-compose restart lanhu-mcp`
  - 重启后重试步骤 0
- **如经重试仍无法正常读取蓝湖数据**：**直接退出当前指令的执行**，不再进行功能添加或其它任何处理（不读取 `res/`、不引用图片、不进行布局实现等）

### 1. 获取设计稿信息

- **优先**使用蓝湖 MCP 工具（`lanhu_get_designs`、`lanhu_get_pages`、`lanhu_get_ai_analyze_design_result` 等）读取蓝湖链接数据
- 若无 MCP 或 MCP 不可用，可尝试 `mcp_web_fetch` 获取蓝湖链接页面内容
- **若链接需登录或无法直接获取蓝湖设计数据**：**直接退出当前指令的执行**，不再进行功能添加或其它任何处理
- 成功读取后，提取：画布尺寸、元素位置/尺寸、颜色、字体大小、图片资源名、输入框区域

### 2. 字体映射

设计稿字号（pt）→ LVGL 字体（优先使用已启用的 Montserrat）：

| 设计稿 pt | LVGL 字体 |
|-----------|-----------|
| 8–12      | `&lv_font_montserrat_14` |
| 14–18     | `&lv_font_montserrat_14` |
| 19–21     | `&lv_font_montserrat_20` |
| 22–24     | `&lv_font_montserrat_22` |
| 25–36     | `&lv_font_montserrat_22` |
| 37–56     | `&lv_font_montserrat_48` |

当前 `lv_conf.h` 已启用：14、20、22、48。若需其他字号，需在 `lv_conf.h` 中启用对应 `LV_FONT_MONTSERRAT_xx`。

### 3. 图片资源查找

- **前置条件**：仅当步骤 0、1 中**已成功读取到蓝湖设计数据**时，才执行本步骤
- **若未能读取蓝湖数据**：跳过本步骤，不引用 `res/` 下的任何图片资源
- 在 `res/` 及其子目录（如 `statusbar/`、`transaction/`、`background/`、`adv/`、`button/`）中查找设计稿中的图片
- 路径格式：`UI_RES_PATH` + 子目录 + 文件名（如 `UI_RES_IMG_BUTTON_PATH "btn_cancel.bmp"`）
- **若未找到**：列出缺失图片及对应元素，**询问用户进行二次确认**（是否已有、需指定路径、或需用户提供），**暂停**直到用户确认；**不得**用色块、占位图或其它方式自行替代
- 用户确认后，继续应用设计

### 4. 输入区域 → input_box

设计稿中**明显为输入内容**的区域（如金额、IP、文本输入框）必须使用 `input_box`：

```c
#include "components/input_box/input_box.h"

ui_input_box_t *input_box = ui_input_box_create(cont);
ui_input_box_data_t data = ui_input_box_get_default_data();
data.height = 48;           /* 按设计稿高度 */
data.width = 200;           /* 按设计稿宽度，0 表示 100% */
data.text_font = &lv_font_montserrat_22;
data.text_color = 0x000000;
data.input_type = INPUT_TYPE_NUMCHAR;  /* 或 INPUT_TYPE_NUM、INPUT_TYPE_IP */
data.max_len = 32;
strncpy(data.placeholder, "0.00", sizeof(data.placeholder) - 1);
ui_input_box_init(input_box, &data);
```

### 5. 应用设计到页面

- 按设计稿布局创建 LVGL 对象（`lv_obj_t`、`lv_label_create`、`lv_img_create` 等）
- 设置位置、尺寸、颜色、字体、图片路径
- 输入区域统一用 `input_box`，其余用 `lv_label`、`lv_img` 等
- **图片元素**：必须用 `lv_img` + 真实图片路径，禁止用色块替代
- **完整性**：设计稿中每个元素都必须实现，不得遗漏
- **图标+文字**：图标与文字共同显示时（如按钮提示），用 Flex 或独立容器并排布局，不得将文字叠加在图标上

### 6. 布局校验（必须执行）

完成实现后，对照设计图进行校验：

- **位置**：各元素 x/y 是否与设计稿 margin、left、top 对应
- **尺寸**：width、height 是否与设计稿一致
- **颜色**：文本、背景、边框颜色是否与 rgba/hex 一致
- **背景色**：每个有背景的元素是否已设置背景色，无遗漏
- **圆角**：各元素 radius 是否与设计稿 border-radius 一致
- **字体**：字号是否按字体映射表正确选用
- **图片**：图标/图片是否正确引用，无遗漏或替代

发现偏差需立即修正，确保布局与设计图一一对应。

## 资源路径参考

见 `src/ui/ui_cfg.h`：

- `UI_RES_PATH`：根路径（Windows 下为 `../res/`）
- `UI_RES_IMG_STATUSBAR_PATH`、`UI_RES_IMG_BUTTON_PATH`、`UI_RES_IMG_BG_PATH` 等
- **按钮**：`res/button/`，使用 `UI_RES_IMG_BTN_CANCEL`、`UI_RES_IMG_BTN_ENTER`、`UI_RES_IMG_BTN_DELETE`（即 `btn_clear.bmp`）等
- 图片格式：`.bmp`（项目常用）

## 缺失图片时的处理

（仅当已成功读取蓝湖数据并执行了图片资源查找时适用）

1. 列出缺失图片及对应元素：`res/xxx/yyy.bmp` 等，说明该图片用于哪个设计元素
2. **询问用户进行二次确认**：请用户确认是否已有该图片、需指定路径，或需用户提供后再继续
3. **不得自行替代**：在用户确认前，不得用色块、占位图或其它方式替代，不得跳过该元素
4. 用户确认已添加或提供后，再继续应用设计

## Additional resources

- 字体与 input_box 详细用法见 [reference.md](reference.md)
- 新建页面框架见 [add-new-page](../add-new-page/SKILL.md)

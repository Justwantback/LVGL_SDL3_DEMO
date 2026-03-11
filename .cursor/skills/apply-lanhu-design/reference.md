# 蓝湖设计应用参考

## LVGL 字体对照表

设计稿常用字号与 LVGL Montserrat 对应关系（px 近似）：

| 设计稿字号 | 近似 px | LVGL 字体 | 备注 |
|------------|---------|-----------|------|
| 10pt       | 13      | lv_font_montserrat_14 | 小号正文 |
| 12pt       | 16      | lv_font_montserrat_14 | |
| 14pt       | 19      | lv_font_montserrat_14 | 默认 |
| 16pt       | 21      | lv_font_montserrat_20 | |
| 18pt       | 24      | lv_font_montserrat_20 | |
| 20pt       | 27      | lv_font_montserrat_22 | |
| 22pt       | 29      | lv_font_montserrat_22 | |
| 24pt       | 32      | lv_font_montserrat_22 | |
| 36pt       | 48      | lv_font_montserrat_48 | 大号标题/金额 |
| 48pt       | 64      | lv_font_montserrat_48 | |

启用更多字体：在 `include/lv_conf.h` 中设置 `LV_FONT_MONTSERRAT_xx 1`，并确保对应 `.c` 已加入编译。

## input_box 使用示例

### 基本创建与初始化

```c
#include "components/input_box/input_box.h"

/* 在 page init 中 */
ui_input_box_t *input_box = ui_input_box_create(cont);
ui_input_box_data_t data = ui_input_box_get_default_data();

data.height = 48;
data.width = 240;                    /* 0 表示 lv_pct(100) */
data.bg_color = 0xFFFFFF;
data.text_color = 0x000000;
data.text_font = &lv_font_montserrat_22;
data.input_type = INPUT_TYPE_NUMCHAR;  /* 数字+字符 */
data.max_len = 32;
data.min_len = 1;
strncpy(data.placeholder, "请输入", sizeof(data.placeholder) - 1);

ui_input_box_init(input_box, &data);
```

### 输入类型

| input_type        | 用途           |
|-------------------|----------------|
| INPUT_TYPE_NUM    | 纯数字         |
| INPUT_TYPE_NUMCHAR| 数字+字符      |
| INPUT_TYPE_IP     | IP 地址        |

### 常用 API

```c
ui_input_box_set_text(input_box, "0.00");
const char *text = ui_input_box_get_text(input_box);
ui_input_box_clear(input_box);
ui_input_box_delete(input_box);  /* 销毁 */
```

### 布局示例（Flex）

```c
lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN);
lv_obj_set_flex_align(cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

lv_obj_t *input_cont = ui_component_get_container((ui_component_t *)input_box);
lv_obj_set_width(input_cont, 200);
```

## res/ 目录结构

```
res/
├── statusbar/     # 状态栏图标 wifi, lte, bat, bt 等
├── transaction/  # 交易相关
├── background/   # 背景图 bg_desktop.bmp, bg_below.bmp
├── adv/          # 广告轮播图
├── button/       # 按钮图标 btn_cancel.bmp, btn_clear.bmp, btn_enter.bmp
└── prompt/       # 提示页图标 prompt_success.bmp, prompt_error.bmp, prompt_info.bmp
```

图片路径拼接示例：

```c
#define MY_IMG_PATH UI_RES_PATH UI_RES_IMG_BUTTON_PATH "my_icon.bmp"
lv_img_set_src(img, MY_IMG_PATH);
```

## 颜色格式

设计稿常用 rgba 或 hex，LVGL 使用 `lv_color_hex(0xRRGGBB)`：

```c
lv_obj_set_style_bg_color(obj, lv_color_hex(0xE9F5FE), 0);
lv_obj_set_style_text_color(label, lv_color_hex(0x444F60), 0);
```

## 蓝湖设计信息提取要点

从蓝湖页面或导出中提取：

1. **画布**：宽度、高度（用于适配）
2. **文本**：内容、字号(pt)、颜色、位置
3. **图片**：切图文件名、位置、尺寸
4. **输入框**：位置、尺寸、占位符、输入类型（数字/IP/文本）
5. **按钮/图标**：位置、尺寸、背景色、图标路径

若无法直接解析蓝湖链接，可请用户提供：
- 设计稿截图 + 标注说明
- 或导出的 JSON/标注文档

#ifndef __GUI_OBJ_STYLE_H
#define __GUI_OBJ_STYLE_H

#include "ui.h"
#include "../../middle/linklist/linklist.h"

struct ui_obj_t;

// 样式类型
enum
{
	UI_STYLE_TYLE_TEXT,
	UI_STYLE_TYLE_IMG,
	UI_STYLE_TYLE_ICON,
};
typedef uint32_t ui_style_type_t;

// 样式
typedef struct ui_style_base_t
{
	ui_style_type_t type;
	LinkList_Item_t ListItem;
}ui_style_base_t;

// 文本样式
typedef struct ui_style_text_t
{
	ui_style_type_t type;
	LinkList_Item_t ListItem;
	ui_area_align_t align;
	ui_point_t off;
	char* text;
	uint16_t color;
	uint8_t size;
}ui_style_text_t;

// 图片样式
typedef struct ui_style_img_t
{
	ui_style_type_t type;
	LinkList_Item_t ListItem;
	ui_area_align_t align;
	ui_point_t off;
    char *path;
}ui_style_img_t;

// 图标样式
typedef struct ui_style_icon_t
{
	ui_style_type_t type;
	LinkList_Item_t ListItem;
	ui_area_align_t align;
	ui_point_t off;
    uint8_t *icon;
	uint16_t color;
	uint8_t width;
	uint8_t height;
}ui_style_icon_t;


// 对象样式
typedef struct ui_style_t
{
	LinkList_t style_list;
    uint16_t  bg_color;
}ui_style_t;


// 对象样式绘画
void ui_obj_style_draw_cb(struct ui_obj_t* obj);
// 对象添加样式
void ui_obj_style_del(struct ui_obj_t* obj);
void ui_obj_style_init(struct ui_obj_t* obj);
void ui_obj_style_set_bg_color(struct ui_obj_t* obj, uint16_t color);
ui_style_text_t *ui_obj_style_add_text(struct ui_obj_t* obj, char *text,uint8_t size, uint16_t color,ui_area_align_t align, int x, int y);
ui_style_img_t  *ui_obj_style_add_img(struct ui_obj_t* obj, char *path, ui_area_align_t align, int x, int y);
ui_style_icon_t *ui_obj_style_add_icon(struct ui_obj_t* obj, uint8_t *icon, uint8_t width, uint8_t height, uint16_t color, ui_area_align_t align, int x, int y);
// 样式设置
void ui_style_text_set_text (ui_style_text_t *style_text, char *text);
void ui_style_text_set_color(ui_style_text_t *style_text, uint16_t color);
void ui_style_text_set_size (ui_style_text_t *style_text, uint8_t size);
void ui_style_text_set_pos  (ui_style_text_t *style_text, ui_area_align_t align, int x, int y);
void ui_style_icon_set_icon (ui_style_icon_t *style_icon, uint8_t *icon, uint8_t width, uint8_t height);
void ui_style_icon_set_color(ui_style_icon_t *style_icon, uint16_t color);
void ui_style_icon_set_pos  (ui_style_icon_t *style_icon, ui_area_align_t align, int x, int y);
void ui_style_img_set_path(ui_style_img_t *img, char *path);
void ui_style_img_set_pos (ui_style_img_t *img, ui_area_align_t align, int x, int y);











#endif











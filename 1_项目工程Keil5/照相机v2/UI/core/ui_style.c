#include "ui_style.h"
#include "../../../middle/malloc/malloc.h"
#include "../../../system/debug.h"


/* 
 * @brief  对象样式绘画回调函数
 * @param  obj：对象
 * @return 无
 */
void ui_obj_style_draw_cb(ui_obj_t* obj)
{
    ui_area_t show_area, obj_area;
	LinkList_Item_t *ListItem;
	ui_style_base_t *base;
	
	// 获取对象区域和显示区域
	if(ui_obj_get_show_area(obj, &show_area) != true) return;
	area_copy(&ui_draw_dev.area, &show_area);
	ui_obj_get_area(obj, &obj_area);
	
	// 绘制背景
    ui_draw_dev.color = obj->style->bg_color;
    ui_draw_fill_rect(&ui_draw_dev, show_area.x1, show_area.y1, show_area.x2, show_area.y2); 
	
	// 绘制样式
	if(&obj->style->style_list == NULL) return;
	// 遍历样式链表
	List_HeadFor(&obj->style->style_list, ListItem)
	{
		base = List_GetOwner(ListItem);
		switch(base->type)
		{
		case UI_STYLE_TYLE_TEXT:
		{
			ui_style_text_t *style_text = (ui_style_text_t*)base;
			ui_draw_dev.color = style_text->color;
			ui_draw_text_area_align(&ui_draw_dev, style_text->text, style_text->size, 
					&obj_area, style_text->align, style_text->off.x, style_text->off.y);
			break;
		}
		case UI_STYLE_TYLE_IMG:
		{
			ui_style_img_t *style_img = (ui_style_img_t*)base;
			ui_draw_dev.color = obj->style->bg_color;
			ui_draw_bmp_area_algin(&ui_draw_dev, style_img->path,
					&obj_area, style_img->align,style_img->off.x, style_img->off.y);
			break;
		}
		case UI_STYLE_TYLE_ICON:
		{
			ui_style_icon_t *style_icon = (ui_style_icon_t*)base;
			ui_draw_dev.color = style_icon->color;
			ui_draw_bitmap_area_algin(&ui_draw_dev, style_icon->icon,style_icon->width, style_icon->height,
						&obj_area, style_icon->align,style_icon->off.x, style_icon->off.y);
			break;
		}
		default:  
		{
			printf("[error] ui_obj_style_draw_cb样式类型错误\n");
			break;
		}
		}
	}
}

/* 
 * @brief  初始化obj样式
 * @param  obj：对象
 * @return 无
 */
void ui_obj_style_init(ui_obj_t* obj)
{
	obj->style = mymalloc(sizeof(LinkList_t));
	if(obj->style == NULL)
	{
		printf("[error] ui_obj_style_init 内存分配失败\n");
	}
	
	list_init(&obj->style->style_list);
}

/* 
 * @brief  清除obj样式
 * @param  obj：对象
 * @return 无
 */
void ui_obj_style_del(ui_obj_t* obj)
{
	LinkList_Item_t *ListItem;
	void *temp;
	
	List_TailFor(&obj->style->style_list, ListItem)
	{
		temp = List_GetOwner(ListItem);
		myfree(temp);
	}
	
	myfree(obj->style);
}

/* 
 * @brief  设置obj背景颜色
 * @param  obj：对象
 * @return 无
 */
void ui_obj_style_set_bg_color(ui_obj_t* obj, uint16_t color)
{
	if(obj == NULL)
	{
		printf("[error] ui_obj_style_set_bg_color 传入的是空指针\n");
		return;
	}
    obj->style->bg_color = color;
}

/* 
 * @brief  添加文本样式
 * @param  obj：对象
 * @param  text：文本
 * @param  size：文本大小
 * @param  color：文本颜色
 * @return 文本样式
 */
ui_style_text_t *ui_obj_style_add_text(ui_obj_t* obj, 
		char *text, uint8_t size, uint16_t color, 
		ui_area_align_t align, int x, int y)
{	
	
	// 分配内存
	ui_style_text_t *text_style = mymalloc( sizeof(ui_style_text_t));
	if(text_style == NULL)
	{
		printf("[error] ui_obj_style_add_text 分配内存失败\n");
		return NULL;
	}
	
	// 设置样式
    text_style->text = mymalloc(strlen(text));
	sprintf(text_style->text, "%s", text);
    text_style->color = color;
    text_style->size = size;
	text_style->align = align;
	text_style->off.x = x;
    text_style->off.y = y;
	
	// 添加到链表
	text_style->type = UI_STYLE_TYLE_TEXT;
	List_InitListItem(&text_style->ListItem);
	List_SetOwner(&text_style->ListItem, text_style);
	list_tail_add(&obj->style->style_list, &text_style->ListItem);
	
	return text_style;
}

/* 
 * @brief  添加图标样式
 * @param  obj：对象
 * @param  icon：图标
 * @param  width, height：图标的宽度和高度
 * @param  color：图标颜色
 * @return 图标样式
 */
ui_style_icon_t *ui_obj_style_add_icon(ui_obj_t* obj, 
		uint8_t *icon, uint8_t width, uint8_t height, uint16_t color, 
		ui_area_align_t align, int x, int y)
{
	
	// 分配内存
	ui_style_icon_t *icon_style = mymalloc( sizeof(ui_style_icon_t));
	if(icon_style == NULL)
	{
		printf("[error] ui_obj_style_add_icon 分配内存失败\n");
		return NULL;
	}
	
	// 设置样式
    icon_style->icon = icon;
	icon_style->color = color;
	icon_style->width = width;
	icon_style->height = height;
	icon_style->align = align;
	icon_style->off.x = x;
    icon_style->off.y = y;
	
	// 添加到链表
	icon_style->type = UI_STYLE_TYLE_ICON;
	List_InitListItem(&icon_style->ListItem);
	List_SetOwner(&icon_style->ListItem, icon_style);
	list_tail_add(&obj->style->style_list, &icon_style->ListItem);
	
	return icon_style;
}

/* 
 * @brief  添加图片样式
 * @param  obj：对象
 * @param  img_path：图片路径
 * @return 图片样式
 */
ui_style_img_t *ui_obj_style_add_img(ui_obj_t* obj, 
			char *img_path, 
			ui_area_align_t align, int x, int y)
{

	// 分配内存
	ui_style_img_t *img_style = mymalloc( sizeof(ui_style_img_t));
	if(img_style == NULL)
	{
		printf("[error] ui_obj_style_add_icon 分配内存失败\n");
		return NULL;
	}
	
	// 设置样式
	img_style->path = mymalloc(strlen(img_path));
	sprintf(img_style->path, "%s", img_path);
	img_style->align = align;
	img_style->off.x = x;
    img_style->off.y = y;
	
	// 添加到链表
	img_style->type = UI_STYLE_TYLE_IMG;
	List_InitListItem(&img_style->ListItem);
	List_SetOwner(&img_style->ListItem, img_style);
	list_tail_add(&obj->style->style_list, &img_style->ListItem);
	
	return img_style;
}









void ui_style_text_set_text(ui_style_text_t * style_text, char *text)
{
    if(style_text == NULL)
	{
		printf("[error] ui_obj_style_add_text\n");
		return;
	}
	
	myfree(style_text->text);
	style_text->text = mymalloc(strlen(text));
	sprintf(style_text->text, "%s", text);
}
void ui_style_text_set_color(ui_style_text_t * style_text, uint16_t color)
{
    if(style_text == NULL)
	{
		printf("[error] ui_style_text_set_color\n");
        return;
	}
		
    style_text->color = color;
}

void ui_style_text_set_size(ui_style_text_t * style_text, uint8_t size)
{
    if(style_text == NULL)
	{
		printf("[error] ui_style_text_set_size\n");
        return;
	}
		
    style_text->size = size;
}

void ui_style_text_set_pos(ui_style_text_t * style_text, ui_area_align_t align, int x, int y)
{
    if(style_text == NULL)
	{
		printf("[error] ui_style_text_set_pos\n");
        return;
	}
    style_text->off.x = x;
    style_text->off.y = y;
	style_text->align = align;
}



/*----------------------------------
				icon
----------------------------------*/
void ui_style_icon_set_icon(ui_style_icon_t * style_icon, uint8_t *icon, uint8_t width, uint8_t height)
{
    if(style_icon == NULL)
	{
		printf("[error] ui_style_icon_set_icon\n");
        return;
	}
    style_icon->icon = icon;
	style_icon->width = width;
	style_icon->height = height;
}


void ui_style_icon_set_color(ui_style_icon_t * style_icon, uint16_t color)
{
    if(style_icon == NULL)
	{
		printf("[error] ui_style_icon_set_color\n");
        return;
	}
		
	style_icon->color = color;
}

void ui_style_icon_set_pos(ui_style_icon_t * style_icon, ui_area_align_t align, int x, int y)
{
    if(style_icon == NULL)
	{
		printf("[error] ui_style_icon_set_pos\n");
        return;
	}

    style_icon->off.x = x;
    style_icon->off.y = y;
	style_icon->align = align;
}
/*----------------------------------
				img
----------------------------------*/
void ui_style_img_set_path(ui_style_img_t * img, char *path)
{
    if(img == NULL)
	{
		printf("[error] ui_style_img_set_path\n");
        return;
	}
	myfree(img->path);
	img->path = mymalloc(strlen(path));
	sprintf(img->path, "%s", path);
}

void ui_style_img_set_pos(ui_style_img_t * img, ui_area_align_t align, int x, int y)
{
    if(img == NULL)
	{
		printf("[error] ui_style_img_set_pos\n");
        return;
	}
    img->off.x = x;
    img->off.y = y;
	img->align = align;
}




















#include "ui_obj.h"
#include "../../../middle/malloc/malloc.h"
#include "../../../system/debug.h"


/******************************************************************************************
 *                                     对象
 *****************************************************************************************/
/*
 * @brief  创建对象
 * @param  parent：父对象
 * @return 创建的对象
 */
ui_obj_t* ui_obj_create(ui_obj_t * parent)
{
    ui_obj_t *obj;

    if(parent == NULL)
	{
		printf("[error] ui_obj_create\n");
        return NULL;
	}
	
	// 创建对象
    obj = mymalloc(sizeof(ui_obj_t));
	if(obj == NULL )
	{
		printf("[error] ui_obj_create\n");
        return NULL;
	}
    memset(obj, 0x00, sizeof(ui_obj_t));
	
	// 设置对象位置
    obj->width = 100;
    obj->height = 100;
    obj->offx = 0;
    obj->offy = 0;
	obj->scool_y = 0;
	obj->scool_x = 0;
	
	// 设置对象属性
	ui_obj_style_init(obj);
	ui_obj_style_set_bg_color(obj, parent->style->bg_color);
	ui_obj_set_draw(obj, ui_obj_style_draw_cb);
	
	// 添加到对象树
	obj->screen = obj->parent->screen;
    obj->parent = parent;
    if(parent->children == NULL)
    {
		obj->parent->scoll_limit_y = 0x7fff;
		obj->parent->scoll_limit_x = 0x7fff;
        parent->children = mymalloc(sizeof(ui_obj_t*));
        parent->children[0] = obj;
        parent->child_cnt = 1;
    }
    else
    {
        parent->child_cnt++;
        parent->children = myrealloc(parent->children, sizeof(ui_obj_t*) * parent->child_cnt);
        parent->children[parent->child_cnt - 1] = obj;
    }
    return obj;
}

/*
 * @brief  删除对象
 * @param  obj：对象
 * @return 无
 */
void ui_obj_del(ui_obj_t * obj)
{
    uint32_t i;
    if(obj == NULL) return;
        
    while(obj->child_cnt) {
        ui_obj_del(obj->children[0]);
    }

    if(obj->parent != NULL)
    {
        uint32_t id = lv_obj_get_index(obj);
        for(i = id; i < obj->parent->child_cnt - 1; i++) {
            obj->parent->children[i] = obj->parent->children[i + 1];
        }
        obj->parent->child_cnt--;
        obj->parent->children = myrealloc( obj->parent->children, obj->parent->child_cnt * sizeof(ui_obj_t *));
    }
	
	ui_obj_style_del(obj);
	
    myfree( obj);
}


/*
 * @brief  获取对象的父对象
 * @param  obj：对象
 * @return 父对象
 */
ui_obj_t *ui_obj_get_parent(const ui_obj_t * obj)
{
    if(obj == NULL)
         return NULL;
    return obj->parent;
}

/*
 * @brief  获取对象的索引
 * @param  obj：对象
 * @return 索引
 */
uint32_t lv_obj_get_index(const ui_obj_t * obj)
{
    uint32_t i = 0;
    ui_obj_t * parent = obj->parent;
    if(parent == NULL) return 0;

    for(i = 0; i < parent->child_cnt; i++) 
    {
        if(parent->children[i] == obj) return i;
    }

    return 0xFFFFFFFF; 
}



/******************************************************************************************
 *                                     标志
 *****************************************************************************************/
/*
 * @brief  对象添加标记
 * @param  obj：对象
 * @param  flag：标记
 * @return 标记
 */
void ui_obj_add_flag(ui_obj_t * obj, lv_obj_flag_t flag)
{
    obj->flags |= flag;
}

/*
 * @brief  对象的清除标记
 * @param  obj：对象
 * @param  flag：标记
 * @return 无
 */
void ui_obj_clear_flag(ui_obj_t * obj, lv_obj_flag_t flag)
{
    obj->flags &= ~flag;
}

/*
 * @brief  判断对象是否有某一标记
 * @param  obj：对象
 * @param  flag：标记
 * @return 结果
 */
bool ui_obj_is_has_flag(const ui_obj_t * obj, lv_obj_flag_t f)
{
    return (obj->flags & f)  == f ? true : false;
}

/*
 * @brief  判断对象是否隐藏
 * @param  obj：对象
 * @return 结果
 */
bool ui_obj_is_hide(ui_obj_t* obj)
{
	ui_obj_t *temp_obj = obj;
	for(;;)
	{
		if(ui_obj_is_has_flag(temp_obj, UI_OBJ_FLAG_HIDDEN) == true) return true;
		
		if(temp_obj->parent == NULL)
		{
		   break;
		}
		else{
			temp_obj = temp_obj->parent;
		}
	}
	return false;
}


/******************************************************************************************
 *                                     位置
 *****************************************************************************************/
/*
 * @brief  对象设置宽度和高度
 * @param  obj：对象
 * @param  w, h：宽度和高度
 * @return 无
 */
void ui_obj_set_size(ui_obj_t * obj, ui_coord_t w, ui_coord_t h)
{
   	if(obj == NULL)
	{
		printf("[error] ui_obj_set_size 设置的对象为空\n");
		return ;
	}
	
    obj->width = w;
    obj->height = h;
}

/*
 * @brief  对象设置位置
 * @param  obj：对象
 * @param  offx, offx：相对父对象的偏移
 * @return 无
 */
void ui_obj_set_pos(ui_obj_t * obj, ui_coord_t offx, ui_coord_t offy)
{
   	if(obj == NULL)
	{
		printf("[error] ui_obj_set_pos 设置的对象为空\n");
		return;
	}
	
	if(obj->parent != NULL)
	{
		obj->parent->scoll_limit_x = (offx < obj->parent->scoll_limit_x) ? offx : obj->parent->scoll_limit_x;
		obj->parent->scoll_limit_y = (offy < obj->parent->scoll_limit_y) ? offy : obj->parent->scoll_limit_y;
	}
	obj->offx = offx;
    obj->offy = offy;
}

/*
 * @brief  对象获取宽度
 * @param  obj：对象
 * @return 结果
 */
int ui_obj_get_width(ui_obj_t * obj)
{
   	if(obj == NULL)
	{
		printf("[error] ui_obj_set_pos 设置的对象为空\n");
		return 0;
	}
	return obj->width;
}

/*
 * @brief  对象获取高度
 * @param  obj：对象
 * @return 结果
 */
int ui_obj_get_height(ui_obj_t * obj)
{
   	if(obj == NULL)
	{
		printf("[error] ui_obj_set_pos 设置的对象为空\n");
		return 0;
	}
	return obj->height;
}

/*
 * @brief  对象获取区域
 * @param  obj：对象
 * @param  area：区域
 * @return 无
 */
void ui_obj_get_area(ui_obj_t * obj, ui_area_t* area)
{
	ui_coord_t offx = 0, offy = 0;
	
   	if(obj == NULL || area == NULL)
	{
		printf("[error] ui_obj_move 设置的对象为空\n");
		return ;
	}
	
	ui_obj_t *temp = obj;
	while(1)
	{
		if(temp->parent == NULL) break;
		offx += temp->offx;
		offy += temp->offy;
		
		temp = temp->parent;
	}
	
	area->x1 = offx;
	area->y1 = offy;
	area->x2 = offx + obj->width  - 1;
	area->y2 = offy + obj->height - 1;
}

/*
 * @brief  对象获取显示区域
 * @param  obj：对象
 * @param  area：区域
 * @return 无
 */
bool ui_obj_get_show_area(ui_obj_t* obj, ui_area_t* area)
{
   	if(obj == NULL || area == NULL)
	{
		printf("[error] ui _obj_move 设置的对象为空\n");
		return false;
	}
	
	ui_obj_t *temp = obj;
	ui_area_t parent_area;
	ui_obj_get_area(temp, area);
	while(1)
	{
		if(temp->parent == NULL) break;
		ui_obj_get_area(temp->parent, &parent_area);
		if(!area_intersect(area, &parent_area, area)) return false;
	
		temp = temp->parent;
	}
	return true;
}



/******************************************************************************************
 *                                     绘画
 *****************************************************************************************/
/*
 * @brief  设置对象的绘画函数
 * @param  obj：对象
 * @param  draw_cb：绘画回调函数
 * @return 无
 */
void ui_obj_set_draw(ui_obj_t * obj, lv_obj_draw_cb draw_cb)
{
   	if(obj == NULL)
	{
		printf("[error] ui_obj_draw 设置的对象为空\n");
		return ;
	}
    obj->draw_cb = draw_cb;
}

/*
 * @brief  对象绘画
 * @param  obj：对象
 * @return 无
 */
void ui_obj_draw(ui_obj_t * obj)
{
    ui_coord_t i;

   	if(obj == NULL)
	{
		printf("[error] ui_obj_draw 设置的对象为空\n");
		return ;
	}

	if(ui_obj_is_has_flag(obj, UI_OBJ_FLAG_HIDDEN) == true) return;
    if(obj->draw_cb != NULL){
        obj->draw_cb(obj);
	}
	
	for(i = 0; i < obj->child_cnt; i++)
	{
		ui_obj_draw(obj->children[i]);
	}
}







/******************************************************************************************
 *                                         滚动处理
 *****************************************************************************************/
 static void ui_obj_child_move(ui_obj_t * obj, ui_coord_t offx, ui_coord_t offy);
 ui_obj_t* ui_obj_search(ui_obj_t* obj, ui_point_t *point)
{
    int32_t i;
    ui_obj_t * child;
	
	if(obj == NULL)
	{
		printf("[error] ui_obj_sroll 设置的对象为空\n");
		return NULL;
	}
	
	for(i = obj->child_cnt - 1; i >= 0; i--) 
	{
		child = obj->children[i];
		ui_area_t area;
		ui_obj_get_area(child, &area);
		if(area_is_point_on(&area, point, 0) &&  !ui_obj_is_has_flag(child, UI_OBJ_FLAG_HIDDEN))
		{
			return ui_obj_search(child, point);
		}
	}
    
    return obj;
}




void ui_obj_sroll(ui_obj_t * obj, ui_coord_t offx, ui_coord_t offy)
{
	ui_coord_t max_offx, min_offx;
	ui_coord_t max_offy, min_offy;
	int temp;
	
	if(obj == NULL)
	{
		printf("[error] ui_obj_sroll 设置的对象为空\n");
		return ;
	}
	
	if(obj->children != NULL)
	{
		min_offx = obj->children[0]->offx;
		max_offx = obj->children[0]->offx + obj->children[0]->width - 1;
		min_offy = obj->children[0]->offy;
		max_offy = obj->children[0]->offy + obj->children[0]->height - 1;
		for(int i = 1; i < obj->child_cnt; i++)
		{
			temp = obj->children[i]->offx;
			if(temp < min_offx)	min_offx = temp;
			
			temp = obj->children[i]->offx + obj->children[i]->width - 1;
			if(temp > max_offx)	max_offx = temp;
			
			temp = obj->children[i]->offy;
			if(temp < min_offy)	min_offy = temp;
			
			temp = obj->children[i]->offy + obj->children[i]->height - 1;
			if(temp > max_offy)	max_offy = temp;
		}
		
		
		if(((offx < 0) && (max_offx + offx) >= obj->height) 	|| 
		   ((offx > 0) && (min_offx + offx) <= obj->scoll_limit_x) ||
		   ((offy < 0) && (max_offy + offy) >= obj->height) 	|| 
		   ((offy > 0) && (min_offy + offy) <= obj->scoll_limit_y))
		{
			ui_obj_child_move(obj, offx, offy);
		}
	}
}


ui_coord_t ui_obj_sroll_x(ui_obj_t * obj)
{
	if(obj == NULL)
	{
		printf("[error] ui_obj_sroll 设置的对象为空\n");
		return 0;
	}

	return obj->scool_x;
}

ui_coord_t ui_obj_sroll_y(ui_obj_t * obj)
{
	if(obj == NULL)
	{
		printf("[error] ui_obj_sroll 设置的对象为空\n");
		return 0;
	}
	
	return obj->scool_y;
}


static void ui_obj_child_move(ui_obj_t * obj, ui_coord_t offx, ui_coord_t offy)
{
    ui_coord_t i;
	
	if(obj == NULL)
	{
		printf("[error] ui_obj_child_move 设置的对象为空\n");
		return ;
	}
	
	for(i = 0; i < obj->child_cnt; i++)
	{
		obj->children[i]->offx += offx;
		obj->children[i]->offy += offy;
	}
	
	obj->scool_x += offx;
	obj->scool_y += offy;
}







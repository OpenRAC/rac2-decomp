#include "common.h"
#include "structs/ui_us2.h"

/* func_US2_003481E0, the USA v2.00 copy of func_00347468: the same C without the 0x2e8 and 0x330 label
 * elements, a smaller object (fields 0x60 lower, 0x38 for the selection indices), and func_US2_00280440
 * for the captions. */
extern void widget_set_visible(void *, int);
extern void widget_set_position(void *,float,float,float,float);
extern void sprite_draw(void *),icon_draw(void *);
extern void icon_set(void *,int,int);
extern char *GetLocalizedString(int);
extern void text_draw_shrunk_to_width_us2(int,int,unsigned long,int,int,int,float);
typedef struct {int x,y;} MenuIntegerPair;
extern MenuIntegerPair g_item_detail_icon_position[];
extern float g_item_detail_second_sprite_x __attribute__((sda));
extern float g_item_detail_first_sprite_x __attribute__((sda));
extern float g_item_detail_lower_row_offset_y __attribute__((sda));
extern float g_item_detail_label_x __attribute__((sda));
extern float g_item_detail_lower_label_x __attribute__((sda));
extern float g_item_detail_second_sprite_y,g_item_detail_first_sprite_y,g_item_detail_label_y,g_item_detail_lower_label_y;
typedef struct {short a,b,c,id,e;} MenuGridEntry;
extern MenuGridEntry g_item_grid_entries[];
extern unsigned char g_movie_seen_flags[] __attribute__((sda));
/* Draws the movie gallery detail panel: the selected movie's icon, its frame and its caption, by what has been seen (USA v2.00 copy). */
void weapon_screen_update_detail_us2(UiWeaponScreen *menu)
{
 MenuIntegerPair pos=g_item_detail_icon_position[0];
 int id=g_item_grid_entries[menu->column+menu->row*4].id;
 float *origin;
 { char *icon=(char *)&menu->icon,*label_a=(char *)&menu->extra_sprites[1],*label_b=(char *)&menu->extra_sprites[2];
 widget_set_visible(icon,0);widget_set_visible(label_a,0);widget_set_visible(label_b,0);
 origin=menu->position;widget_set_position(label_a,origin[0]+g_item_detail_first_sprite_x,origin[1]+g_item_detail_first_sprite_y,0.0f,0.0f);
 origin=menu->position;widget_set_position(label_b,origin[0]+g_item_detail_second_sprite_x,origin[1]+g_item_detail_second_sprite_y,0.0f,0.0f);
 widget_set_position(icon,(float)pos.x,(float)pos.y,0.0f,0.0f);
 if(g_movie_seen_flags[id]&1) {
  int x,y;
  icon_set(icon,0xea98,0);
  widget_set_visible(icon,1);widget_set_visible(label_a,1);widget_set_visible(label_b,1);
  sprite_draw(label_a);sprite_draw(label_b);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_shrunk_to_width_us2(x,y,0x80f0f0f0UL,GetLocalizedString(0x3065),-1,0xaf,0.7f);
 } else if(g_movie_seen_flags[id]&4) {
  int x,y;
  icon_set(icon,0xea98,1);
  widget_set_visible(icon,1);widget_set_visible(label_a,1);widget_set_visible(label_b,1);
  sprite_draw(label_a);sprite_draw(label_b);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_shrunk_to_width_us2(x,y,0x80f0f0f0UL,GetLocalizedString(0x3064),-1,0xaf,0.7f);
 }
 icon_draw(&menu->icon);
 }
 if(g_movie_seen_flags[id]&0x10) {
  int x,y;
  char *icon=(char *)&menu->icon,*label_a=(char *)&menu->extra_sprites[1],*label_b=(char *)&menu->extra_sprites[2];
  icon_set(icon,0xea98,2);
  widget_set_position(icon,(float)pos.x,(float)(pos.y+45),0.0f,0.0f);
  widget_set_visible(icon,1);widget_set_visible(label_a,1);widget_set_visible(label_b,1);
  origin=menu->position;widget_set_position(label_a,origin[0]+g_item_detail_first_sprite_x,(origin[1]+g_item_detail_first_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  origin=menu->position;widget_set_position(label_b,origin[0]+g_item_detail_second_sprite_x,(origin[1]+g_item_detail_second_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  sprite_draw(label_a);sprite_draw(label_b);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_lower_label_x);y=(int)(origin[1]+g_item_detail_lower_label_y);
  text_draw_shrunk_to_width_us2(x,y,0x80f0f0f0UL,GetLocalizedString(0x3066),-1,0xaf,0.7f);
  icon_draw(icon);
 }
}

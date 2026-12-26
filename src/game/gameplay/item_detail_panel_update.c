#include "common.h"
#include "structs/ui.h"

extern void widget_set_visible(void *, int);
extern void widget_set_position(void *,float,float,float,float);
extern void sprite_draw(void *),label_draw(void *),icon_draw(void *);
extern void icon_set(void *,int,int);
extern void label_set_text(void *,int);
extern char *GetLocalizedString(int);
extern int text_draw_centered_small(int,int,unsigned long,int,int);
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
/* Updates the detail panel of the item under the cursor, showing an icon and label for each flag the item has. */
void weapon_screen_update_detail(UiWeaponScreen *menu)
{
 MenuIntegerPair icon_position=g_item_detail_icon_position[0];
 int item_id=g_item_grid_entries[menu->column+menu->row*4].id;
 float *origin;
 { char *icon=(char *)&menu->icon,*sprite_a=(char *)&menu->extra_sprites[1],*sprite_b=(char *)&menu->extra_sprites[2];
 widget_set_visible(icon,0);widget_set_visible(sprite_a,0);widget_set_visible(sprite_b,0);
 origin=menu->position;widget_set_position(sprite_a,origin[0]+g_item_detail_first_sprite_x,origin[1]+g_item_detail_first_sprite_y,0.0f,0.0f);
 origin=menu->position;widget_set_position(sprite_b,origin[0]+g_item_detail_second_sprite_x,origin[1]+g_item_detail_second_sprite_y,0.0f,0.0f);
 widget_set_position(icon,(float)icon_position.x,(float)icon_position.y,0.0f,0.0f);
 if(g_movie_seen_flags[item_id]&1) {
  int x,y;
  label_set_text(&menu->first_mark,GetLocalizedString(0x2fd0));icon_set(icon,0xea98,0);
  widget_set_visible(icon,1);widget_set_visible(sprite_a,1);widget_set_visible(sprite_b,1);
  sprite_draw(sprite_a);sprite_draw(sprite_b);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_centered_small(x,y,0x80f0f0f0UL,GetLocalizedString(0x31cf),-1);
 } else if(g_movie_seen_flags[item_id]&4) {
  int x,y;
  label_set_text(&menu->first_mark,GetLocalizedString(0x2fcf));icon_set(icon,0xea98,1);
  widget_set_visible(icon,1);widget_set_visible(sprite_a,1);widget_set_visible(sprite_b,1);
  sprite_draw(sprite_a);sprite_draw(sprite_b);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_centered_small(x,y,0x80f0f0f0UL,GetLocalizedString(0x31ce),-1);
 }
 label_draw(&menu->first_mark);icon_draw(&menu->icon);
 }
 if(g_movie_seen_flags[item_id]&0x10) {
  int x,y;UiLabel *text_widget=(char *)&menu->second_mark;
  char *icon=(char *)&menu->icon,*sprite_a=(char *)&menu->extra_sprites[1],*sprite_b=(char *)&menu->extra_sprites[2];
  label_set_text(text_widget,GetLocalizedString(0x2fd1));icon_set(icon,0xea98,2);
  widget_set_position(icon,(float)icon_position.x,(float)(icon_position.y+45),0.0f,0.0f);
  widget_set_visible(icon,1);widget_set_visible(sprite_a,1);widget_set_visible(sprite_b,1);
  origin=menu->position;widget_set_position(sprite_a,origin[0]+g_item_detail_first_sprite_x,(origin[1]+g_item_detail_first_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  origin=menu->position;widget_set_position(sprite_b,origin[0]+g_item_detail_second_sprite_x,(origin[1]+g_item_detail_second_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  sprite_draw(sprite_a);sprite_draw(sprite_b);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_lower_label_x);y=(int)(origin[1]+g_item_detail_lower_label_y);
  text_draw_centered_small(x,y,0x80f0f0f0UL,GetLocalizedString(0x31d0),-1);
  icon_draw(icon);label_draw(text_widget);
 }
}

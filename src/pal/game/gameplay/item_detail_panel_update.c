#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_00349600, the PAL copy of func_00347468: the same C, where the fields past 0x2e8 move, the
   string ids and sizes change, and the draw call becomes func_PAL_002802D8 with a width limit. */
extern void widget_set_visible(void *, int);
extern void widget_set_position(void *,float,float,float,float);
extern void sprite_draw(void *),label_draw(void *),icon_draw(void *);
extern void icon_set(void *,int,int);
extern void label_set_text(void *,int);
extern char *GetLocalizedString(int);
extern void text_draw_centered_small_fitted(int,int,unsigned long,int,int,int,float);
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
/* Shows or hides the item detail panel (movie-seen state texts, icon and frames) for the selected grid entry. (PAL) */
void weapon_screen_update_detail_pal(UiWeaponScreen *menu)
{
 MenuIntegerPair pos=g_item_detail_icon_position[0];
 int id=g_item_grid_entries[menu->column+menu->row*4].id;
 float *origin;
 { char *icon=(char *)&menu->icon,*frame_b=(char *)&menu->extra_sprites[1],*frame_c=(char *)&menu->extra_sprites[2];
 widget_set_visible(icon,0);widget_set_visible(frame_b,0);widget_set_visible(frame_c,0);
 origin=menu->position;widget_set_position(frame_b,origin[0]+g_item_detail_first_sprite_x,origin[1]+g_item_detail_first_sprite_y,0.0f,0.0f);
 origin=menu->position;widget_set_position(frame_c,origin[0]+g_item_detail_second_sprite_x,origin[1]+g_item_detail_second_sprite_y,0.0f,0.0f);
 widget_set_position(icon,(float)pos.x,(float)pos.y,0.0f,0.0f);
 if(g_movie_seen_flags[id]&1) {
  int x,y;
  label_set_text(&menu->first_mark,GetLocalizedString(3828));icon_set(icon,0xea98,0);
  widget_set_visible(icon,1);widget_set_visible(frame_b,1);widget_set_visible(frame_c,1);
  sprite_draw(frame_b);sprite_draw(frame_c);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_centered_small_fitted(x,y,0x80f0f0f0UL,GetLocalizedString(4327),-1,175,0.7f);
 } else if(g_movie_seen_flags[id]&4) {
  int x,y;
  label_set_text(&menu->first_mark,GetLocalizedString(3827));icon_set(icon,0xea98,1);
  widget_set_visible(icon,1);widget_set_visible(frame_b,1);widget_set_visible(frame_c,1);
  sprite_draw(frame_b);sprite_draw(frame_c);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_centered_small_fitted(x,y,0x80f0f0f0UL,GetLocalizedString(4326),-1,175,0.7f);
 }
 label_draw(&menu->first_mark);icon_draw(&menu->icon);
 }
 if(g_movie_seen_flags[id]&0x10) {
  int x,y;UiLabel *label=(char *)&menu->second_mark;
  char *icon=(char *)&menu->icon,*frame_b=(char *)&menu->extra_sprites[1],*frame_c=(char *)&menu->extra_sprites[2];
  label_set_text(label,GetLocalizedString(3829));icon_set(icon,0xea98,2);
  widget_set_position(icon,(float)pos.x,(float)(pos.y+45),0.0f,0.0f);
  widget_set_visible(icon,1);widget_set_visible(frame_b,1);widget_set_visible(frame_c,1);
  origin=menu->position;widget_set_position(frame_b,origin[0]+g_item_detail_first_sprite_x,(origin[1]+g_item_detail_first_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  origin=menu->position;widget_set_position(frame_c,origin[0]+g_item_detail_second_sprite_x,(origin[1]+g_item_detail_second_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  sprite_draw(frame_b);sprite_draw(frame_c);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_lower_label_x);y=(int)(origin[1]+g_item_detail_lower_label_y);
  text_draw_centered_small_fitted(x,y,0x80f0f0f0UL,GetLocalizedString(4328),-1,175,0.7f);
  icon_draw(icon);label_draw(label);
 }
}

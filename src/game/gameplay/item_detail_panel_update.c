#include "include_asm.h"
#include "names.h"
extern void object_set_flag_value(void *, int);
extern void object_set_first_float4(void *,float,float,float,float);
extern void gfx_draw_screen_element_stored(void *),text_label_draw(void *),hud_draw_colored_quad_widget(void *);
extern void hud_set_widget_value_pair(void *,int,int);
extern void hud_set_widget_field_b(void *,int);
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
void item_detail_panel_update(char *menu)
{
 MenuIntegerPair icon_position=g_item_detail_icon_position[0];
 int item_id=g_item_grid_entries[*(int *)(menu+0x4fc)+*(int *)(menu+0x500)*4].id;
 float *origin;
 { char *icon=menu+0x378,*sprite_a=menu+0x400,*sprite_b=menu+0x44c;
 object_set_flag_value(icon,0);object_set_flag_value(sprite_a,0);object_set_flag_value(sprite_b,0);
 origin=*(float **)(menu+0x498);object_set_first_float4(sprite_a,origin[0]+g_item_detail_first_sprite_x,origin[1]+g_item_detail_first_sprite_y,0.0f,0.0f);
 origin=*(float **)(menu+0x498);object_set_first_float4(sprite_b,origin[0]+g_item_detail_second_sprite_x,origin[1]+g_item_detail_second_sprite_y,0.0f,0.0f);
 object_set_first_float4(icon,(float)icon_position.x,(float)icon_position.y,0.0f,0.0f);
 if(g_movie_seen_flags[item_id]&1) {
  int x,y;
  hud_set_widget_field_b(menu+0x2e8,GetLocalizedString(0x2fd0));hud_set_widget_value_pair(icon,0xea98,0);
  object_set_flag_value(icon,1);object_set_flag_value(sprite_a,1);object_set_flag_value(sprite_b,1);
  gfx_draw_screen_element_stored(sprite_a);gfx_draw_screen_element_stored(sprite_b);
  origin=*(float **)(menu+0x498);x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_centered_small(x,y,0x80f0f0f0UL,GetLocalizedString(0x31cf),-1);
 } else if(g_movie_seen_flags[item_id]&4) {
  int x,y;
  hud_set_widget_field_b(menu+0x2e8,GetLocalizedString(0x2fcf));hud_set_widget_value_pair(icon,0xea98,1);
  object_set_flag_value(icon,1);object_set_flag_value(sprite_a,1);object_set_flag_value(sprite_b,1);
  gfx_draw_screen_element_stored(sprite_a);gfx_draw_screen_element_stored(sprite_b);
  origin=*(float **)(menu+0x498);x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_centered_small(x,y,0x80f0f0f0UL,GetLocalizedString(0x31ce),-1);
 }
 text_label_draw(menu+0x2e8);hud_draw_colored_quad_widget(menu+0x378);
 }
 if(g_movie_seen_flags[item_id]&0x10) {
  int x,y;char *text_widget=menu+0x330;
  char *icon=menu+0x378,*sprite_a=menu+0x400,*sprite_b=menu+0x44c;
  hud_set_widget_field_b(text_widget,GetLocalizedString(0x2fd1));hud_set_widget_value_pair(icon,0xea98,2);
  object_set_first_float4(icon,(float)icon_position.x,(float)(icon_position.y+45),0.0f,0.0f);
  object_set_flag_value(icon,1);object_set_flag_value(sprite_a,1);object_set_flag_value(sprite_b,1);
  origin=*(float **)(menu+0x498);object_set_first_float4(sprite_a,origin[0]+g_item_detail_first_sprite_x,(origin[1]+g_item_detail_first_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  origin=*(float **)(menu+0x498);object_set_first_float4(sprite_b,origin[0]+g_item_detail_second_sprite_x,(origin[1]+g_item_detail_second_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  gfx_draw_screen_element_stored(sprite_a);gfx_draw_screen_element_stored(sprite_b);
  origin=*(float **)(menu+0x498);x=(int)(origin[0]+g_item_detail_lower_label_x);y=(int)(origin[1]+g_item_detail_lower_label_y);
  text_draw_centered_small(x,y,0x80f0f0f0UL,GetLocalizedString(0x31d0),-1);
  hud_draw_colored_quad_widget(icon);text_label_draw(text_widget);
 }
}

#include "common.h"
#include "enums/text_id_kr.h"
#include "structs/vector.h"
#include "structs/ui_kr.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/moby.h"
#include "globals/item_grid_entry.h"

extern void text_draw_shrunk_to_width_kr(int,int,unsigned long,int,int,int,float);

extern Vec2i g_item_detail_icon_position[];
extern float g_item_detail_second_sprite_x __attribute__((sda));
extern float g_item_detail_first_sprite_x __attribute__((sda));
extern float g_item_detail_lower_row_offset_y __attribute__((sda));
extern float g_item_detail_label_x __attribute__((sda));
extern float g_item_detail_lower_label_x __attribute__((sda));
extern float g_item_detail_second_sprite_y,g_item_detail_first_sprite_y,g_item_detail_label_y,g_item_detail_lower_label_y;
extern ItemGridEntry g_item_grid_entries[];
extern unsigned char g_weapon_mods_owned[] __attribute__((sda));
/* Draws the movie gallery detail panel: the selected movie's icon, its frame and its caption, by what has been seen. */
void weapon_screen_update_detail_kr(UiWeaponScreen *menu)
{
 Vec2i icon_position=g_item_detail_icon_position[0];
 int item_id=g_item_grid_entries[menu->column+menu->row*4].item;
 float *origin;
 { UiIcon *icon=&menu->icon; UiSprite *sprite_a=&menu->extra_sprites[1]; UiSprite *sprite_b=&menu->extra_sprites[2];
 widget_set_visible(icon,0);widget_set_visible(sprite_a,0);widget_set_visible(sprite_b,0);
 origin=menu->position;widget_set_position(sprite_a,origin[0]+g_item_detail_first_sprite_x,origin[1]+g_item_detail_first_sprite_y,0.0f,0.0f);
 origin=menu->position;widget_set_position(sprite_b,origin[0]+g_item_detail_second_sprite_x,origin[1]+g_item_detail_second_sprite_y,0.0f,0.0f);
 widget_set_position(icon,(float)icon_position.x,(float)icon_position.y,0.0f,0.0f);
 if(g_weapon_mods_owned[item_id]&1) {
  int x,y;
  icon_set(icon,0xea98,0);
  widget_set_visible(icon,1);widget_set_visible(sprite_a,1);widget_set_visible(sprite_b,1);
  sprite_draw(sprite_a);sprite_draw(sprite_b);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_shrunk_to_width_kr(x,y,0x80f0f0f0UL,GetLocalizedString(TEXT_SHOCK_MOD),-1,0xaf,0.7f);
 } else if(g_weapon_mods_owned[item_id]&4) {
  int x,y;
  icon_set(icon,0xea98,1);
  widget_set_visible(icon,1);widget_set_visible(sprite_a,1);widget_set_visible(sprite_b,1);
  sprite_draw(sprite_a);sprite_draw(sprite_b);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_label_x);y=(int)(origin[1]+g_item_detail_label_y);
  text_draw_shrunk_to_width_kr(x,y,0x80f0f0f0UL,GetLocalizedString(TEXT_ACID_MOD),-1,0xaf,0.7f);
 }
 icon_draw(&menu->icon);
 }
 if(g_weapon_mods_owned[item_id]&0x10) {
  int x,y;
  UiIcon *icon=&menu->icon;
  UiSprite *sprite_a=&menu->extra_sprites[1];
  UiSprite *sprite_b=&menu->extra_sprites[2];
  icon_set(icon,0xea98,2);
  widget_set_position(icon,(float)icon_position.x,(float)(icon_position.y+45),0.0f,0.0f);
  widget_set_visible(icon,1);widget_set_visible(sprite_a,1);widget_set_visible(sprite_b,1);
  origin=menu->position;widget_set_position(sprite_a,origin[0]+g_item_detail_first_sprite_x,(origin[1]+g_item_detail_first_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  origin=menu->position;widget_set_position(sprite_b,origin[0]+g_item_detail_second_sprite_x,(origin[1]+g_item_detail_second_sprite_y)+g_item_detail_lower_row_offset_y,0.0f,0.0f);
  sprite_draw(sprite_a);sprite_draw(sprite_b);
  origin=menu->position;x=(int)(origin[0]+g_item_detail_lower_label_x);y=(int)(origin[1]+g_item_detail_lower_label_y);
  text_draw_shrunk_to_width_kr(x,y,0x80f0f0f0UL,GetLocalizedString(TEXT_LOCK_ON_MOD),-1,0xaf,0.7f);
  icon_draw(icon);
 }
}

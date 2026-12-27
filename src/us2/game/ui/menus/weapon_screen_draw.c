#include "common.h"
#include "structs/vector.h"
#include "structs/weapon_row.h"
#include "structs/ui_us2.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/moby.h"
#include "globals/item_grid_entry.h"

/* weapon_screen_draw_us2 (1,444 bytes): the USA v2.00 copy of weapon_screen_draw (src/game/gameplay/weapon_screen_draw.c), the
 * menu grid, with the release's menu object layout (fields from 0x258 on moved) and without
 * the closing weapon_screen_update_marks call. Same unit flags as the v1.01 copy (config/cflags.txt); its
 * row-address pointer cast is allowed by the same owner ruling (13 November 2026).
 */

extern ItemGridEntry g_item_grid_entries[];
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern int g_weapon_experience[],g_item_ammo_counts[];
extern WeaponRow ref_US2_00348628_04[];
extern int stub_empty_19(void *);
extern void *ref_US2_00348628_05[];
extern int ref_US2_00348628_00,ref_US2_00348628_01,ref_US2_00348628_02,ref_US2_00348628_03;
extern float ref_US2_00348628_06,ref_US2_00348628_07;
extern Vec2i ref_US2_00348628_08[],ref_US2_00348628_09[];

extern Vec2f ref_US2_00348628_10[],ref_US2_00348628_11[];
void weapon_screen_draw_us2(UiWeaponScreen *menu)
{
 if(menu->enabled) {
  int row,col;
  ItemGridEntry *gridEntries=g_item_grid_entries;

  sprite_draw(&menu->back);sprite_draw(&menu->inner);sprite_draw(&menu->border);
  for(row=0;row<6;row++) {
   short *idField=&gridEntries->item;
   short *idPtr=(short *)((row<<2)*10+(int)idField);
   for(col=0;col<4;col++,idPtr+=5) {

    { int *color=((int *)widget_get_colors(menu->extra_sprites));
      float yb=(float)ref_US2_00348628_01;
      float xs=ref_US2_00348628_06;
      float xb=(float)ref_US2_00348628_00;
      float ys=ref_US2_00348628_07;
      *color=0x60241700;
      widget_set_position(menu->extra_sprites,(xs*(float)col+xb)+menu->position[0],(ys*(float)row+yb)+menu->position[1],0.0f,0.0f);
    }
    *((int *)widget_get_colors(&menu->frame))=0x30f0c070;
    *((int *)widget_get_colors((menu->extra_sprites)))=0x60241700;
    widget_set_visible(&menu->experience,0);widget_set_visible(&menu->icon,0);
    if(g_item_owned_flags[*idPtr]) {
     WeaponRow *weapons=ref_US2_00348628_04;
     unsigned char *slots=g_item_slot_to_record;
     icon_set(&menu->icon,weapons[slots[*idPtr]].icon,0);

     widget_set_position(&menu->icon,(53.5f*(float)col+(float)ref_US2_00348628_02)+menu->position[0],(47.0f*(float)row+(float)ref_US2_00348628_03)+menu->position[1],0.0f,0.0f);
     if(weapons[slots[*idPtr]].icon==0xea7e) {
      *((int *)widget_get_colors((&menu->icon)))=0x80808080;
     } else {
      Vec2i base=ref_US2_00348628_08[0],stride=ref_US2_00348628_09[0];
      int barColorA,barColorB,color;
      bar_set_max(&menu->experience,weapons[slots[*idPtr]].xp_next);
      bar_set_value(&menu->experience,g_weapon_experience[*idPtr]>>5);

      widget_set_position(&menu->experience,(float)(stride.x*col+base.x)+menu->position[0],(float)(stride.y*row+base.y)+menu->position[1],0.0f,0.0f);
      widget_set_visible(&menu->experience,1);
      barColorA=0;barColorB=0;color=0;
      shop_choose_item_colors(*idPtr,&barColorA,&barColorB,&color);bar_set_fill_colors(&menu->experience,barColorA,barColorB);
      *((int *)widget_get_colors((&menu->icon)))=color;
      if(weapons[slots[*idPtr]].xp_next<=0) {bar_set_max(&menu->experience,100);bar_set_value(&menu->experience,100);}
     }
     if(g_item_ammo_counts[*idPtr]==0) {
      unsigned char *currentSlots=g_item_slot_to_record;
      WeaponRow *currentWeapons=ref_US2_00348628_04;
      if(currentWeapons[currentSlots[*idPtr]].round_price!=0) *((int *)widget_get_colors(menu->extra_sprites))=0x60202080;
     }
     widget_set_visible(&menu->icon,1);
     if(stub_empty_19(ref_US2_00348628_05[0])==*idPtr) *((int *)widget_get_colors(&menu->frame))=0x80ffde8d;
    }
    {
     Vec2f stride=ref_US2_00348628_10[0],base=ref_US2_00348628_11[0];

     widget_set_position(&menu->frame,(stride.x*(float)col+base.x)+menu->position[0],(stride.y*(float)row+base.y)+menu->position[0],0.0f,0.0f);
    }
    sprite_draw(menu->extra_sprites);icon_draw(&menu->icon);bar_draw(&menu->experience);sprite_draw(&menu->frame);
   }
  }
  sprite_draw(&menu->cursor);sprite_draw(&menu->panel);label_draw(&menu->name_label);label_draw(&menu->ammo_label);label_draw(&menu->description_label);
  weapon_screen_update_detail(menu);
 }
}

#include "common.h"
#include "structs/vector.h"
#include "structs/weapon_row.h"
#include "structs/ui_kr.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/moby.h"
#include "globals/item_grid_entry.h"
extern void bar_set_max(struct UiBar *meter, int max_value);

extern void label_draw_jp(struct UiLabel *label);

extern ItemGridEntry g_item_grid_entries[];
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern int g_weapon_experience[],g_item_ammo_counts[];
extern WeaponRow g_weapon_table[];
extern int stub_empty_19(void *);
extern void *D_JP_001F6780[];
extern int g_weapon_cell_offset_x_jp,g_weapon_cell_offset_y_jp,g_weapon_icon_offset_x_jp,g_weapon_icon_offset_y_jp;
extern float g_weapon_cell_step_x_jp,g_weapon_cell_step_y_jp;
extern Vec2i g_weapon_bar_offset_jp[],g_weapon_bar_step_jp[];

extern Vec2f g_weapon_frame_step_jp[],g_weapon_frame_offset_jp[];
void weapon_screen_draw_jp(UiWeaponScreen *menu)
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
      float yb=(float)g_weapon_cell_offset_y_jp;
      float xs=g_weapon_cell_step_x_jp;
      float xb=(float)g_weapon_cell_offset_x_jp;
      float ys=g_weapon_cell_step_y_jp;
      *color=0x60241700;
      widget_set_position(menu->extra_sprites,(xs*(float)col+xb)+menu->position[0],(ys*(float)row+yb)+menu->position[1],0.0f,0.0f);
    }
    *((int *)widget_get_colors(&menu->frame))=0x30f0c070;
    *((int *)widget_get_colors((menu->extra_sprites)))=0x60241700;
    widget_set_visible(&menu->experience,0);widget_set_visible(&menu->icon,0);
    if(g_item_owned_flags[*idPtr]) {
     WeaponRow *weapons=g_weapon_table;
     unsigned char *slots=g_item_slot_to_record;
     icon_set(&menu->icon,weapons[slots[*idPtr]].icon,0);

     widget_set_position(&menu->icon,(53.5f*(float)col+(float)g_weapon_icon_offset_x_jp)+menu->position[0],(47.0f*(float)row+(float)g_weapon_icon_offset_y_jp)+menu->position[1],0.0f,0.0f);
     if(weapons[slots[*idPtr]].icon==0xea7e) {
      *((int *)widget_get_colors((&menu->icon)))=0x80808080;
     } else {
      Vec2i base=g_weapon_bar_offset_jp[0],stride=g_weapon_bar_step_jp[0];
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
      WeaponRow *currentWeapons=g_weapon_table;
      if(currentWeapons[currentSlots[*idPtr]].round_price!=0) *((int *)widget_get_colors(menu->extra_sprites))=0x60202080;
     }
     widget_set_visible(&menu->icon,1);
     if(stub_empty_19(D_JP_001F6780[0])==*idPtr) *((int *)widget_get_colors(&menu->frame))=0x80ffde8d;
    }
    {
     Vec2f stride=g_weapon_frame_step_jp[0],base=g_weapon_frame_offset_jp[0];

     widget_set_position(&menu->frame,(stride.x*(float)col+base.x)+menu->position[0],(stride.y*(float)row+base.y)+menu->position[0],0.0f,0.0f);
    }
    sprite_draw(menu->extra_sprites);icon_draw(&menu->icon);bar_draw(&menu->experience);sprite_draw(&menu->frame);
   }
  }
  sprite_draw(&menu->cursor);sprite_draw(&menu->panel);label_draw_jp(&menu->name_label);label_draw_jp(&menu->ammo_label);label_draw_jp(&menu->description_label);
  weapon_screen_update_detail_jp(menu);
 }
}

#include "common.h"
#include "structs/ui.h"
#include "structs/weapon_row.h"

/* func_003478F0 (1,452 bytes, 28 places): the menu grid. The layout scalars are declared yb, xs,
 * xb, ys; the row address is `(short *)((row << 2) * 10 + (int)ids)`, a pointer cast that only
 * sets one addu's operand order (allowed by owner ruling, 13 November 2026).
 * Own unit: -O2 -G8 -ffunction-sections -fno-rerun-loop-opt -frac2-pseudo-base -frac2-gcse-hash-171 -frac2-sched-elapsed-latency
 * (config/cflags.txt; docs/build/compiler-notes.md). Owner standard of 12 November 2026 for
 * the switches.
 */
extern void widget_set_visible(void *,int);
extern int *widget_get_colors(void *);
extern void widget_set_position(void *,float,float,float,float);
extern void sprite_draw(void *),label_draw(void *),icon_draw(void *);
extern void icon_set(void *,int,int);
typedef struct {int x,y;} MenuIntegerPair;
typedef struct {short a,b,c,id,e;} MenuGridEntry;
extern MenuGridEntry g_item_grid_entries[];
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern u8 g_item_slot_to_record[];
extern int g_help_entry_state[],g_item_ammo_counts[];
typedef struct { char pad0[0x3c]; unsigned short icon; char pad3e[0x2e]; int max; char pad70[0x18]; unsigned short ammo; char pad8a[0x56]; } MenuWeaponRecord;
extern WeaponRow g_item_grid_weapon_records[];
extern void bar_set_max(void *,int),bar_set_value(void *,int);
extern void shop_choose_item_colors(int,int *,int *,int *);
extern void bar_set_fill_colors(void *,int,int);
extern void bar_draw(void *);
extern int stub_empty_19(void *);
extern void *ref_003478F0_05[];
extern void weapon_screen_update_marks(void *),weapon_screen_update_detail(void *);
extern int g_item_grid_cell_x,g_item_grid_cell_y,g_item_grid_icon_x,g_item_grid_icon_y;
extern float g_item_grid_cell_column_spacing,g_item_grid_cell_row_spacing;
extern MenuIntegerPair g_item_grid_meter_origin[],g_item_grid_meter_spacing[];
typedef struct {float x,y;} MenuFloatPair;
extern MenuFloatPair g_item_grid_frame_spacing[],g_item_grid_frame_origin[];
/* Draws every slot of the item grid menu: the backdrop, the weapon icon, the ammo bar and the highlight on the selected item. */
void weapon_screen_draw(UiWeaponScreen *menu)
{
 if(menu->enabled) {
  int row,col;
  MenuGridEntry *gridEntries=g_item_grid_entries;

  sprite_draw(&menu->back);sprite_draw(&menu->inner);sprite_draw(&menu->border);
  for(row=0;row<6;row++) {
   short *idField=&gridEntries->id;
   short *idPtr=(short *)((row<<2)*10+(int)idField);
   for(col=0;col<4;col++,idPtr+=5) {

    { int *color=((int *)widget_get_colors(menu->extra_sprites));
      float yb=(float)g_item_grid_cell_y;
      float xs=g_item_grid_cell_column_spacing;
      float xb=(float)g_item_grid_cell_x;
      float ys=g_item_grid_cell_row_spacing;
      *color=0x60241700;
      widget_set_position(menu->extra_sprites,(xs*(float)col+xb)+(menu->position)[0],(ys*(float)row+yb)+(menu->position)[1],0.0f,0.0f);
    }
    *((int *)widget_get_colors(&menu->frame))=0x30f0c070;
    *((int *)widget_get_colors((menu->extra_sprites)))=0x60241700;
    widget_set_visible(&menu->experience,0);widget_set_visible(&menu->icon,0);
    if(g_item_owned_flags[*idPtr]) {
     MenuWeaponRecord *weapons=(MenuWeaponRecord *)&g_item_grid_weapon_records[0].is_weapon;
     unsigned char *slots=g_item_slot_to_record;
     icon_set(&menu->icon,weapons[slots[*idPtr]].icon,0);

     widget_set_position(&menu->icon,(53.5f*(float)col+(float)g_item_grid_icon_x)+(menu->position)[0],(47.0f*(float)row+(float)g_item_grid_icon_y)+(menu->position)[1],0.0f,0.0f);
     if(weapons[slots[*idPtr]].icon==0xea7e) {
      *((int *)widget_get_colors((&menu->icon)))=0x80808080;
     } else {
      MenuIntegerPair base=g_item_grid_meter_origin[0],stride=g_item_grid_meter_spacing[0];
      int barColorA,barColorB,color;
      bar_set_max(&menu->experience,weapons[slots[*idPtr]].max);
      bar_set_value(&menu->experience,g_help_entry_state[*idPtr]>>5);

      widget_set_position(&menu->experience,(float)(stride.x*col+base.x)+(menu->position)[0],(float)(stride.y*row+base.y)+(menu->position)[1],0.0f,0.0f);
      widget_set_visible(&menu->experience,1);
      barColorA=0;barColorB=0;color=0;
      shop_choose_item_colors(*idPtr,&barColorA,&barColorB,&color);bar_set_fill_colors(&menu->experience,barColorA,barColorB);
      *((int *)widget_get_colors((&menu->icon)))=color;
      if(weapons[slots[*idPtr]].max<=0) {bar_set_max(&menu->experience,100);bar_set_value(&menu->experience,100);}
     }
     if(g_item_ammo_counts[*idPtr]==0) {
      unsigned char *currentSlots=g_item_slot_to_record;
      MenuWeaponRecord *currentWeapons=(MenuWeaponRecord *)&g_item_grid_weapon_records[0].is_weapon;
      if(currentWeapons[currentSlots[*idPtr]].ammo!=0) *((int *)widget_get_colors(menu->extra_sprites))=0x60202080;
     }
     widget_set_visible(&menu->icon,1);
     if(stub_empty_19(ref_003478F0_05[0])==*idPtr) *((int *)widget_get_colors(&menu->frame))=0x80ffde8d;
    }
    {
     MenuFloatPair stride=g_item_grid_frame_spacing[0],base=g_item_grid_frame_origin[0];

     widget_set_position(&menu->frame,(stride.x*(float)col+base.x)+(menu->position)[0],(stride.y*(float)row+base.y)+(menu->position)[0],0.0f,0.0f);
    }
    sprite_draw((menu->extra_sprites));icon_draw(&menu->icon);bar_draw(&menu->experience);sprite_draw(&menu->frame);
   }
  }
  sprite_draw(&menu->cursor);sprite_draw(&menu->panel);label_draw(&menu->name_label);label_draw(&menu->ammo_label);label_draw(&menu->hint_label);
  weapon_screen_update_marks(menu);weapon_screen_update_detail(menu);
 }
}

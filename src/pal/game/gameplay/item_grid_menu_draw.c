#include "common.h"
#include "structs/ui_pal.h"

/* func_PAL_00349AB8 (1,452 bytes): the PAL copy of func_003478F0 (src/game/gameplay/weapon_screen_draw.c), the
 * menu grid, with the release's larger menu object (fields from 0x258 on moved). Same C and
 * unit flags as the v1.01 copy (config/cflags.txt); its row-address pointer cast is allowed by
 * the same owner ruling (13 November 2026).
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
extern MenuWeaponRecord ref_PAL_00349AB8_04[];
extern void bar_set_max(void *,int),bar_set_value(void *,int);
extern void shop_choose_item_colors(int,int *,int *,int *);
extern void bar_set_fill_colors(void *,int,int);
extern void bar_draw(void *);
extern int stub_empty_19(void *);
extern void *ref_PAL_00349AB8_05[];
extern void weapon_screen_update_marks(void *),weapon_screen_update_detail(void *);
extern int ref_PAL_00349AB8_00,ref_PAL_00349AB8_01,ref_PAL_00349AB8_02,ref_PAL_00349AB8_03;
extern float ref_PAL_00349AB8_06,ref_PAL_00349AB8_07;
extern MenuIntegerPair ref_PAL_00349AB8_08[],ref_PAL_00349AB8_09[];
typedef struct {float x,y;} MenuFloatPair;
extern MenuFloatPair ref_PAL_00349AB8_10[],ref_PAL_00349AB8_11[];
void weapon_screen_draw_pal(UiWeaponScreen *menu)
{
 if(menu->enabled) {
  int row,col;
  MenuGridEntry *table=g_item_grid_entries;

  sprite_draw(&menu->back);sprite_draw(&menu->inner);sprite_draw(&menu->border);
  for(row=0;row<6;row++) {
   short *ids=&table->id;
   short *id=(short *)((row<<2)*10+(int)ids);
   for(col=0;col<4;col++,id+=5) {

    { int *color=((int *)widget_get_colors(menu->extra_sprites));
      float y_base=(float)ref_PAL_00349AB8_01;
      float x_step=ref_PAL_00349AB8_06;
      float x_base=(float)ref_PAL_00349AB8_00;
      float y_step=ref_PAL_00349AB8_07;
      *color=0x60241700;
      widget_set_position(menu->extra_sprites,(x_step*(float)col+x_base)+(menu->position)[0],(y_step*(float)row+y_base)+(menu->position)[1],0.0f,0.0f);
    }
    *((int *)widget_get_colors(&menu->frame))=0x30f0c070;
    *((int *)widget_get_colors((menu->extra_sprites)))=0x60241700;
    widget_set_visible(&menu->experience,0);widget_set_visible(&menu->icon,0);
    if(g_item_owned_flags[*id]) {
     MenuWeaponRecord *weapons=ref_PAL_00349AB8_04;
     unsigned char *slots=g_item_slot_to_record;
     icon_set(&menu->icon,weapons[slots[*id]].icon,0);

     widget_set_position(&menu->icon,(53.5f*(float)col+(float)ref_PAL_00349AB8_02)+(menu->position)[0],(47.0f*(float)row+(float)ref_PAL_00349AB8_03)+(menu->position)[1],0.0f,0.0f);
     if(weapons[slots[*id]].icon==0xea7e) {
      *((int *)widget_get_colors((&menu->icon)))=0x80808080;
     } else {
      MenuIntegerPair base=ref_PAL_00349AB8_08[0],stride=ref_PAL_00349AB8_09[0];
      int bar_color_a,bar_color_b,color;
      bar_set_max(&menu->experience,weapons[slots[*id]].max);
      bar_set_value(&menu->experience,g_help_entry_state[*id]>>5);

      widget_set_position(&menu->experience,(float)(stride.x*col+base.x)+(menu->position)[0],(float)(stride.y*row+base.y)+(menu->position)[1],0.0f,0.0f);
      widget_set_visible(&menu->experience,1);
      bar_color_a=0;bar_color_b=0;color=0;
      shop_choose_item_colors(*id,&bar_color_a,&bar_color_b,&color);bar_set_fill_colors(&menu->experience,bar_color_a,bar_color_b);
      *((int *)widget_get_colors((&menu->icon)))=color;
      if(weapons[slots[*id]].max<=0) {bar_set_max(&menu->experience,100);bar_set_value(&menu->experience,100);}
     }
     if(g_item_ammo_counts[*id]==0) {
      unsigned char *current_slots=g_item_slot_to_record;
      MenuWeaponRecord *current_weapons=ref_PAL_00349AB8_04;
      if(current_weapons[current_slots[*id]].ammo!=0) *((int *)widget_get_colors(menu->extra_sprites))=0x60202080;
     }
     widget_set_visible(&menu->icon,1);
     if(stub_empty_19(ref_PAL_00349AB8_05[0])==*id) *((int *)widget_get_colors(&menu->frame))=0x80ffde8d;
    }
    {
     MenuFloatPair stride=ref_PAL_00349AB8_10[0],base=ref_PAL_00349AB8_11[0];

     widget_set_position(&menu->frame,(stride.x*(float)col+base.x)+(menu->position)[0],(stride.y*(float)row+base.y)+(menu->position)[0],0.0f,0.0f);
    }
    sprite_draw((menu->extra_sprites));icon_draw(&menu->icon);bar_draw(&menu->experience);sprite_draw(&menu->frame);
   }
  }
  sprite_draw(&menu->cursor);sprite_draw(&menu->panel);label_draw(&menu->name_label);label_draw(&menu->ammo_label);label_draw(&menu->hint_label);
  weapon_screen_update_marks(menu);weapon_screen_update_detail(menu);
 }
}

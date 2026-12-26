#include "names.h"
/* Updates the HUD bar range, position, visibility and colors. */
#include "common.h"
#include "structs/ui.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void widget_set_visible(char *,int);
extern Vec4f *widget_get_position(char *);
extern void bar_set_max(char *,int),bar_set_value(char *,int);
extern void bar_set_fill_colors(char *,unsigned,unsigned),bar_set_other_colors(char *,unsigned,unsigned);
extern void stub_empty_31(int *,int *,int *);
extern int g_player_stats MACRO_ADDR, g_experience_points MACRO_ADDR;
extern float ref_L00_0034AA30_00 MACRO_ADDR,ref_L00_0034AA30_02 MACRO_ADDR;
extern const float ref_L00_0034AA30_01 MACRO_ADDR;
extern int ref_L00_0034AA30_03 MACRO_ADDR;
/* Shows the bar under the meter while the player stat is below 80, filled by the experience
   gained within the current level range, and hides it otherwise. Probably the nanotech
   experience bar. */
void meter_update_experience(UiMeter *meter)
{
 Vec4f *bar_position=widget_get_position(&meter->experience);
 if(g_player_stats<80) {
  struct { int a,b,c; } range;
  float y, scale, offset_y;
  int screen_y;
  int mode;
  widget_set_visible(&meter->experience,1);
  range.c=0;range.a=g_hero.level_experience;range.b=g_hero.next_level_experience;
  if(!range.a)stub_empty_31(&range.a,&range.b,&range.c);
  bar_set_max(&meter->experience,range.b-range.a);
  bar_set_value(&meter->experience,(g_experience_points>>5)-range.a);
  bar_position->x=ref_L00_0034AA30_00+((Vec4f *)meter->position)->x;
  scale=ref_L00_0034AA30_02;
  mode=ref_L00_0034AA30_03;
  offset_y=ref_L00_0034AA30_01;
  y=(offset_y+((Vec4f *)meter->position)->y)*scale+0.5f;
  if(mode==1)screen_y=(int)(y+-5.0f);
  else screen_y=(int)y;
  bar_position->y=screen_y;
  if(g_hero.vehicle_mode==HERO_AS_CLANK) {
   bar_set_fill_colors(&meter->experience,0x60808080,0x60808080);
   bar_set_other_colors(&meter->experience,0x40808080,0x40808080);
  } else {
   bar_set_fill_colors(&meter->experience,0x8049c1ff,0x80001eff);
   bar_set_other_colors(&meter->experience,0x50f0c070,0x50f0c070);
  }
 } else widget_set_visible(&meter->experience,0);
}

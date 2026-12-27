#include "common.h"
#include "game/ui.h"
#include "game/text.h"
#include "game/particles.h"
/* Updates the HUD bar range, position, visibility and colors. */
#include "structs/ui.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern void stub_empty_31(int *,int *,int *);
extern int g_player_stats MACRO_ADDR, g_experience_points MACRO_ADDR;
extern float g_experience_bar_x_offset MACRO_ADDR,g_hud_scale MACRO_ADDR;
extern const float g_experience_bar_y_offset MACRO_ADDR;
extern int g_hud_mode MACRO_ADDR;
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
  bar_position->x=g_experience_bar_x_offset+((Vec4f *)meter->position)->x;
  scale=g_hud_scale;
  mode=g_hud_mode;
  offset_y=g_experience_bar_y_offset;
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

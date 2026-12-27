#include "common.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/render.h"
#include "globals/fading_text_layouts.h"
#include "globals/fading_text_style.h"

extern FadingTextStyle g_fading_text_style_l00;
extern FadingTextLayouts g_fading_text_layouts_l00[];
extern void SetupGifPaging(int);
/* The upload helper (src/game/render/gfx_copy_image_to_gs_blocks.c) returns a packed 64-bit texture descriptor. */
extern int g_vram_display_address __attribute__((section(".sdata")));
extern float g_screen_black_fade_level __attribute__((section(".sdata")));
extern void text_draw_fading_line(int,float);
extern void text_draw_caption_line(int,float);
extern void text_draw_caption_bars(void);
/* Draws the whole text screen wipe for one frame. */
void text_draw_screen_wipe(void) {
 int i; float alpha;
 if(g_fading_text_style_l00.active) {
  SetupGifPaging(0);
  tex_upload_blocks_return_setup((int)((char *)g_fading_text_style_l00.buffers[(short)(g_fading_text_style_l00.buffer^1)]+16),g_vram_display_address,512,416);
  text_draw_caption_bars();
  switch(g_fading_text_layouts_l00[g_fading_text_style_l00.layout].mode) {
  case 0:
   for(i=0;i<g_fading_text_layouts_l00[g_fading_text_style_l00.layout].count;i++) {
    if(g_fading_text_layouts_l00[g_fading_text_style_l00.layout].duration<g_fading_text_style_l00.timer*2)
     alpha=(1.0f-(float)g_fading_text_style_l00.timer/(float)g_fading_text_layouts_l00[g_fading_text_style_l00.layout].duration)*2.0f;
    else alpha=1.0f;
    text_draw_caption_line(i,alpha);
   }
   break;
  case 1: case 2:
   {
   int j=0;
   if(j<g_fading_text_layouts_l00[g_fading_text_style_l00.layout].count) do {
    int next=j+1;
    text_draw_fading_line(j,1.0f-((float)g_fading_text_style_l00.timer-(float)(g_fading_text_layouts_l00[g_fading_text_style_l00.layout].count-next)*(float)g_fading_text_style_l00.delay)/(float)g_fading_text_style_l00.fade);
    j=next;
   } while(j<g_fading_text_layouts_l00[g_fading_text_style_l00.layout].count);
   }
   break;
  }
  DoGifPaging();
 }
 gfx_set_clear_color_packet(0,0,0,FloatToInt(g_screen_black_fade_level*128.0f));
}

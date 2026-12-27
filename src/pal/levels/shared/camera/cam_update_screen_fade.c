#include "common.h"
#include "globals/view_params.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "globals/hud_float_params.h"
/* cam_update_screen_fade_pal, the PAL copy of cam_update_screen_fade: the same C, where the duration
   g_screen_fade_duration becomes (g_screen_fade_duration * 5 + 2) / 6. The division guard of that scale must
   end reorg's forward search from the first call (retail keeps its slot empty), hence
   -frac2-sticky-volatile-refs on this unit. */

/* The counter pair gives a ratio; the three bytes and four floats are interpolated with it and
   stored in the record. Retail reaches the byte and float tables through the assembler's
   absolute macro form (MACRO_ADDR arrays), also when the load lands in a call's delay slot. */
extern int g_screen_fade_timer __attribute__((sda));
extern int g_screen_fade_duration __attribute__((sda));
extern float g_screen_fade_scale_l00 __attribute__((sda));

extern unsigned char g_fog_color_red_l00[] MACRO_ADDR;
extern unsigned char g_fog_color_green_l00[] MACRO_ADDR;
extern unsigned char g_fog_color_blue_l00[] MACRO_ADDR;
extern float g_screen_fade_scale_2_l00[] MACRO_ADDR;
extern float g_fog_near_l00[] MACRO_ADDR;
extern float g_fog_far_l00[] MACRO_ADDR;
extern float g_fog_near_intensity_l00[] MACRO_ADDR;
extern float g_fog_far_intensity_l00[] MACRO_ADDR;

extern ViewParams g_view_params_l00;

/* Fades the fog colour and distances toward white while the screen fade timer runs (PAL: 50 Hz duration). */
void cam_update_screen_fade_pal(void)
{
    float ratio;

    if (g_screen_fade_timer <= 0) {
        return;
    }
    fast_dec_word_timer(&g_screen_fade_timer);
    ratio = IntToFloat(g_screen_fade_timer) / IntToFloat(PAL_FRAMES(g_screen_fade_duration));
    g_view_params_l00.fog_r =
        FloatToInt(IntToFloat(g_fog_color_red_l00[0]) + (255.0f - IntToFloat(g_fog_color_red_l00[0])) * ratio);
    g_view_params_l00.fog_g =
        FloatToInt(IntToFloat(g_fog_color_green_l00[0]) + (255.0f - IntToFloat(g_fog_color_green_l00[0])) * ratio);
    g_view_params_l00.fog_b =
        FloatToInt(IntToFloat(g_fog_color_blue_l00[0]) + (255.0f - IntToFloat(g_fog_color_blue_l00[0])) * ratio);
    g_view_params_l00.fog_near = g_fog_near_l00[0] + -g_fog_near_l00[0] * ratio;
    g_view_params_l00.fog_far =
        g_fog_far_l00[0] + (g_screen_fade_scale_2_l00[0] * (g_screen_fade_scale_l00 * 1024.0f) - g_fog_far_l00[0]) * ratio;
    g_view_params_l00.fog_near_value = g_fog_near_intensity_l00[0] + (255.0f - g_fog_near_intensity_l00[0]) * ratio;
    g_view_params_l00.fog_far_value = g_fog_far_intensity_l00[0] + (100.0f - g_fog_far_intensity_l00[0]) * ratio;
    UpdateViewContext();
}

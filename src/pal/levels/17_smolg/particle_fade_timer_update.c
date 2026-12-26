#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern float IntToFloat(int);
extern u32 D_L04_001B2E84_1 MACRO_ADDR;
extern int g_particle_life_step MACRO_ADDR;
extern int g_particle_delay_reload MACRO_ADDR;
extern float g_particle_fade_scale MACRO_ADDR;
extern int g_water_timer_fade_in_frames SDATA(ref_L04_003C6FE8_00);
extern float g_water_timer_fade_in_scale SDATA(ref_L04_003C6FE8_01);
extern float g_water_texture_scroll SDATA(ref_L04_003C6FE8_02);

/* Sets up the particle fade timer once (50 frames) and then keeps scrolling its texture offset. */
void particle_fade_timer_update_pal(Moby *moby)
{
    int period;

    switch (moby->state) {
    case 0:
        period = 0x32;
        D_L04_001B2E84_1 = 0;
        moby->state = 1;
        moby->update_dist = 0xFF;
        g_particle_life_step = period;
        g_water_timer_fade_in_frames = period;
        {
            float duration = IntToFloat(period);
            g_water_timer_fade_in_scale = 1.0f / duration;
        }
        g_particle_delay_reload = period;
        g_particle_fade_scale = 0.02f;
        break;
    case 1:
        {
            float t = g_water_texture_scroll - 0.003f;

            g_water_texture_scroll = t;
            if (t <= -8.0f)
                g_water_texture_scroll = t + 8.0f;
        }
        break;
    }
}

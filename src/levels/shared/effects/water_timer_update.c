#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"

extern u32 D_L04_001B2E84_1 MACRO_ADDR;
extern int g_particle_life_step MACRO_ADDR;
extern int g_particle_delay_reload MACRO_ADDR;
extern float g_particle_fade_scale MACRO_ADDR;
extern int g_water_timer_fade_in_frames SDATA(ref_L04_003C6FE8_00);
extern float g_water_timer_fade_in_scale SDATA(ref_L04_003C6FE8_01);
extern float g_water_texture_scroll SDATA(ref_L04_003C6FE8_02);

/* Update for a water timer object: starts a 60-frame countdown, then keeps scrolling the water texture. */
void water_timer_update(Moby *moby)
{
    int frames;

    switch (moby->state) {
    case 0:
        frames = 0x3C;
        D_L04_001B2E84_1 = 0;
        moby->state = 1;
        moby->update_dist = 0xFF;
        g_particle_life_step = frames;
        g_water_timer_fade_in_frames = frames;
        {
            float duration = IntToFloat(frames);
            g_water_timer_fade_in_scale = 1.0f / duration;
        }
        g_particle_delay_reload = frames;
        g_particle_fade_scale = PER_SEC(1);
        break;
    case 1:
        {
            float scroll = g_water_texture_scroll - 0.0025f;

            g_water_texture_scroll = scroll;
            if (scroll <= -8.0f)
                g_water_texture_scroll = scroll + 8.0f;
        }
        break;
    }
}

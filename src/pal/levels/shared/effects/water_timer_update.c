#include "common.h"
#include "vector_math.h"

extern u32 D_L04_001B2E84_1 MACRO_ADDR;
extern int g_particle_life_step MACRO_ADDR;
extern int g_particle_delay_reload MACRO_ADDR;
extern float g_particle_fade_scale MACRO_ADDR;
extern int g_water_timer_fade_in_frames SDATA(ref_L04_003C6FE8_00);
extern float g_water_timer_fade_in_scale SDATA(ref_L04_003C6FE8_01);
extern float g_water_texture_scroll SDATA(ref_L04_003C6FE8_02);

/* Runs the water timer: on the first call it sets up the particle timing values (PAL: 50 Hz), then it scrolls a texture offset every frame. */
void water_timer_update_pal(u8 *moby)
{
    int frames;

    switch (moby[0x20]) {
    case 0:
        frames = 0x32;
        D_L04_001B2E84_1 = 0;
        moby[0x20] = 1;
        moby[0x30] = 0xFF;
        g_particle_life_step = frames;
        g_water_timer_fade_in_frames = frames;
        {
            float duration = IntToFloat(frames);
            g_water_timer_fade_in_scale = 1.0f / duration;
        }
        g_particle_delay_reload = frames;
        g_particle_fade_scale = 0.02f;
        break;
    case 1:
        {
            float scroll = g_water_texture_scroll - 0.003f;

            g_water_texture_scroll = scroll;
            if (scroll <= -8.0f)
                g_water_texture_scroll = scroll + 8.0f;
        }
        break;
    }
}

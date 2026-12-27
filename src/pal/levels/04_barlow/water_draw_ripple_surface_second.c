#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/text.h"
#include "game/particles.h"
/* water_draw_ripple_surface_second_pal, the PAL copy of water_draw_ripple_surface_second: the same C, where the 1/60 time step becomes
   0.020000001f, the wave rate is scaled to 50 Hz as PAL_FRAMES(x), and the phase factor grows by 6/5. */
#include "structs/moby.h"

typedef struct { Vec2f p[2]; } WaveRates;
extern int g_water_second_ripple_vertex_counts[2] __attribute__((sda));
extern float *g_water_second_ripple_positions[2] __attribute__((sda));
extern float *g_water_second_ripple_uvs[2] __attribute__((sda));
extern unsigned int *g_water_second_ripple_colors[2] __attribute__((sda));
extern float *g_water_second_ripple_base_vertices[2] __attribute__((sda));
extern float *g_water_second_ripple_base_uvs[2] __attribute__((sda));
extern int g_water_second_gs_register_value __attribute__((sda));
extern int g_water_second_effect_texture __attribute__((sda));
extern int g_water_l04_second_alpha_2 __attribute__((sda));
extern float g_water_second_wave_segment_count __attribute__((sda));
extern float g_water_second_ripple_segment_count __attribute__((sda));
extern float g_water_second_wave_height __attribute__((sda));
extern float g_water_second_time_scale __attribute__((sda));
extern WaveRates g_water_second_wave_rates __attribute__((nosda));
extern int g_level_frame_count_l04 MACRO_ADDR;
/* Draws the second water surface variant: a ring of ripple vertices that wave up and down, with scrolling textures (PAL: 50 Hz timing). */
void water_draw_ripple_surface_second_pal(Moby *moby)
{
    float *ripple_state = moby->pvars;
    float time;
    int red, green, blue;
    int colour;
    int group, i, uv_group, uv_i, draw_group;

    time = (IntToFloat(g_level_frame_count_l04) * 0.020000001f) * g_water_second_time_scale;
    VU1_addGSregister(GS_REG_TEX0, GetEffectTextureDescriptor(g_water_second_effect_texture));
    VU1_addGSregister(GS_REG_ALPHA, ((u64)g_water_second_gs_register_value<<32)|0x44);
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    {
        float delta = 360.0f / ((g_water_second_ripple_segment_count * 5.0f + 2.0f) * 0.16666667f);
        ripple_state[0] = ripple_state[1];
        ripple_state[1] = FastAddRotations(ripple_state[1], delta * PAL_SPEED(DEG_PER_SEC(1)));
    }
    get_moby_color(moby, &red, &green, &blue);
    {
        int high = (g_water_l04_second_alpha_2 << 24) | (blue << 16);
        int rgb = high | (green << 8);
        colour = rgb | red;
    }
    for (group = 0; group < 2; group++) {
        for (i = 0; i < g_water_second_ripple_vertex_counts[group]; i++) {
            float *v = &g_water_second_ripple_base_vertices[group][i * 3];
            float wave = FastSin(FastAddRotations(
                FastNormalizeAngle((fast_fmod(
                    square_root(v[0] * v[0] + v[1] * v[1]),
                    g_water_second_wave_segment_count) * DEG(360)) / g_water_second_wave_segment_count),
                ripple_state[1]));
            float height = g_water_second_wave_height * wave;
            g_water_second_ripple_positions[group][i * 3] = v[0] + moby->position[0];
            g_water_second_ripple_positions[group][i * 3 + 1] = v[1] + moby->position[1];
            g_water_second_ripple_positions[group][i * 3 + 2] = (v[2] + moby->position[2]) + height;
            g_water_second_ripple_colors[group][i] = colour;
        }
    }
    for (group = 0; group < 2; group++) {
        for (uv_group = 0; uv_group < 2; uv_group++) {
            for (uv_i = 0; uv_i < g_water_second_ripple_vertex_counts[uv_group]; uv_i++) {
                WaveRates rates = g_water_second_wave_rates;
                g_water_second_ripple_uvs[uv_group][uv_i*2]=g_water_second_ripple_base_uvs[uv_group][uv_i*2]+fast_fmod(time*rates.p[group].x,1.0f);
                g_water_second_ripple_uvs[uv_group][uv_i*2+1]=g_water_second_ripple_base_uvs[uv_group][uv_i*2+1]+fast_fmod(time*rates.p[group].y,1.0f);
            }
        }
        font_queue_vu_state();
        for (draw_group = 0; draw_group < 2; draw_group++)
            part_draw_glint_effect(g_water_second_ripple_vertex_counts[draw_group],g_water_second_ripple_positions[draw_group],g_water_second_ripple_colors[draw_group],g_water_second_ripple_uvs[draw_group],1);
    }
}

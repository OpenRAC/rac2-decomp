#include "include_asm.h"
#include "names.h"

/* func_PAL_L01_0041C0D8, the PAL copy of func_L01_00416C08: the same C, where 255 becomes 212 and 0.00392157f becomes 0.004716981f. */

#include "common.h"
extern void FastVecScale(void *, void *, float);
extern void moby_transform_joint_to_world(void *, int, void *);
extern float moby_get_anim_value(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int fast_dec_word_timer(void *);
extern float IntToFloat(int);
extern float math_fabs(float);
extern int FastTweenColor(int, int, float);
extern int FloatToInt(float);
extern unsigned char *part_spawn_fading(void *, int, unsigned char, int, int, int, int, float);
extern char g_camera_l01_position[];
extern int g_oozla_glow_ring_color_from __attribute__((sda));
extern int g_oozla_glow_ring_color_to __attribute__((sda));
extern int g_oozla_glow_ring_blend_flag __attribute__((sda));
extern int g_oozla_glow_ring_texture_index __attribute__((sda));
/* Draws four pulsing glow rings between the moby and camera, fading with distance.
 * Adapted from RAC1 update_gold_bolt_glow_rings (GPL-3.0). */
void gfx_draw_glow_rings_pal(char *moby) {
    char *vars = *(char **)(moby + 0x68);
    float ring_pos[4], center[4], step[4];
    float scale = 1.0f;
    int i;
    float *phase, *speed, *size;
    int *timer;
    if (*(unsigned char *)(moby + 0x20) == 1)
        FastVecScale(center, moby, 0.0009765625f);
    else {
        moby_transform_joint_to_world(moby, 0, center);
        scale = (160.0f - moby_get_anim_value(moby)) * 0.1f;
        if (scale > 1.0f) scale = 1.0f;
    }
    FastVecSub(ring_pos, g_camera_l01_position, center);
    vec_scale_to_length(ring_pos, ring_pos, -0.3f);
    vec_scale_to_length(step, ring_pos, 0.1f);
    FastVecAdd(ring_pos, ring_pos, center);
    phase = (float *)(vars + 0x20);
    speed = (float *)(vars + 0x30);
    timer = (int *)(vars + 0x40);
    size = (float *)(vars + 0x50);
    for (i = 0; i < 4; i++) {
        float value = phase[i] + speed[i];
        float fade;
        int color;
        phase[i] = value;
        if (255.0f <= value) phase[i] = value - 255.0f;
        else if (value <= 0.0f) phase[i] = value + 255.0f;
        if (fast_dec_word_timer((int *)(vars + 0x40) + i)) timer[i] = 212;
        fade = IntToFloat(212 - timer[i]) * 0.004716981f;
        color = FastTweenColor(g_oozla_glow_ring_color_from, g_oozla_glow_ring_color_to,
            math_fabs(0.5f - fade));
        part_spawn_fading(ring_pos, color, (unsigned char)FloatToInt(phase[i]), g_oozla_glow_ring_texture_index,
            g_oozla_glow_ring_blend_flag, 2, 0, size[i] * scale);
        FastVecAdd(ring_pos, ring_pos, step);
    }
}

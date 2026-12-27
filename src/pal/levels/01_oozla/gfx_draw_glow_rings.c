#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/particles.h"

/* gfx_draw_glow_rings_pal, the PAL copy of gfx_draw_glow_rings: the same C, where 255 becomes 212 and 0.00392157f becomes 0.004716981f. */

#include "pvars/gold_bolt4688.h"
#include "structs/moby.h"
extern CameraSystem g_camera_l01;
extern int g_oozla_glow_ring_color_from __attribute__((sda));
extern int g_oozla_glow_ring_color_to __attribute__((sda));
extern int g_oozla_glow_ring_blend_flag __attribute__((sda));
extern int g_oozla_glow_ring_texture_index __attribute__((sda));
/* Draws four pulsing glow rings between the moby and camera, fading with distance.
 * Adapted from RAC1 update_gold_bolt_glow_rings (GPL-3.0). */
void gfx_draw_glow_rings_pal(Moby *moby) {
    GoldBolt4688Vars *vars = moby->pvars;
    float ring_pos[4], center[4], ring_step[4];
    float scale = 1.0f;
    int i;
    float *phase, *speed, *size;
    int *timer;
    if (moby->state == 1)
        FastVecScale(center, moby, 0.0009765625f);
    else {
        moby_transform_joint_to_world(moby, 0, center);
        scale = (160.0f - moby_get_anim_value(moby)) * 0.1f;
        if (scale > 1.0f) scale = 1.0f;
    }
    FastVecSub(ring_pos, g_camera_l01.pos, center);
    vec_scale_to_length(ring_pos, ring_pos, -0.3f);
    vec_scale_to_length(ring_step, ring_pos, 0.1f);
    FastVecAdd(ring_pos, ring_pos, center);
    phase = (float *)vars->phases;
    speed = (float *)&vars->unk_30;
    timer = (int *)vars->timers;
    size = (float *)&vars->unk_50;
    for (i = 0; i < 4; i++) {
        float new_phase = phase[i] + speed[i];
        float timer_fraction;
        int color;
        phase[i] = new_phase;
        if (255.0f <= new_phase) phase[i] = new_phase - 255.0f;
        else if (new_phase <= 0.0f) phase[i] = new_phase + 255.0f;
        if (fast_dec_word_timer((int *)vars->timers + i)) timer[i] = 212;
        timer_fraction = IntToFloat(212 - timer[i]) * 0.004716981f;
        color = FastTweenColor(g_oozla_glow_ring_color_from, g_oozla_glow_ring_color_to,
            math_fabs(0.5f - timer_fraction));
        part_spawn_fading(ring_pos, color, (unsigned char)FloatToInt(phase[i]), g_oozla_glow_ring_texture_index,
            g_oozla_glow_ring_blend_flag, 2, 0, size[i] * scale);
        FastVecAdd(ring_pos, ring_pos, ring_step);
    }
}

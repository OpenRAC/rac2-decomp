#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vector_math.h"

/* The parts of the bolt's own data that this file reads. */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ GlowRings rings;
} BoltVars;

#define BOLT_STATE_1 1 /* in this state the middle of its bounding sphere is used, not a joint */

extern float moby_get_anim_value(Moby *moby);
extern int math_fast_float_d(void *timer); /* FastDecTimer for a 32-bit timer */
/* KEPT: the float last: retail sets up the arguments in that order. */
extern Particle *part_spawn_fading(void *position, int color, u8 spin, int texture_type, int blends, int life,
                                   int follows_hero, float size);
extern f32 g_level_origin_vec[]; /* the position of the camera */
extern int g_bolt_glow_ring_color_a __attribute__((sda));
extern int g_bolt_glow_ring_color_b __attribute__((sda));
extern int g_bolt_glow_ring_blend_flag __attribute__((sda));
extern int g_bolt_glow_ring_sprite_index __attribute__((sda)); /* a particle type: its first picture */

/* Draws four pulsing glow rings between the moby and camera, fading with distance.
 * Adapted from RAC1 update_gold_bolt_glow_rings (GPL-3.0). */
void part_draw_bolt_glow_rings(Moby *moby)
{
    BoltVars *vars = moby->pvars;
    float ring_position[4], center[4], ring_step[4];
    float scale = 1.0f;
    int i;
    float *spin, *spin_speed, *size;
    int *timer;

    if (moby->state == BOLT_STATE_1) {
        FastVecScale(center, moby->bsphere, 0.0009765625f /* 1 / 1024 */);
    } else {
        moby_transform_joint_to_world(moby, 0, center);
        scale = (160.0f - moby_get_anim_value(moby)) * 0.1f;
        if (scale > 1.0f) {
            scale = 1.0f;
        }
    }
    FastVecSub(ring_position, g_level_origin_vec, center);
    vec_scale_to_length(ring_position, ring_position, -0.3f);
    vec_scale_to_length(ring_step, ring_position, 0.1f);
    FastVecAdd(ring_position, ring_position, center);
    spin = vars->rings.spin;
    spin_speed = vars->rings.spin_speed;
    timer = vars->rings.timer;
    size = vars->rings.size;
    for (i = 0; i < GLOW_RING_COUNT; i++) {
        float new_spin = spin[i] + spin_speed[i];
        float progress;
        int color;

        spin[i] = new_spin;
        if (GLOW_RING_TURN <= new_spin) {
            spin[i] = new_spin - GLOW_RING_TURN;
        } else if (new_spin <= 0.0f) {
            spin[i] = new_spin + GLOW_RING_TURN;
        }
        if (math_fast_float_d(vars->rings.timer + i)) {
            timer[i] = GLOW_RING_PERIOD;
        }
        progress = IntToFloat(GLOW_RING_PERIOD - timer[i]) * 0.003921569f /* 1 / 255 */;
        color = FastTweenColor(g_bolt_glow_ring_color_a, g_bolt_glow_ring_color_b, math_fabs(0.5f - progress));
        part_spawn_fading(ring_position, color, (u8)FloatToInt(spin[i]), g_bolt_glow_ring_sprite_index,
                          g_bolt_glow_ring_blend_flag, 2, 0, size[i] * scale);
        FastVecAdd(ring_position, ring_position, ring_step);
    }
}

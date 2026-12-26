#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/gadgetron_hound.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

/* object_pull_toward_hero_pal, the PAL copy of object_pull_toward_hero: the same C, where rename anim_start_blended becomes anim_start_blended_pal; scale g_pull_decay_value. */

extern u8 g_pull_anim_index;
extern u8 *g_hero_l04_moby;
extern f32 g_pull_step_speed __attribute__((sda));
extern f32 g_pull_side_speed __attribute__((sda));
extern f32 g_pull_base_scale __attribute__((sda));
extern int g_pull_decay_value __attribute__((sda));
extern f32 g_pull_min_value __attribute__((sda));
extern void anim_start_blended_pal(void *, int, int, int);

/* Pulls the moby toward the hero while it shrinks. Returns 1 when the hero is gone or can no longer be followed (PAL: 50 Hz timings). */
int object_pull_toward_hero_pal(Moby *moby) {
    float delta[4];
    GadgetronHoundVars *vars = moby->pvars;
    float heading, length, step, ratio, angle, minimum, scale, decay;
    u8 *target;
    int result;
    if (moby->next_seq != g_pull_anim_index)
        anim_start_blended_pal(moby, g_pull_anim_index, 0, 8);
    if (g_hero_l04_moby) {
        heading = fast_arc_tan(moby->position[0] - *(float *)(g_hero_l04_moby + 0x10),
                               moby->position[1] - *(float *)(g_hero_l04_moby + 0x14));
        angle = FastAddRotations(moby->rot[2],
            fast_subtract_rotations(heading, moby->rot[2]) * 0.1f);
        target = g_hero_l04_moby + 0x10;
        moby->rot[2] = angle;
        FastVecSub((char *)delta, (char *)target, moby->position);
        delta[2] -= vars->fall_speed;
        length = FastVecLength(delta);
        if (length != 0.0f) {
            float fraction;
            step = g_pull_step_speed * PAL_SPEED(PER_SEC(1));
            if (length < step)
                step = length;
            fraction = step / length;
            FastVecScale(delta, delta, fraction);
            FastVecAdd(moby->position, moby->position, delta);
            delta[0] = FastCos(FastAddRotations(heading, DEG(90))) * PAL_SPEED(PER_SEC(1)) * g_pull_side_speed;
            delta[1] = FastSin(FastAddRotations(heading, DEG(90))) * PAL_SPEED(PER_SEC(1)) * g_pull_side_speed;
            delta[2] = 0.0f;
            FastVecAdd(moby->position, moby->position, delta);
        }
        decay = IntToFloat(PAL_FRAMES(g_pull_decay_value));
        minimum = g_pull_min_value;
        moby->scale -= vars->full_scale / decay;
        if (moby->scale < minimum)
            moby->scale = minimum;
        ratio = moby->scale / vars->full_scale;
        if (ratio > 1.0f)
            ratio = 1.0f;
        scale = g_pull_base_scale + (vars->info.aim_height - g_pull_base_scale) * ratio;
        {
            u8 *hero = g_hero_l04_moby;
            vars->fall_speed = scale;
            if (!hero || hero[0x20] == 0x5A || (s8)hero[0x20] < 0)
                result = 1;
            else
                result = 0;
            return result;
        }
    }
    result = 1;
    return result;
}

#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "pvars/grulch.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} GrulchUpdatePulledInGActiveOrbL17;

/* grulch_update_pulled_in_pal, the PAL copy of grulch_update_pulled_in: the same C, where rename anim_start_blended becomes anim_start_blended_pal; scale g_grulch_pull_decay. */

extern u8 g_grulch_anim_index;
extern u8 *g_active_orb_l17;
extern f32 g_grulch_pull_speed __attribute__((sda));
extern f32 g_grulch_pull_drift_speed __attribute__((sda));
extern f32 g_grulch_pull_min_scale __attribute__((sda));
extern int g_grulch_pull_decay __attribute__((sda));
extern f32 g_grulch_pull_minimum __attribute__((sda));
extern void anim_start_blended_pal(void *, int, int, int);

/* Grulch while it is being pulled toward the target hero (PAL: 50 Hz values): moves it in, shrinks it, and returns 1 when the pull is over. */
int grulch_update_pulled_in_pal(Moby *object) {
    float delta[4];
    GrulchVars *data = object->pvars;
    float heading, length, step, ratio, angle, minimum, scale, decay;
    u8 *target;
    int result;
    if (object->next_seq != g_grulch_anim_index)
        anim_start_blended_pal(object, g_grulch_anim_index, 0, 8);
    if (g_active_orb_l17) {
        heading = fast_arc_tan(object->position[0] - ((GrulchUpdatePulledInGActiveOrbL17 *)g_active_orb_l17)->unk_10,
                               object->position[1] - ((GrulchUpdatePulledInGActiveOrbL17 *)g_active_orb_l17)->unk_14);
        angle = FastAddRotations(object->rot[2],
            fast_subtract_rotations(heading, object->rot[2]) * 0.1f);
        target = g_active_orb_l17 + 0x10;
        object->rot[2] = angle;
        FastVecSub(delta, target, object->position);
        delta[2] -= data->fall_speed;
        length = FastVecLength(delta);
        if (length != 0.0f) {
            float fraction;
            step = g_grulch_pull_speed * PAL_SPEED(PER_SEC(1));
            if (length < step)
                step = length;
            fraction = step / length;
            FastVecScale(delta, delta, fraction);
            FastVecAdd(object->position, object->position, delta);
            delta[0] = FastCos(FastAddRotations(heading, DEG(90))) * PAL_SPEED(PER_SEC(1)) * g_grulch_pull_drift_speed;
            delta[1] = FastSin(FastAddRotations(heading, DEG(90))) * PAL_SPEED(PER_SEC(1)) * g_grulch_pull_drift_speed;
            delta[2] = 0.0f;
            FastVecAdd(object->position, object->position, delta);
        }
        decay = IntToFloat(PAL_FRAMES(g_grulch_pull_decay));
        minimum = g_grulch_pull_minimum;
        object->scale -= data->full_scale / decay;
        if (object->scale < minimum)
            object->scale = minimum;
        ratio = object->scale / data->full_scale;
        if (ratio > 1.0f)
            ratio = 1.0f;
        scale = g_grulch_pull_min_scale + (data->info.aim_height - g_grulch_pull_min_scale) * ratio;
        {
            u8 *hero = g_active_orb_l17;
            data->fall_speed = scale;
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

#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

extern float g_keep_near_yaw_rate __attribute__((sda));
extern float g_keep_near_pitch_rate __attribute__((sda));
extern float g_keep_near_turn_rate __attribute__((sda));
extern float g_keep_near_param_a __attribute__((sda));
extern float g_keep_near_param_b __attribute__((sda));
extern float g_keep_near_param_c __attribute__((sda));
extern float g_keep_near_limit __attribute__((sda));
extern float g_keep_near_scale __attribute__((sda));
extern void moby_turn_toward_target_any(void *, void *, void *, float, float, float);

/* Keeps the moby close to its target or the hero. It eases along, backs off when too near the hero, and jumps back to its start spot when stuck for a while. */
void moby_keep_near_target_or_hero(Moby *object, char *state)
{
    float difference[4], offset[4];
    float distance, angle, correction, speed;
    int hit;
    char *target;
    FastVecSub(difference, state, object->position);
    distance = vec_distance_xy(object->position, g_hero.motion.pos);
    vec_distance_xy(object->position, state);
    switch (object->command) {
    case 0:
        moby_turn_toward_target_any(object, state, state + 0x30,
                           DEG_PER_SEC(6), DEG_PER_SEC(3), DEG_PER_SEC(660));
        object->command = 2;
        break;
    case 2:
        target = *(char **)(state + 0x28);
        if (!target)
            moby_turn_toward_target_any(object, state, state + 0x30,
                               DEG_PER_SEC(6), DEG_PER_SEC(3), DEG_PER_SEC(660));
        else
            moby_turn_toward_target_any(object, target + 0x10, state + 0x30,
                               g_keep_near_yaw_rate * DEG_PER_SEC_SQ(1),
                               g_keep_near_pitch_rate * DEG_PER_SEC_SQ(1),
                               g_keep_near_turn_rate * DEG_PER_SEC(1));
        FastVecScale(difference, difference, 0.04f);
        FastVecSub(difference, difference, state + 0x10);
        if (distance > 1.3f)
            FastVecScale(difference, difference, 0.13f);
        else
            FastVecScale(difference, difference, 0.25f);
        difference[2] *= 0.9f;
        FastVecAdd(state + 0x10, state + 0x10, difference);
        if (object->state == 2)
            clamp_vector_length(state + 0x10, state + 0x10, 0.045f);
        hit = moby_move_and_collide(object, state + 0x10, 0, 1.0f, 0.5f, 0.0f);
        speed = FastVecLength(state + 0x10);
        if (hit) {
            if (speed < 0.005f) {
                if (++*(unsigned char *)(state + 0x26) > 20 && !object->in_view) {
                    qcopy(object->position, state);
                    *(unsigned char *)(state + 0x26) = 0;
                }
            }
        } else {
            *(unsigned char *)(state + 0x26) = 0;
        }
        if (distance < 1.1f) {
            correction = 1.1f - distance;
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0],
                                      g_hero.motion.pos[1] - object->position[1]);
            *(float *)(state + 0x10) -= correction * FastCos(angle) * 0.1f;
            *(float *)(state + 0x14) -= correction * FastSin(angle) * 0.1f;
        }
        break;
    default:
        object->command = 0;
        if (distance > 1.3f) object->command = 2;
        break;
    }
    *(float *)(state + 0x54) = FastAddRotations(*(float *)(state + 0x54), g_keep_near_limit);
    FastVecScale(offset, object->rot_rows[2], *(float *)(state + 0x50));
    FastVecSub(object->position, object->position, offset);
    *(float *)(state + 0x50) = FastSin(*(float *)(state + 0x54)) * g_keep_near_scale;
    FastVecScale(offset, object->rot_rows[2], *(float *)(state + 0x50));
    FastVecAdd(object->position, object->position, offset);
    moby_wobble(object, state + 0x48, state + 0x4c, g_keep_near_param_a, g_keep_near_param_b, g_keep_near_param_c);
}

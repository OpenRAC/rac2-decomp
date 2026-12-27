#include "common.h"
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
extern void moby_aim_part_at_target(void *, void *, void *, float, float, float);

/* Moves a Synthenoid: it follows the player, keeps its distance and bobs up and down (PAL: 50 Hz rates). */
void synthenoid_update_movement_pal_2_l00(Moby *object, char *state)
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
        moby_aim_part_at_target(object, state, state + 0x30,
                           0.0025132746f, 0.0012566373f, 0.2303835f);
        object->command = 2;
        break;
    case 2:
        target = *(char **)(state + 0x28);
        if (!target)
            moby_aim_part_at_target(object, state, state + 0x30,
                               0.0025132746f, 0.0012566373f, 0.2303835f);
        else
            moby_aim_part_at_target(object, target + 0x10, state + 0x30,
                               g_keep_near_yaw_rate * 6.981318e-6f,
                               g_keep_near_pitch_rate * 6.981318e-6f,
                               g_keep_near_turn_rate * 0.0003490659f);
        FastVecScale(difference, difference, 0.048f);
        FastVecSub(difference, difference, state + 0x10);
        if (distance > 1.3f)
            FastVecScale(difference, difference, 0.1872f);
        else
            FastVecScale(difference, difference, 0.36f);
        difference[2] *= 0.88f;
        FastVecAdd(state + 0x10, state + 0x10, difference);
        if (object->state == 2)
            clamp_vector_length(state + 0x10, state + 0x10, 0.054000005f);
        hit = moby_move_and_collide(object, state + 0x10, 0, 1.0f, 0.5f, 0.0f);
        speed = FastVecLength(state + 0x10);
        if (hit) {
            if (speed < 0.005f) {
                if (++*(unsigned char *)(state + 0x26) > 17 && !object->in_view) {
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
            *(float *)(state + 0x10) -= correction * FastCos(angle) * 0.14400001f;
            *(float *)(state + 0x14) -= correction * FastSin(angle) * 0.14400001f;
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

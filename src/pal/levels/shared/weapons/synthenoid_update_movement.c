#include "common.h"

#include "structs/moby.h"
#include "pvars/kilonoid.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
extern float g_synthenoid_yaw_rate __attribute__((sda));
extern float g_synthenoid_pitch_rate __attribute__((sda));
extern float g_synthenoid_turn_rate __attribute__((sda));
extern float g_synthenoid_move_param __attribute__((sda));
extern float g_synthenoid_move_param_b __attribute__((sda));
extern float g_synthenoid_move_param_c __attribute__((sda));
extern float g_synthenoid_turn_limit __attribute__((sda));
extern float g_synthenoid_turn_scale __attribute__((sda));
extern void moby_turn_toward_target_l00(void *, void *, void *, float, float, float);

/* Moves a Synthenoid: it follows the player, keeps its distance and bobs up and down (PAL). */
void synthenoid_update_movement_l00_pal(Moby *object, KilonoidVars *state)
{
    float difference[4], offset[4];
    float distance, angle, correction, speed;
    int hit;
    Moby *target;
    FastVecSub(difference, state, object->position);
    distance = vec_distance_xy(object->position, g_hero.motion.pos);
    vec_distance_xy(object->position, state);
    switch (object->command) {
    case 0:
        moby_turn_toward_target_l00(object, state, &state->unk_30,
                           0.0025132746f, 0.0012566373f, 0.2303835f);
        object->command = 2;
        break;
    case 2:
        target = state->target;
        if (!target)
            moby_turn_toward_target_l00(object, state, &state->unk_30,
                               0.0025132746f, 0.0012566373f, 0.2303835f);
        else
            moby_turn_toward_target_l00(object, target->position, &state->unk_30,
                               g_synthenoid_yaw_rate * 6.981318e-6f,
                               g_synthenoid_pitch_rate * 6.981318e-6f,
                               g_synthenoid_turn_rate * 0.0003490659f);
        FastVecScale(difference, difference, 0.048f);
        FastVecSub(difference, difference, &state->unk_10);
        if (distance > 1.3f)
            FastVecScale(difference, difference, 0.1872f);
        else
            FastVecScale(difference, difference, 0.36f);
        difference[2] *= 0.88f;
        FastVecAdd(&state->unk_10, &state->unk_10, difference);
        if (object->state == 2)
            clamp_vector_length(&state->unk_10, &state->unk_10, 0.054000005f);
        hit = moby_move_and_collide(object, &state->unk_10, 0, 1.0f, 0.5f, 0.0f);
        speed = FastVecLength(&state->unk_10);
        if (hit) {
            if (speed < 0.005f) {
                if (++*(unsigned char *)&state->unk_26 > 17 && !object->in_view) {
                    qcopy(object->position, state);
                    state->unk_26 = 0;
                }
            }
        } else {
            state->unk_26 = 0;
        }
        if (distance < 1.1f) {
            correction = 1.1f - distance;
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0],
                                      g_hero.motion.pos[1] - object->position[1]);
            state->unk_10 -= correction * FastCos(angle) * 0.14400001f;
            state->unk_14 -= correction * FastSin(angle) * 0.14400001f;
        }
        break;
    default:
        object->command = 0;
        if (distance > 1.3f) object->command = 2;
        break;
    }
    state->radius = FastAddRotations(state->radius, g_synthenoid_turn_limit);
    FastVecScale(offset, object->rot_rows[2], *(float *)&state->unk_50);
    FastVecSub(object->position, object->position, offset);
    *(float *)&state->unk_50 = FastSin(state->radius) * g_synthenoid_turn_scale;
    FastVecScale(offset, object->rot_rows[2], *(float *)&state->unk_50);
    FastVecAdd(object->position, object->position, offset);
    moby_wobble(object, &state->height, &state->speed, g_synthenoid_move_param, g_synthenoid_move_param_b, g_synthenoid_move_param_c);
}

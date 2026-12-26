#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "pvars/kilonoid.h"
#include "structs/hero.h"
extern float g_synthenoid_yaw_rate __attribute__((sda));
extern float g_synthenoid_pitch_rate __attribute__((sda));
extern float g_synthenoid_turn_rate __attribute__((sda));
extern float g_synthenoid_move_param __attribute__((sda));
extern float g_synthenoid_move_param_b __attribute__((sda));
extern float g_synthenoid_move_param_c __attribute__((sda));
extern float g_synthenoid_turn_limit __attribute__((sda));
extern float g_synthenoid_turn_scale __attribute__((sda));
extern void ref_L00_003EBC68_00(void *, void *, void *);
extern float ref_L00_003EBC68_01(void *, void *);
extern void ref_L00_003EBC68_02(void *, void *, void *, float, float, float);
extern void ref_L00_003EBC68_03(void *, void *, float);
extern void ref_L00_003EBC68_04(void *, void *, void *);
extern void ref_L00_003EBC68_05(void *, void *, float);
extern int ref_L00_003EBC68_06(void *, void *, int, float, float, float);
extern float ref_L00_003EBC68_07(void *);
extern float ref_L00_003EBC68_08(float, float);
extern float ref_L00_003EBC68_09(float);
extern float ref_L00_003EBC68_10(float);
extern float ref_L00_003EBC68_11(float, float);
extern void ref_L00_003EBC68_12(void *, void *, void *, float, float, float);

/* Moves a Synthenoid: it follows the player, keeps its distance and bobs up and down (PAL). */
void synthenoid_l00_update_movement_pal(Moby *object, KilonoidVars *state)
{
    float difference[4], offset[4];
    float distance, angle, correction, speed;
    int hit;
    char *target;
    ref_L00_003EBC68_00(difference, state, object->position);
    distance = ref_L00_003EBC68_01(object->position, &g_hero.motion);
    ref_L00_003EBC68_01(object->position, state);
    switch (object->command) {
    case 0:
        ref_L00_003EBC68_02(object, state, &state->unk_30,
                           0.0025132746f, 0.0012566373f, 0.2303835f);
        object->command = 2;
        break;
    case 2:
        target = (char *)state->target;
        if (!target)
            ref_L00_003EBC68_02(object, state, &state->unk_30,
                               0.0025132746f, 0.0012566373f, 0.2303835f);
        else
            ref_L00_003EBC68_02(object, target + 0x10, &state->unk_30,
                               g_synthenoid_yaw_rate * 6.981318e-06f,
                               g_synthenoid_pitch_rate * 6.981318e-06f,
                               g_synthenoid_turn_rate * 0.0003490659f);
        ref_L00_003EBC68_03(difference, difference, 0.048f);
        ref_L00_003EBC68_00(difference, difference, &state->unk_10);
        if (distance > 1.3f)
            ref_L00_003EBC68_03(difference, difference, 0.1872f);
        else
            ref_L00_003EBC68_03(difference, difference, 0.36f);
        difference[2] *= 0.88f;
        ref_L00_003EBC68_04(&state->unk_10, &state->unk_10, difference);
        if (object->state == 2)
            ref_L00_003EBC68_05(&state->unk_10, &state->unk_10, 0.054000005f);
        hit = ref_L00_003EBC68_06(object, &state->unk_10, 0, 1.0f, 0.5f, 0.0f);
        speed = ref_L00_003EBC68_07(&state->unk_10);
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
            angle = ref_L00_003EBC68_08(g_hero.motion.pos[0] - object->position[0],
                                      g_hero.motion.pos[1] - object->position[1]);
            state->unk_10 -= correction * ref_L00_003EBC68_09(angle) * 0.14400001f;
            state->unk_14 -= correction * ref_L00_003EBC68_10(angle) * 0.14400001f;
        }
        break;
    default:
        object->command = 0;
        if (distance > 1.3f) object->command = 2;
        break;
    }
    state->radius = ref_L00_003EBC68_11(state->radius, g_synthenoid_turn_limit);
    ref_L00_003EBC68_03(offset, object->rot_rows[2], *(float *)&state->unk_50);
    ref_L00_003EBC68_00(object->position, object->position, offset);
    *(float *)&state->unk_50 = ref_L00_003EBC68_10(state->radius) * g_synthenoid_turn_scale;
    ref_L00_003EBC68_03(offset, object->rot_rows[2], *(float *)&state->unk_50);
    ref_L00_003EBC68_04(object->position, object->position, offset);
    ref_L00_003EBC68_12(object, &state->height, &state->speed, g_synthenoid_move_param, g_synthenoid_move_param_b, g_synthenoid_move_param_c);
}

#include "common.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "structs/pad.h"
#include "pvars/todano_lift.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern u8 *g_path_waypoint_table MACRO_ADDR;
typedef struct { u8 pad[0x74]; u8 active; u8 pad75[0x13]; u8 *owner; } LiftSound;
extern u8 g_lift_sound_table[];
extern u8 g_lift_sound_table_alt[];

/* Moves a lift between two heights and plays a sound while it moves. It carries the hero standing on it (PAL: 50 Hz timings). */
void UpdateTodanoLift_pal(Moby *object)
{
    VecQuad old_position;
    VecQuad displacement;
    TodanoLiftVars *vars = object->pvars;

    float target;
    float rate;
    float reference;
    int index;
    qcopy(&old_position, object->position);
    switch (object->state) {
    case 0:
        qcopy(vars->start_position, object->position);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (!flag_is_third_pending_set(object)) break;
        if (vars->direction)
            target = *(float *)(g_path_waypoint_table + vars->cuboid_index * 128 + 0x38);
        else
            target = vars->start_position[2];
        if (math_fabs(target - object->position[2]) < 2.0f) {
            reference = *(float *)(g_path_waypoint_table + vars->cuboid_index * 128 + 0x38);
            if (g_hero.ground_moby == object && g_hero.grounded_frames) {
                TryClaimNotice(8, 0x12EC, 1);
                if (g_pad_state.pressed & PAD_TRIANGLE)
                    vars->direction = (vars->direction + 1) & 1;
            } else if (vars->direction) {
                if (math_fabs(g_hero.motion.pos[2] - vars->start_position[2]) < 4.0f &&
                    vec_distance_xy(g_hero.motion.pos, object->position) < 24.0f)
                    vars->direction = 0;
            } else {
                if (math_fabs(g_hero.motion.pos[2] - reference) < 4.0f &&
                    vec_distance_xy(g_hero.motion.pos, object->position) < 24.0f)
                    vars->direction = 1;
            }
        }
        rate = PAL_ACCEL(PER_SEC_SQ(14));
        if (vars->direction) {
            if (g_hero.motion.pos[2] < object->position[2] - 1.0f &&
                IsPointInCuboid(g_hero.motion.pos, vars->cuboid_index)) {
                target += 3.0f;
                rate = PAL_ACCEL(PER_SEC_SQ(28));
            } else {
                target += 0.5f;
            }
        }
        math_step_value_toward_target(&object->position[2], (float *)(&vars->rise_velocity), target, PAL_ACCEL(PER_SEC_SQ(7)), rate, 0.6f);
        if (math_fabs(target - object->position[2]) < 0.8f) {
            index = vars->sound;
            if (index != -1) {
                LiftSound *sound = (LiftSound *)(index * 112 + (s32)g_lift_sound_table);
                if (sound->owner == object && sound->active)
                    snd_stop_voice(index);
            }
            vars->sound = -1;
        } else {
            LiftSound *sound = (LiftSound *)(vars->sound * 112 + (s32)g_lift_sound_table_alt);
            if (sound->owner != object || sound->active == 0)
                vars->sound = PlayMobySound(0, 4, (char *)object);
        }
    }
    FastVecSub(&displacement, object->position, &old_position);
    moby_ride_from_poses(&vars->ride, &displacement, object->rot, object->rot);
}

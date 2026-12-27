#include "common.h"
#include "enums/text_id.h"
#include "structs/cuboid.h"
#include "units.h"
#include "structs/pad.h"
#include "pvars/todano_lift.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/audio.h"

/* Position snapshots, height interpolation and the attached movement sound. */
extern Cuboid *g_cuboids_l12 MACRO_ADDR;

/* Moves a lift between two heights and plays a sound while it moves. It carries the hero standing on it. */
void UpdateTodanoLift(Moby *object)
{
    VecQuad oldPosition;
    VecQuad displacement;
    TodanoLiftVars *data = object->pvars;

    float target;
    float rate;
    float reference;
    int index;
    qcopy(&oldPosition, object->position);
    switch (object->state) {
    case 0:
        qcopy(data->start_position, object->position);
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (!moby_is_switched_on(object)) break;
        if (data->direction)
            target = g_cuboids_l12[data->cuboid_index].position[2];
        else
            target = data->start_position[2];
        if (math_fabs(target - object->position[2]) < 2.0f) {
            reference = g_cuboids_l12[data->cuboid_index].position[2];
            if (g_hero.ground_moby == object && g_hero.grounded_frames) {
                TryClaimNotice(8, TEXT_ACTIVATE_ELEVATOR, 1);
                if (g_pad_state.pressed & PAD_TRIANGLE)
                    data->direction = (data->direction + 1) & 1;
            } else if (data->direction) {
                if (math_fabs(g_hero.motion.pos[2] - data->start_position[2]) < 4.0f &&
                    vec_distance_xy(g_hero.motion.pos, object->position) < 24.0f)
                    data->direction = 0;
            } else {
                if (math_fabs(g_hero.motion.pos[2] - reference) < 4.0f &&
                    vec_distance_xy(g_hero.motion.pos, object->position) < 24.0f)
                    data->direction = 1;
            }
        }
        rate = PER_SEC_SQ(14);
        if (data->direction) {
            if (g_hero.motion.pos[2] < object->position[2] - 1.0f &&
                IsPointInCuboid(g_hero.motion.pos, data->cuboid_index)) {
                target += 3.0f;
                rate = PER_SEC_SQ(28);
            } else {
                target += 0.5f;
            }
        }
        math_step_value_toward_target(&object->position[2], (float *)(&data->rise_velocity), target, PER_SEC_SQ(7), rate, 0.5f);
        if (math_fabs(target - object->position[2]) < 0.8f) {
            index = data->sound;
            if (index != -1) {
                VoicePoolRow *sound = VOICE_ROW(index);
                if ((u8 *)sound->voice.moby == object && sound->voice.state)
                    snd_stop_voice(index);
            }
            data->sound = -1;
        } else {
            VoicePoolRow *sound = VOICE_ROW(data->sound);
            if ((u8 *)sound->voice.moby != object || sound->voice.state == VOICE_FREE)
                data->sound = PlayMobySound(0, 4, object);
        }
    }
    FastVecSub(&displacement, object->position, &oldPosition);
    moby_ride_from_poses(&data->ride, &displacement, object->rot, object->rot);
}

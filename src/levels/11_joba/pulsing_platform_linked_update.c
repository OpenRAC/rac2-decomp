#include "common.h"
#include "pvars/pulsing_platform_linked.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"


extern u8 *g_moby_l11_table;
extern VecQuad g_identity_l11_matrix __attribute__((sda));
extern s32 g_pulsing_platform_linked_counter __attribute__((sda));

/* Waits for its trigger object to become active, then bobs the object out and back in a smooth wave with a sound, and repeats. */
void pulsing_platform_linked_update(u8 *moby_arg) {
    f32 offset[4] __attribute__((aligned(16)));
    u8 *moby_table = g_moby_l11_table;
    Moby *entity = moby_arg;
    PulsingPlatformLinkedVars *state = entity->pvars;
    Moby *target = moby_table + state->target_index * 256;
    switch (entity->state) {
    case 0:
        state->ride.flags |= 4;
        entity->state = 1;
        state->wave_phase = 3.1415927410125732f;
        *(s32 *)&state->phase = 0;
        g_pulsing_platform_linked_counter = 0;
        qcopy(state->home, entity->position);
        /* fall through */
    case 1: {
        VoicePoolRow *sound_slot;
        if (state->has_target && target->state == 2) {
            sound_slot = VOICE_ROW(state->sound);
            if ((u8 *)sound_slot->voice.moby == entity) {
                if (!sound_slot->voice.state)
                    state->sound = PlayMobySound(0, 4, entity);
            } else {
                state->sound = PlayMobySound(0, 4, entity);
            }
            entity->state = 2;
            state->wave_phase = 3.1415927410125732f;
            *(s32 *)&state->phase = 0;
        }
        break;
    }
    case 2: {
        VoicePoolRow *sound_slot;
        state->phase += 0.05235988646745682f;
        state->wave_phase = FastAddRotations(state->wave_phase, 0.05235988646745682f);
        if (state->phase >= 3.1415927410125732f) {
            if (state->sound != -1) {
                sound_slot = VOICE_ROW(state->sound);
                if ((u8 *)sound_slot->voice.moby == entity && sound_slot->voice.state)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
            entity->state = 3;
        } else {
            vec_scale_to_length(offset, entity->rot_rows[1], -(FastCos(state->wave_phase) + 1.0f) * 4.0f);
            FastVecAdd(entity->position, offset, state->home);
        }
        break;
    }
    case 3: {
        VoicePoolRow *sound_slot;
        if (target->state != 2) {
            sound_slot = VOICE_ROW(state->sound);
            if ((u8 *)sound_slot->voice.moby == entity) {
                if (!sound_slot->voice.state)
                    state->sound = PlayMobySound(0, 4, entity);
            } else {
                state->sound = PlayMobySound(0, 4, entity);
            }
            entity->state = 4;
        }
        break;
    }
    case 4: {
        VoicePoolRow *sound_slot;
        state->phase += 0.05235988646745682f;
        state->wave_phase = FastAddRotations(state->wave_phase, 0.05235988646745682f);
        if (state->phase >= 6.2831854820251465f) {
            if (state->sound != -1) {
                sound_slot = VOICE_ROW(state->sound);
                if ((u8 *)sound_slot->voice.moby == entity && sound_slot->voice.state)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
            entity->state = 1;
            state->wave_phase = 3.1415927410125732f;
            *(s32 *)&state->phase = 0;
            qcopy(entity->position, state->home);
        } else {
            vec_scale_to_length(offset, entity->rot_rows[1], -(FastCos(state->wave_phase) + 1.0f) * 4.0f);
            FastVecAdd(entity->position, offset, state->home);
        }
        break;
    }
    }
    moby_ride_from_poses(&state->ride, &g_identity_l11_matrix, entity->rot, entity->rot);
}

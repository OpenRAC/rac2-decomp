#include "common.h"
#include "pal_units.h"
#include "game/audio.h"
#include "game/moby.h"
#include "vector_math.h"

#include "pvars/pulsing_platform_linked.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"
extern Moby *g_moby_pool_start_l11;
extern Vec4 g_zero_vector_l11 __attribute__((sda));
extern s32 g_pulsing_platform_linked_counter __attribute__((sda));

/* Waits for its trigger object to become active, then bobs the object out and back in a smooth
   wave with a sound, and repeats (PAL: 50 Hz step sizes). */
void pulsing_platform_linked_update_pal(u8 *moby_arg) {
    f32 offset[4] __attribute__((aligned(16)));
    Moby *moby_table = g_moby_pool_start_l11;
    Moby *entity = moby_arg;
    PulsingPlatformLinkedVars *state = entity->pvars;
    Moby *target = (unsigned char *)&moby_table->bsphere[state->target_index * 64];
    switch (entity->state) {
    case 0:
        state->ride.flags |= 4;
        entity->state = 1;
        state->wave_phase = PI;
        state->phase = 0;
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
            state->wave_phase = PI;
            state->phase = 0;
        }
        break;
    }
    case 2: {
        VoicePoolRow *sound_slot;
        state->phase += PAL_SPEED(PER_SEC(DEG(180)));
        state->wave_phase = FastAddRotations(state->wave_phase, PAL_SPEED(PER_SEC(DEG(180))));
        if (state->phase >= PI) {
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
        state->phase += PAL_SPEED(PER_SEC(DEG(180)));
        state->wave_phase = FastAddRotations(state->wave_phase, PAL_SPEED(PER_SEC(DEG(180))));
        if (state->phase >= (2 * PI)) {
            if (state->sound != -1) {
                sound_slot = VOICE_ROW(state->sound);
                if ((u8 *)sound_slot->voice.moby == entity && sound_slot->voice.state)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
            entity->state = 1;
            state->wave_phase = PI;
            state->phase = 0;
            qcopy(entity->position, state->home);
        } else {
            vec_scale_to_length(offset, entity->rot_rows[1], -(FastCos(state->wave_phase) + 1.0f) * 4.0f);
            FastVecAdd(entity->position, offset, state->home);
        }
        break;
    }
    }
    moby_ride_from_poses(&state->ride, &g_zero_vector_l11, entity->rot, entity->rot);
}

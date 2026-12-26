#include "include_asm.h"

#include "common.h"
#include "pvars/pulsing_platform_linked.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"
extern u8 *g_moby_l11_table;
extern SoundVoices g_sound_state;
extern VecQuad g_identity_l11_matrix __attribute__((sda));
extern s32 g_pulsing_platform_linked_counter __attribute__((sda));
extern f32 FastAddRotations(f32, f32);
extern f32 FastCos(f32);
extern void vec_scale_to_length(void *, void *, f32);
extern void FastVecAdd(void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern s32 PlayMobySound(s32, s32, u8 *);
extern void snd_stop_voice(s32);

/* Waits for its trigger object to become active, then bobs the object out and back in a smooth
   wave with a sound, and repeats (PAL: 50 Hz step sizes). */
void pulsing_platform_linked_update_pal(u8 *moby) {
    f32 offset[4] __attribute__((aligned(16)));
    u8 *moby_table = g_moby_l11_table;
    Moby *platform = moby;
    PulsingPlatformLinkedVars *state = platform->pvars;
    u8 *target = moby_table + state->target_index * 256;
    switch (platform->state) {
    case 0:
        state->ride.flags |= 4;
        platform->state = 1;
        state->wave_phase = 3.1415927410125732f;
        *(s32 *)&state->phase = 0;
        g_pulsing_platform_linked_counter = 0;
        qcopy(state->home, platform->position);
        /* fall through */
    case 1: {
        VoicePoolRow *sound_slot;
        if (state->has_target && *(u8 *)(target + 0x20) == 2) {
            sound_slot = VOICE_ROW(state->sound);
            if ((u8 *)sound_slot->voice.moby == platform) {
                if (!sound_slot->voice.state)
                    state->sound = PlayMobySound(0, 4, platform);
            } else {
                state->sound = PlayMobySound(0, 4, platform);
            }
            platform->state = 2;
            state->wave_phase = 3.1415927410125732f;
            *(s32 *)&state->phase = 0;
        }
        break;
    }
    case 2: {
        VoicePoolRow *sound_slot;
        state->phase += 0.062831864f;
        state->wave_phase = FastAddRotations(state->wave_phase, 0.062831864f);
        if (state->phase >= 3.1415927410125732f) {
            if (state->sound != -1) {
                sound_slot = VOICE_ROW(state->sound);
                if ((u8 *)sound_slot->voice.moby == platform && sound_slot->voice.state)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
            platform->state = 3;
        } else {
            vec_scale_to_length(offset, platform->rot_rows[1], -(FastCos(state->wave_phase) + 1.0f) * 4.0f);
            FastVecAdd(platform->position, offset, state->home);
        }
        break;
    }
    case 3: {
        VoicePoolRow *sound_slot;
        if (*(u8 *)(target + 0x20) != 2) {
            sound_slot = VOICE_ROW(state->sound);
            if ((u8 *)sound_slot->voice.moby == platform) {
                if (!sound_slot->voice.state)
                    state->sound = PlayMobySound(0, 4, platform);
            } else {
                state->sound = PlayMobySound(0, 4, platform);
            }
            platform->state = 4;
        }
        break;
    }
    case 4: {
        VoicePoolRow *sound_slot;
        state->phase += 0.062831864f;
        state->wave_phase = FastAddRotations(state->wave_phase, 0.062831864f);
        if (state->phase >= 6.2831854820251465f) {
            if (state->sound != -1) {
                sound_slot = VOICE_ROW(state->sound);
                if ((u8 *)sound_slot->voice.moby == platform && sound_slot->voice.state)
                    snd_stop_voice(state->sound);
            }
            state->sound = -1;
            platform->state = 1;
            state->wave_phase = 3.1415927410125732f;
            *(s32 *)&state->phase = 0;
            qcopy(platform->position, state->home);
        } else {
            vec_scale_to_length(offset, platform->rot_rows[1], -(FastCos(state->wave_phase) + 1.0f) * 4.0f);
            FastVecAdd(platform->position, offset, state->home);
        }
        break;
    }
    }
    mat_combine_and_store(&state->ride, &g_identity_l11_matrix, platform->rot, platform->rot);
}

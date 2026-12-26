#include "include_asm.h"

#include "common.h"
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
    u8 *state = platform->pvars;
    u8 *target = moby_table + *(s32 *)(state + 0x68) * 256;
    switch (platform->state) {
    case 0:
        *(u32 *)(state + 0x5C) |= 4;
        platform->state = 1;
        *(f32 *)(state + 0x6C) = 3.1415927410125732f;
        *(s32 *)(state + 0x70) = 0;
        g_pulsing_platform_linked_counter = 0;
        qcopy(state + 0x80, platform->position);
        /* fall through */
    case 1: {
        VoicePoolRow *sound_slot;
        if (*(s32 *)(state + 0x60) && *(u8 *)(target + 0x20) == 2) {
            sound_slot = VOICE_ROW(*(s32 *)(state + 0x74));
            if ((u8 *)sound_slot->voice.moby == platform) {
                if (!sound_slot->voice.state)
                    *(s32 *)(state + 0x74) = PlayMobySound(0, 4, platform);
            } else {
                *(s32 *)(state + 0x74) = PlayMobySound(0, 4, platform);
            }
            platform->state = 2;
            *(f32 *)(state + 0x6C) = 3.1415927410125732f;
            *(s32 *)(state + 0x70) = 0;
        }
        break;
    }
    case 2: {
        VoicePoolRow *sound_slot;
        *(f32 *)(state + 0x70) += 0.062831864f;
        *(f32 *)(state + 0x6C) = FastAddRotations(*(f32 *)(state + 0x6C), 0.062831864f);
        if (*(f32 *)(state + 0x70) >= 3.1415927410125732f) {
            if (*(s32 *)(state + 0x74) != -1) {
                sound_slot = VOICE_ROW(*(s32 *)(state + 0x74));
                if ((u8 *)sound_slot->voice.moby == platform && sound_slot->voice.state)
                    snd_stop_voice(*(s32 *)(state + 0x74));
            }
            *(s32 *)(state + 0x74) = -1;
            platform->state = 3;
        } else {
            vec_scale_to_length(offset, platform->rot_rows[1], -(FastCos(*(f32 *)(state + 0x6C)) + 1.0f) * 4.0f);
            FastVecAdd(platform->position, offset, state + 0x80);
        }
        break;
    }
    case 3: {
        VoicePoolRow *sound_slot;
        if (*(u8 *)(target + 0x20) != 2) {
            sound_slot = VOICE_ROW(*(s32 *)(state + 0x74));
            if ((u8 *)sound_slot->voice.moby == platform) {
                if (!sound_slot->voice.state)
                    *(s32 *)(state + 0x74) = PlayMobySound(0, 4, platform);
            } else {
                *(s32 *)(state + 0x74) = PlayMobySound(0, 4, platform);
            }
            platform->state = 4;
        }
        break;
    }
    case 4: {
        VoicePoolRow *sound_slot;
        *(f32 *)(state + 0x70) += 0.062831864f;
        *(f32 *)(state + 0x6C) = FastAddRotations(*(f32 *)(state + 0x6C), 0.062831864f);
        if (*(f32 *)(state + 0x70) >= 6.2831854820251465f) {
            if (*(s32 *)(state + 0x74) != -1) {
                sound_slot = VOICE_ROW(*(s32 *)(state + 0x74));
                if ((u8 *)sound_slot->voice.moby == platform && sound_slot->voice.state)
                    snd_stop_voice(*(s32 *)(state + 0x74));
            }
            *(s32 *)(state + 0x74) = -1;
            platform->state = 1;
            *(f32 *)(state + 0x6C) = 3.1415927410125732f;
            *(s32 *)(state + 0x70) = 0;
            qcopy(platform->position, state + 0x80);
        } else {
            vec_scale_to_length(offset, platform->rot_rows[1], -(FastCos(*(f32 *)(state + 0x6C)) + 1.0f) * 4.0f);
            FastVecAdd(platform->position, offset, state + 0x80);
        }
        break;
    }
    }
    mat_combine_and_store(state + 0x20, &g_identity_l11_matrix, platform->rot, platform->rot);
}

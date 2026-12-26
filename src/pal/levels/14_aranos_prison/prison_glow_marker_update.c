#include "include_asm.h"

#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PrisonGlowMarkerUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 child;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 sound;
} PrisonGlowMarkerUpdateVars;

extern float FastAddRotations(float, float);
extern float FastSin(float);
extern float vec_distance_xy(void *, void *);
extern int FloatToInt(float);
extern int PlayMobySound(int, int, void *);
extern void moby_set_state(void *, int, int);
extern void snd_stop_voice(int);
extern void moby_set_flag_bit(void *, int);
extern void moby_mark_table_entry_flagged(int);
extern SoundVoices g_sound_state;
extern unsigned char *g_moby_l14_pool __attribute__((sda));
extern unsigned char *D_L14_001B259C_1[] __attribute__((sda));
extern unsigned char g_glow_marker_flag NOT_SDA;

/* Glowing marker that hums while the player is away and, when the player stands on it, switches off and flags its linked objects. */
void prison_glow_marker_update_pal(Moby *object)
{
    float pos[4];
    PrisonGlowMarkerUpdateVars *state = object->pvars;
    unsigned char *entry, *voice;
    int glow_value, voice_id;
    float distance;

    if (!state)
        return;
    state->unk_08 = FastAddRotations(state->unk_08, 0.12566373f);
    glow_value = FloatToInt((FastSin(state->unk_08) * 4.0f - 3.0f) * 128.0f);
    if (glow_value > 128)
        glow_value = 128;
    else if (glow_value < 32)
        glow_value = 32;

    if (object->state == 0) {
        object->flags |= MOBY_GLOWS;
        moby_set_state(object, 1, -1);
        state->sound = -1;
    } else if (object->state == 1) {
        voice = VOICE_ROW(state->sound);
        if (((VoicePoolRow *)voice)->voice.moby != object || !((VoicePoolRow *)voice)->voice.state)
            state->sound = PlayMobySound(1, 4, object);
        moby_transform_joint_to_world(object, 0, pos);
        distance = vec_distance_xy((&g_hero.motion), pos);
        state->unk_0C = 0;
        if (g_hero.ground_moby == object && g_hero.grounded_frames && distance < 0.5f) {
            moby_set_state(object, 2, -1);
            voice_id = state->sound;
            if (voice_id != -1) {
                entry = VOICE_ROW(voice_id);
                if (((VoicePoolRow *)entry)->voice.moby == object && ((VoicePoolRow *)entry)->voice.state)
                    snd_stop_voice(voice_id);
            }
            state->sound = -1;
            PlayMobySound(0, 0, object);
            PlayMobySound(2, 0, object);
            g_glow_marker_flag = 1;
            if (*(int *)state != -1) {
                moby_set_flag_bit(g_moby_l14_pool + (*(int *)state << 8), 1);
                {
                    int child = state->child;
                    unsigned char *base = D_L14_001B259C_1[0];
                    moby_set_flag_bit(base + (child << 8), 1);
                }
            }
            moby_mark_table_entry_flagged(state->unk_10);
        }
        object->glow_color = glow_value | (int)0x80000000;
    } else if (object->state == 2) {
        if (!state->unk_0C)
            state->unk_0C = 1;
        {
            unsigned int green = (glow_value << 8) | 0x80000000;
            object->glow_color = (glow_value << 16) | green;
        }
    }
}

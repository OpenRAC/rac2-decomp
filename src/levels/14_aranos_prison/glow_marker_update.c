#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GlowMarkerVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 child;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ s32 sound;
} GlowMarkerVars;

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
/* The second read of the same pointer uses absolute addressing. */
extern unsigned char *D_L14_001B259C_1[] __attribute__((sda));
extern unsigned char g_glow_marker_flag NOT_SDA;

/* Pulses a glowing marker with a looping sound. When the player reaches it, the sound stops and the linked objects are triggered. */
void glow_marker_update(Moby *object)
{
    float pos[4];
    GlowMarkerVars *state = object->pvars;
    unsigned char *entry, *sound_slot;
    int glow, sound_id;
    float distance;

    if (!state)
        return;
    state->unk_08 = FastAddRotations(state->unk_08, 0.10471977293491364f);
    glow = FloatToInt((FastSin(state->unk_08) * 4.0f - 3.0f) * 128.0f);
    if (glow > 128)
        glow = 128;
    else if (glow < 32)
        glow = 32;

    if (object->state == 0) {
        object->flags |= MOBY_GLOWS;
        moby_set_state(object, 1, -1);
        state->sound = -1;
    } else if (object->state == 1) {
        sound_slot = VOICE_ROW(state->sound);
        if (((VoicePoolRow *)sound_slot)->voice.moby != object || !((VoicePoolRow *)sound_slot)->voice.state)
            state->sound = PlayMobySound(1, 4, object);
        moby_transform_joint_to_world(object, 0, pos);
        distance = vec_distance_xy(g_hero.motion.pos, pos);
        state->unk_0C = 0;
        if (g_hero.ground_moby == object && g_hero.grounded_frames && distance < 0.5f) {
            moby_set_state(object, 2, -1);
            sound_id = state->sound;
            if (sound_id != -1) {
                entry = VOICE_ROW(sound_id);
                if (((VoicePoolRow *)entry)->voice.moby == object && ((VoicePoolRow *)entry)->voice.state)
                    snd_stop_voice(sound_id);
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
        object->glow_color = glow | (int)0x80000000;
    } else if (object->state == 2) {
        if (!state->unk_0C)
            state->unk_0C = 1;
        {
            unsigned int green = (glow << 8) | 0x80000000;
            object->glow_color = (glow << 16) | green;
        }
    }
}

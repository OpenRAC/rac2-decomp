#include "names.h"
/* Uses -g to preserve the measured line-label padding before four divisions. */
#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateSnivelakBossDamageVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x14E];
    /* 0x174 */ s32 body_index;
    /* 0x178 */ u8 pad_178[0x78];
    /* 0x1F0 */ void *unk_1F0;
    /* 0x1F4 */ u8 pad_1F4[0x44];
    /* 0x238 */ void *unk_238;
    /* 0x23C */ void *unk_23C;
    /* 0x240 */ u8 pad_240[0x8];
    /* 0x248 */ f32 unk_248;
    /* 0x24C */ void *target;
    /* 0x250 */ u8 pad_250[0x10];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ f32 initial_height;
    /* 0x268 */ u8 pad_268[0xE8];
    /* 0x350 */ s32 unk_350;
    /* 0x354 */ s32 unk_354;
    /* 0x358 */ u8 pad_358[0x10];
    /* 0x368 */ s32 sound;
} UpdateSnivelakBossDamageVars;

extern u8 g_game_flag_table[];
extern u8 *g_moby_instance_table[] __attribute__((sda));
extern u8 *g_snivelak_target __attribute__((sda));
extern int g_snivelak_divisor __attribute__((sda));
extern SoundVoices g_sound_state;
extern void SetMobyAndGroupsEnabled(u8 *, int);
extern void DeleteMoby(void *);
extern float IntToFloat(int);
extern int FloatToInt(float);
extern void moby_init_child_from_parent(u8 *, u8 *);
extern void FastMemSet(void *, int, int);
extern void snivelak_copy_position_pair_after_setup(u8 *);
extern void moby_set_state(u8 *, u8, int);
extern void anim_play_on_self_or_child(u8 *, int, int, float);
extern void snivelak_clean_up_arena_mobys(u8 *);
extern void *moby_get_hit(void *, unsigned int, int);
extern float math_interpolate_between_limits(int, int, float, float);
extern void gfx_start_color_fade(int, char *);
extern float moby_update_aim_target_strength(u8 *, void *);
extern float ApproachValue(float *, float, float);
extern void snd_stop_voice(int);
extern void snivelak_play_voice_cues(u8 *);
extern int weapon_select_aim_target(u8 *, int, void *, void *, float, float);

/* Initializes the boss hierarchy and applies damage, phase changes and speech. */
void UpdateSnivelakBossDamage(Moby *moby)
{
    UpdateSnivelakBossDamageVars *state = moby->pvars;
    Moby *child;
    u8 *attacker, *damage;
    u8 **arms;
    u8 *speech;
    int i, threshold, sound;
    float quantum, amount, divisor;
    if (!moby->state) {
        if (g_game_flag_table[0x83] == 2) {
            SetMobyAndGroupsEnabled(moby, 0);
            DeleteMoby(g_moby_instance_table[0] + state->body_index * 256);
            DeleteMoby(moby);
            return;
        }
        if (!state->unk_24) {
            state->unk_24 = 600;
            state->unk_20 = 600.0f;
        }
        speech = (u8 *)state + 0x310;
        ((u8 *)state)[0x2e] = 1;
        divisor = IntToFloat(g_snivelak_divisor);
        quantum = (float)state->unk_24;
        quantum /= divisor;
        threshold = FloatToInt((state->unk_20 - 1.0f) / quantum);
        state->unk_248 = (float)threshold * quantum;
        arms = (u8 **)&state->unk_238;
        for (i = 1; i >= 0; i--, arms++) {
            child = CreateMoby(0x7e8);
            if (child) {
                moby_init_child_from_parent(child, moby);
                child->flags |= MOBY_OWN_MATRIX | MOBY_TAKES_HITS;
                *arms = child;
            }
        }
        {
            int bodyIndex = state->body_index;
            u8 *pool = g_moby_instance_table[0];
            float initialHeight = moby->position[2];
            g_snivelak_target = 0;
            state->initial_height = initialHeight;
            state->unk_1F0 = pool + bodyIndex * 256;
        }
        moby->flags |= MOBY_TAKES_HITS;
        *(unsigned short *)(((u8 *)state->unk_1F0) + 0x34) |= 0x4000;
        moby->draw_dist = 500;
        *(unsigned short *)(((u8 *)state->unk_1F0) + 0x32) = 500;
        moby->flags |= MOBY_HAS_SHADOW;
        FastMemSet(speech, 0, 48);
        state->unk_350 = 0;
        state->unk_354 = -1;
        snivelak_copy_position_pair_after_setup(moby);
        moby_set_state(moby, 1, 0);
        anim_play_on_self_or_child(moby, 0, 0, 0.0f);
        if (g_game_flag_table[0x83] == 1) {
            snivelak_clean_up_arena_mobys(moby);
            SetMobyAndGroupsEnabled(moby, 1);
        } else SetMobyAndGroupsEnabled(moby, 0);
    }
    if (!moby->behavior || moby->behavior == 5) return;
    damage = moby_get_hit(moby, 0x10000, 0);
    if (!damage) damage = moby_get_hit(state->unk_1F0, 0x10000, 0);
    if (!damage) damage = moby_get_hit(state->unk_238, 0x10000, 0);
    if (!damage) damage = moby_get_hit(state->unk_23C, 0x10000, 0);
    if (damage) {
        *(float *)(damage + 0x2c) *= math_interpolate_between_limits(0, 20, 0.5f, 1.5f);
        if (moby->behavior == 3) *(float *)(damage + 0x2c) *= 0.333f;
        attacker = *(u8 **)(damage + 0x20);
        if (attacker && *(short *)(attacker + 0xaa) != 0xea7) {
            *(float *)(damage + 0x2c) *= 0.2f;
            if (*(short *)(attacker + 0xaa) == 0x5c9) *(float *)(damage + 0x2c) *= 0.05f;
        }
        else gfx_start_color_fade((int)moby, (char *)((u8 *)state + 0x50));
        amount = moby_update_aim_target_strength(moby, damage);
        ApproachValue(&state->unk_20, 0.0f, amount);
        if (g_snivelak_target && moby->behavior != 3 && state->unk_20 < state->unk_248) {
            divisor = IntToFloat(g_snivelak_divisor);
            quantum = (float)state->unk_24;
            quantum /= divisor;
            threshold = FloatToInt((state->unk_20 - 1.0f) / quantum);
            (state->unk_260)++;
            state->unk_248 = (float)threshold * quantum;
            moby_set_state(moby, 9, 3);
            sound = state->sound;
            if (sound != -1) {
                VoicePoolRow *soundRecord = VOICE_ROW(sound);
                if ((u8 *)soundRecord->voice.moby == state->unk_1F0 && soundRecord->voice.state) snd_stop_voice(sound);
            }
            {
                u8 *target = g_snivelak_target;
                state->sound = -1;
                state->target = target;
            }
        } else if (state->unk_20 == 0.0f || ((u8 *)state)[0x2e] == 2) {
            sound = state->sound;
            if (sound != -1) {
                VoicePoolRow *soundRecord = VOICE_ROW(sound);
                if ((u8 *)soundRecord->voice.moby == state->unk_1F0 && soundRecord->voice.state) snd_stop_voice(sound);
            }
            state->sound = -1;
            moby_set_state(moby, 17, 5);
        }
    }
    snivelak_play_voice_cues(moby);
    moby->hit_slot = MOBY_NO_HIT;
    (((u8 *)state->unk_1F0))[0xa8] = 255;
    (((u8 *)state->unk_238))[0xa8] = 255;
    (((u8 *)state->unk_23C))[0xa8] = 255;
    weapon_select_aim_target(moby, -1, 0, 0, 128.0f, 0.0f);
}

#include "include_asm.h"

#include "common.h"
#include "pvars/snivelak.h"
#include "structs/voice.h"
#include "structs/moby.h"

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
extern void gfx_start_color_fade_pal(int, char *);
extern float moby_update_aim_target_strength_pal(u8 *, void *);
extern float ApproachValue(float *, float, float);
extern void snd_stop_voice(int);
extern void snivelak_play_voice_cues_pal(u8 *);
extern int weapon_select_aim_target(u8 *, int, void *, void *, float, float);

/* Initializes the boss hierarchy and applies damage, phase changes and speech. */
void UpdateSnivelakBossDamage_pal(Moby *moby)
{
    SnivelakVars *state = moby->pvars;
    Moby *child;
    u8 *attacker, *damage;
    u8 **arms;
    u8 *speech;
    int i, threshold, sound;
    float step_size, amount, divisor;
    if (!moby->state) {
        if (g_game_flag_table[0x83] == 2) {
            SetMobyAndGroupsEnabled(moby, 0);
            DeleteMoby(g_moby_instance_table[0] + state->body_index * 256);
            DeleteMoby(moby);
            return;
        }
        if (!state->info.max_health) {
            state->info.max_health = 600;
            state->info.health = 600.0f;
        }
        speech = state->speech_played;
        state->info.morph = 1;
        divisor = IntToFloat(g_snivelak_divisor);
        step_size = (float)state->info.max_health;
        step_size /= divisor;
        threshold = FloatToInt((state->info.health - 1.0f) / step_size);
        state->next_health = (float)threshold * step_size;
        arms = (u8 **)&state->first_light;
        for (i = 1; i >= 0; i--, arms++) {
            child = CreateMoby(0x7e8);
            if (child) {
                moby_init_child_from_parent(child, moby);
                child->flags |= MOBY_OWN_MATRIX | MOBY_TAKES_HITS;
                *arms = child;
            }
        }
        {
            int body_index = state->body_index;
            u8 *pool = g_moby_instance_table[0];
            float initial_height = moby->position[2];
            g_snivelak_target = 0;
            state->initial_height = initial_height;
            state->body = pool + body_index * 256;
        }
        moby->flags |= MOBY_TAKES_HITS;
        *(unsigned short *)(((u8 *)state->body) + 0x34) |= 0x4000;
        moby->draw_dist = 500;
        *(unsigned short *)(((u8 *)state->body) + 0x32) = 500;
        moby->flags |= MOBY_HAS_SHADOW;
        FastMemSet(speech, 0, 48);
        state->voice_delay = 0;
        state->last_voice_line = -1;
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
    if (!damage) damage = moby_get_hit(state->body, 0x10000, 0);
    if (!damage) damage = moby_get_hit(state->first_light, 0x10000, 0);
    if (!damage) damage = moby_get_hit(state->second_light, 0x10000, 0);
    if (damage) {
        *(float *)(damage + 0x2c) *= math_interpolate_between_limits(0, 20, 0.5f, 1.5f);
        if (moby->behavior == 3) *(float *)(damage + 0x2c) *= 0.333f;
        attacker = *(u8 **)(damage + 0x20);
        if (attacker && *(short *)(attacker + 0xaa) != 0xea7) {
            *(float *)(damage + 0x2c) *= 0.2f;
            if (*(short *)(attacker + 0xaa) == MOBY_CLASS_LAVA_GUN) *(float *)(damage + 0x2c) *= 0.05f;
        }
        else gfx_start_color_fade_pal((int)moby, (char *)((u8 *)state + 0x50));
        amount = moby_update_aim_target_strength_pal(moby, damage);
        ApproachValue(&state->info.health, 0.0f, amount);
        if (g_snivelak_target && moby->behavior != 3 && state->info.health < state->next_health) {
            divisor = IntToFloat(g_snivelak_divisor);
            step_size = (float)state->info.max_health;
            step_size /= divisor;
            threshold = FloatToInt((state->info.health - 1.0f) / step_size);
            (state->frames)++;
            state->next_health = (float)threshold * step_size;
            moby_set_state(moby, 9, 3);
            sound = state->sound;
            if (sound != -1) {
                VoicePoolRow *sound_record = VOICE_ROW(sound);
                if ((u8 *)sound_record->voice.moby == state->body && sound_record->voice.state) snd_stop_voice(sound);
            }
            {
                u8 *target = g_snivelak_target;
                state->sound = -1;
                state->target = target;
            }
        } else if (state->info.health == 0.0f || state->info.morph == 2) {
            sound = state->sound;
            if (sound != -1) {
                VoicePoolRow *sound_record = VOICE_ROW(sound);
                if ((u8 *)sound_record->voice.moby == state->body && sound_record->voice.state) snd_stop_voice(sound);
            }
            state->sound = -1;
            moby_set_state(moby, 17, 5);
        }
    }
    snivelak_play_voice_cues_pal(moby);
    moby->hit_slot = MOBY_NO_HIT;
    (((u8 *)state->body))[0xa8] = 255;
    (((u8 *)state->first_light))[0xa8] = 255;
    (((u8 *)state->second_light))[0xa8] = 255;
    weapon_select_aim_target(moby, -1, 0, 0, 128.0f, 0.0f);
}

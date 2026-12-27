#include "common.h"
#include "moby_classes.h"
#include "enums/progress_flag.h"
#include "structs/impact.h"
#include "game/moby.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/audio.h"

#include "pvars/snivelak.h"
#include "structs/voice.h"
#include "structs/moby.h"

extern u8 g_game_flag_table[];
extern Moby *g_moby_pool_start_l16[] __attribute__((sda));
extern u8 *g_snivelak_target __attribute__((sda));
extern int g_snivelak_divisor __attribute__((sda));
extern void SetMobyAndGroupsEnabled(u8 *, int);
extern void snivelak_copy_position_pair_after_setup(u8 *);
extern void anim_play_on_self_or_child(u8 *, int, int, float);
extern void snivelak_clean_up_arena_mobys(u8 *);
extern void gfx_start_color_fade_pal(Moby *, char *);
extern float moby_update_aim_target_strength_pal(u8 *, void *);
extern void snivelak_play_voice_cues_pal(u8 *);
extern int weapon_select_aim_target(u8 *, int, void *, void *, float, float);

/* Initializes the boss hierarchy and applies damage, phase changes and speech. */
void UpdateSnivelakBossDamage_pal(Moby *moby)
{
    SnivelakVars *state = moby->pvars;
    Moby *child;
    Moby *attacker;
    Impact *damage;
    u8 **arms;
    u8 *speech;
    int i, threshold, sound;
    float quantum, amount, divisor;
    if (!moby->state) {
        if (g_game_flag_table[PROGRESS_SNIVELAK_SCENE_SEEN] == 2) {
            SetMobyAndGroupsEnabled(moby, 0);
            DeleteMoby(&g_moby_pool_start_l16[0][state->body_index]);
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
        quantum = (float)state->info.max_health;
        quantum /= divisor;
        threshold = FloatToInt((state->info.health - 1.0f) / quantum);
        state->next_health = (float)threshold * quantum;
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
            int bodyIndex = state->body_index;
            Moby *pool = g_moby_pool_start_l16[0];
            float initialHeight = moby->position[2];
            g_snivelak_target = 0;
            state->initial_height = initialHeight;
            state->body = (unsigned char *)&pool->bsphere[bodyIndex * 64];
        }
        moby->flags |= MOBY_TAKES_HITS;
        state->body->flags |= 0x4000;
        moby->draw_dist = 500;
        state->body->draw_dist = 500;
        moby->flags |= MOBY_HAS_SHADOW;
        FastMemSet(speech, 0, 48);
        state->voice_delay = 0;
        state->last_voice_line = -1;
        snivelak_copy_position_pair_after_setup(moby);
        moby_set_state(moby, SNIVELAK_WAITS, SNIVELAK_IS_NOT_STARTED);
        anim_play_on_self_or_child(moby, 0, 0, 0.0f);
        if (g_game_flag_table[PROGRESS_SNIVELAK_SCENE_SEEN] == 1) {
            snivelak_clean_up_arena_mobys(moby);
            SetMobyAndGroupsEnabled(moby, 1);
        } else SetMobyAndGroupsEnabled(moby, 0);
    }
    if (!moby->behavior || moby->behavior == SNIVELAK_IS_DEFEATED) return;
    damage = moby_get_hit(moby, 0x10000, 0);
    if (!damage) damage = moby_get_hit(state->body, 0x10000, 0);
    if (!damage) damage = moby_get_hit(state->first_light, 0x10000, 0);
    if (!damage) damage = moby_get_hit(state->second_light, 0x10000, 0);
    if (damage) {
        damage->damage *= math_interpolate_between_limits(0, 20, 0.5f, 1.5f);
        if (moby->behavior == SNIVELAK_WAS_HIT) damage->damage *= 0.333f;
        attacker = damage->source;
        if (attacker && attacker->oclass != MOBY_CLASS_FLYING_PROJECTILE) {
            damage->damage *= 0.2f;
            if (attacker->oclass == MOBY_CLASS_LAVA_GUN) damage->damage *= 0.05f;
        }
        else gfx_start_color_fade_pal(moby, (char *)(&state->fade));
        amount = moby_update_aim_target_strength_pal(moby, damage);
        ApproachValue(&state->info.health, 0.0f, amount);
        if (g_snivelak_target && moby->behavior != SNIVELAK_WAS_HIT && state->info.health < state->next_health) {
            divisor = IntToFloat(g_snivelak_divisor);
            quantum = (float)state->info.max_health;
            quantum /= divisor;
            threshold = FloatToInt((state->info.health - 1.0f) / quantum);
            state->frames++;
            state->next_health = (float)threshold * quantum;
            moby_set_state(moby, SNIVELAK_IS_HURT, SNIVELAK_WAS_HIT);
            sound = state->sound;
            if (sound != -1) {
                VoicePoolRow *soundRecord = VOICE_ROW(sound);
                if ((u8 *)soundRecord->voice.moby == state->body && soundRecord->voice.state) snd_stop_voice(sound);
            }
            {
                u8 *target = g_snivelak_target;
                state->sound = -1;
                state->target = target;
            }
        } else if (state->info.health == 0.0f || state->info.morph == 2) {
            sound = state->sound;
            if (sound != -1) {
                VoicePoolRow *soundRecord = VOICE_ROW(sound);
                if ((u8 *)soundRecord->voice.moby == state->body && soundRecord->voice.state) snd_stop_voice(sound);
            }
            state->sound = -1;
            moby_set_state(moby, SNIVELAK_EXPLODES, SNIVELAK_IS_DEFEATED);
        }
    }
    snivelak_play_voice_cues_pal(moby);
    moby->hit_slot = MOBY_NO_HIT;
    (((u8 *)state->body))[0xa8] = 255;
    (((u8 *)state->first_light))[0xa8] = 255;
    (((u8 *)state->second_light))[0xa8] = 255;
    weapon_select_aim_target(moby, -1, 0, 0, 128.0f, 0.0f);
}

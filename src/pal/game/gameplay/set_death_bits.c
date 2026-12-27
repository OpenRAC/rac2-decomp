#include "common.h"
#include "kill_counts.h"
#include "enums/level.h"
#include "structs/checkpoint.h"
#include "vector_math.h"
#include "game/moby.h"
#include "globals/player_stats.h"

extern CheckpointState g_level_checkpoint;
extern CheckpointState g_level_state;
/* SetDeathBits_pal, the PAL copy of SetDeathBits: the same C, where rename moby_count_kill_or_event becomes moby_count_kill_or_event_pal; rename hud_meter_show becomes level_forward_value_b_pal; rename moby_spawn_bolt_pickups becomes moby_spawn_bolt_pickups_pal. */
#include "structs/weapon_row.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "structs/moby_blocks.h"
#include "game/gameplay.h"

void gfx_pack_render_command_fields(unsigned long long *command_words, unsigned long long upper_field, unsigned long long middle_field, unsigned long long low_field, unsigned long long tail_field);

/* rac1-decomp src/game/mobyfunc.c: func_0020E340 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/rendering/commands/pack_render_command_fields.c, gfx_pack_render_command_fields. */
void gfx_pack_render_command_fields(unsigned long long *command_words, unsigned long long upper_field, unsigned long long middle_field, unsigned long long low_field, unsigned long long tail_field);

/* Original assembly: RAC1 overlays/shared/moby_frame_packet.c, func_L00_00251328. */

/* Original assembly: RAC1 overlays/shared/moby_frame_packet.c, func_L00_00251358. */

/* Original assembly: RAC1 overlays/shared/moby_frame_packet.c, func_L00_00251468. */

extern int g_arena_challenge_index __attribute__((sda));
extern int g_current_map_index;
extern short g_default_base_reward __attribute__((sda));
extern Moby *g_shared_reward_bosses[2];
extern PlayerStats g_player_stats MACRO_ADDR;
extern int g_reward_counts[];
extern short g_base_reward_table[] MACRO_ADDR, g_reward_cap_table[] MACRO_ADDR;
extern unsigned char g_moby_kill_counts[];
extern char g_str_reward_debug_format[];
extern char g_experience_percent_by_kills_2[] MACRO_ADDR, g_experience_percent_by_kills[] MACRO_ADDR, g_bolt_percent_by_kills_2[] MACRO_ADDR, g_bolt_percent_by_kills[] MACRO_ADDR;
extern int g_boss_damage_by_item[][56], g_weapon_experience[];
extern short g_map_two_base_reward;

extern unsigned char g_mission_flags[] MACRO_ADDR, g_saved_mission_flags[] MACRO_ADDR;
extern int g_hero_health_percent;
extern void moby_count_kill_or_event_pal(Moby *, int);
extern void STUB_printf(char *, int, int, int);
extern void level_forward_value_b_pal(int);
extern void moby_spawn_bolt_pickups_pal(Moby *, int, int, int, int, int, float);

/* Gives out the reward when an enemy or crate is destroyed: counts the kill, works out the bolts and scatters them (PAL). */
void SetDeathBits_pal(Moby *moby, int flags, int arg)
{
    int multiplier;
    int slot, bonus, reward, extra, i, j, total;
    unsigned short count;
    TargetInfo *info;
    float bolts;
    int dropflags;
    if (moby->uid < 0 || (moby->bolt_source & 0x80)) return;
    moby->death_count++;
    multiplier = 1;
    if (moby->pclass && ((MobyClass *)moby->pclass)->type == 5) {
        if (g_player_stats.multiplier) multiplier = g_player_stats.multiplier;
        moby_count_kill_or_event_pal(moby, 0);
    }
    count = (unsigned short)moby->full_bolts;
    for (slot = 1; slot >= 0; slot--) if (moby == g_shared_reward_bosses[slot]) break;
    if ((count || g_arena_challenge_index != -1) && (unsigned)(g_hero.vehicle_mode - 1) >= 2) {
        bonus = (g_player_stats.missed_experience + 49) / 50;
        if (g_arena_challenge_index != -1 && slot < 0) {
            unsigned short base = g_base_reward_table[g_arena_challenge_index];
            reward = (short)base;
            if (g_reward_counts[g_arena_challenge_index] * 2 > g_reward_cap_table[g_arena_challenge_index])
                reward = (short)base * g_reward_cap_table[g_arena_challenge_index] / (g_reward_counts[g_arena_challenge_index] * 2);
            if (!reward) reward = 1;
            STUB_printf(g_str_reward_debug_format, g_arena_challenge_index, (short)base, reward);
        } else {
            int n = KILL_COUNT_BYTE(moby->uid);
            if (((unsigned short)moby->uid & 1) ? (n >> 4) & 8 : n & 8) reward = scale_by_kill_count(g_experience_percent_by_kills_2, (short)count, moby->uid);
            else reward = scale_by_kill_count(g_experience_percent_by_kills, (short)count, moby->uid);
        }
        info = moby_get_target_info(moby);
        if (info && (unsigned char)info->hit_kind != 255) {
            if (slot >= 0) {
                total = 0;
                for (i = 0; i < 56; i++) total += g_boss_damage_by_item[slot][i];
                if (total) {
                    for (j = 0; j < 56; j++) g_weapon_experience[j] += g_boss_damage_by_item[slot][j] * (reward + bonus) / total;
                }
                g_shared_reward_bosses[slot] = 0;
            } else g_weapon_experience[(unsigned char)info->hit_kind] += reward + bonus;
        }
        g_player_stats.missed_experience -= bonus;
        g_player_stats.experience += reward + bonus;
        level_forward_value_b_pal(600);
    }
    extra = (g_player_stats.missed_bolts + 49) / 50;
    g_player_stats.missed_bolts -= extra;
    if (g_arena_challenge_index != -1) {
        int base;
        if (g_current_map_index == LEVEL_MAKTAR_NEBULA) base = g_map_two_base_reward;
        else base = g_default_base_reward;
        bolts = base;
        if (slot >= 0) bolts *= 10.0f;
    } else {
        int n = KILL_COUNT_BYTE(moby->uid);
        if (((unsigned short)moby->uid & 1) ? (n >> 4) & 8 : n & 8) bolts = scale_by_kill_count(g_bolt_percent_by_kills_2, moby->bolts, moby->uid);
        else bolts = scale_by_kill_count(g_bolt_percent_by_kills, moby->bolts, moby->uid);
    }
    if (moby->uid >= 0 && !(moby->bolt_source & 0x80)) {
        unsigned short id;
        if (g_arena_challenge_index != -1) g_reward_counts[g_arena_challenge_index]++;
        id = (unsigned short)moby->uid;
        if (id & 1) {
            unsigned char *bits = &KILL_COUNT_BYTE(id);
            if (((*bits >> 4) & 7) != 7) *bits += 16;
        } else {
            unsigned char *bits = &KILL_COUNT_BYTE(id);
            if ((*bits & 7) != 7) *bits += 1;
        }
        g_level_state.mobys.gone[moby->uid] = moby->mission + 2;
        {
            int k = moby->mission;
            if (k == 255 || (!(g_mission_flags[k & 0xFF] & 0x80) && (g_saved_mission_flags[(k & 0xFF) + (g_current_map_index << 4)] & 0x80)))
                g_level_checkpoint.mobys.gone[moby->uid] = k + 2;
        }
    }
    if (g_arena_challenge_index == -1) bolts *= multiplier;
    bolts += extra;
    dropflags = flags & 0x100 ? 5 : 1;
    if (g_hero.quick_drops || (flags & 0x200)) dropflags |= 2;
    if (g_hero.state.current == HERO_STATE_PACK_LONG_JUMP && fast_vec_dist(g_hero.motion.pos, moby->position) < 4.0f) dropflags |= 2;
    if (flags & 0x400) dropflags |= 0x10;
    dropflags |= 8;
    if (g_hero_health_percent <= 99) dropflags |= 2;
    if (bolts < 0.0f) bolts = 0.0f;
    if (bolts > 0.0f) {
        int spread = 0;
        if (bolts >= 8.0f) spread = FloatToInt(bolts * 0.25f);
        else if (bolts >= 2.0f) spread = 1;
        {
            int n = FloatToInt(bolts);
            int hi = n + spread;
            n -= spread;
            moby_spawn_bolt_pickups_pal(moby, n, hi, dropflags, -1, arg, 0.0f);
        }
    }
}


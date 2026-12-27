#include "common.h"
#include "enums/item_id.h"
#include "kill_counts.h"
#include "enums/level.h"
#include "structs/checkpoint.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/ui.h"
#include "structs/moby_blocks.h"
#include "game/gameplay.h"
#include "globals/player_stats.h"

extern CheckpointState g_level_checkpoint;
extern CheckpointState g_level_state;

extern int g_current_map_index_small;

extern unsigned char g_saved_mission_flags[];

/* Marks a mission of this level as done, unless the index is 255 (no mission). */
void mission_set_done(unsigned int index)
{
    if (index != 255)
        g_saved_mission_flags[index + (unsigned int)g_current_map_index_small * 16] |= 0x80;
}

void gfx_pack_render_command_fields(unsigned long long *command_words, unsigned long long upper_field, unsigned long long middle_field, unsigned long long low_field, unsigned long long tail_field);

/* rac1-decomp src/game/mobyfunc.c: func_0020E340 */
/* Adapted from Lombyte (GPL-3.0) for PAL by OpenRAC's tools/port.py: src/rendering/commands/pack_render_command_fields.c, gfx_pack_render_command_fields. */
/* Combines four values into one packed 64-bit word and stores it in slot 7 of a command list. */
void gfx_pack_render_command_fields(unsigned long long *command_words, unsigned long long upper_field,
                             unsigned long long middle_field, unsigned long long low_field, unsigned long long tail_field) {
    int command_word_index;
    if (middle_field) {
        upper_field <<= 32;
        low_field <<= 8;
        tail_field <<= 16;
    } else {
        upper_field <<= 32;
        low_field <<= 8;
        tail_field <<= 16;
    }
    {
        register unsigned long long packed_command;
        packed_command = upper_field | middle_field;
        packed_command |= low_field;
        packed_command |= tail_field;
        command_word_index = 7;
        command_words[command_word_index] = packed_command;
    }
}

/* Original assembly: RAC1 overlays/shared/moby_frame_packet.c, func_L00_00251328. */
ASM_FUNC("asm/game", set_moby_color);

/* Original assembly: RAC1 overlays/shared/moby_frame_packet.c, func_L00_00251358. */
ASM_FUNC("asm/game", get_moby_color);

ASM_FUNC("asm/game", get_moby_light_direction);

/* Original assembly: RAC1 overlays/shared/moby_frame_packet.c, func_L00_00251468. */
ASM_FUNC("asm/game", moby_bounds_distance);

/* Original assembly: 29 trapping add/addi/sub/dsub, $at as a working register, and two cvt.w.s
   words in an encoding the compiler never emits. */
ASM_FUNC("asm/game", MobyAnimAdvance);

/* Original assembly: VU0 lqc2 ops, scratchpad base in $t7 and trapping addi; the compiler cannot emit them. */
ASM_FUNC("asm/game", build_resident_visibility_list);

/* Original assembly: $at as a working register and trapping add/addi; the compiler cannot emit them. */
ASM_FUNC("asm/game", build_resident_visibility_list_2);

ASM_FUNC("asm/game", moby_grid_free_blocks);

ASM_FUNC("asm/game", moby_grid_alloc_blocks);

ASM_FUNC("asm/game", update_moby_grids);

/* Original assembly: VU0 macro instructions (lqc2/sqc2, vmula/vmadd, vcallms, qmtc2/qmfc2),
   trapping addi/add and $at as a working register. */
ASM_FUNC("asm/game", refresh_moby_spatial_bounds);

/* Original assembly: lqc2/vmove VU0 ops and trapping addi; the compiler cannot emit them. */
ASM_FUNC("asm/game", refresh_moby_spatial_bounds_from_basis);

/* Original assembly: trapping add with $at as a working register, and it leaves by jumps into
   its neighbours; the compiler cannot emit it (marked by owner decision, 8 November 2026). */
ASM_FUNC("asm/game", evaluate_moby_anim_pose);

/* Original assembly: VU0 lqc2/sqc2 ops and trapping addi/add with $at as a working register; the compiler cannot emit them. */
ASM_FUNC("asm/game", evaluate_moby_anim_pose_rotations);

/* Original assembly: 32 trapping add/addi/sub, $at as a working register, and no return:
   it leaves by jumps, like evaluate_moby_anim_pose. */
ASM_FUNC("asm/game", evaluate_moby_anim_pose_deltas);

ASM_FUNC("asm/game", func_002A1738);

ASM_FUNC("asm/game", capture_moby_blend_pose);

ASM_FUNC("asm/game", compute_moby_joint_matrices);

ASM_FUNC("asm/game", get_moby_joint_matrices_batch);

ASM_FUNC("asm/game", get_moby_joint_matrices);

ASM_FUNC("asm/game", eval_marked_moby_joints);

ASM_FUNC("asm/game", upload_used_moby_textures);

ASM_FUNC("asm/game", MobyAnimProc);

ASM_FUNC("asm/game", MobyProc);

ASM_FUNC("asm/game", find_sphere_around_point);

/* Original assembly: $ra kept in $t9 and trapping addi; the compiler cannot emit them. */
ASM_FUNC("asm/game", light_moby_from_zones);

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
extern void STUB_printf(char *, int, int, int);

/* Gives out the reward when an enemy or crate is destroyed: counts the kill, works out the bolts and scatters them. */
void SetDeathBits(Moby *moby, int flags, int arg)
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
        moby_count_kill_or_event(moby, 0);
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
        hud_meter_show(720);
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
            moby_spawn_bolt_pickups(moby, n, hi, dropflags, -1, arg, 0.0f);
        }
    }
}

typedef struct {
    char pad[0x48];
    unsigned char *anims[1];
} Model;

extern VecQuad g_blend_matrices[];

/* Starts an animation on an object, blending into it over some frames, or switching at once if there are none. */
void anim_start_blended(Moby *object, int animation, int frame, int rate)
{
    int count;
    int slot;
    float reciprocal;

    count = (((Model *)object->pclass))->anims[animation][0x10];
    if (frame >= count)
        frame = count - 1;

    if (rate <= 0) {
        anim_start_immediate(object, animation, frame);
        return;
    }

    if (0.025f < object->anim_time ||
        (unsigned int)object->anim_slots != 0 ||
        object->manips != 0) {
        slot = moby_alloc_object_slot(object);
        if (slot >= 0) {
            capture_moby_blend_pose(object, slot | 0x300);
            qcopy(&g_blend_matrices[slot], object->unk_80);
            if (object->seq != 0xFF)
                object->blend_from_seq = object->seq;
            object->seq = 0xFF;
            object->frame = slot;
        }
    }

    object->next_frame = frame;
    object->next_seq = animation;
    update_moby_animation_state(object);
    object->anim_speed = 1.0f;
    reciprocal = 1.0f / IntToFloat(rate);
    object->anim_time = 0.0f;
    object->anim_flags &= ~MOBY_ANIM_ENDED;
    object->blend_rate = reciprocal;
    object->loop_sound = (((Model *)object->pclass))->anims[animation][0x11];
}

extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern int g_item_ammo_counts[];

/* Picks a random item to drop, preferring kinds the player has fewer of than the limit. */
int PickAmmoDropItem(struct Moby *unused, int *out)
{
    int i;
    int j;
    int k;
    int sum = 0;
    int total = 0;
    int pick;
    WeaponRow *cls;

    for (i = 0; i < 0x38; i++) {
        if (g_item_owned_flags[i] != 0) {
            cls = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[i]].is_weapon;
            if (cls->max_ammo != 0 && i != ITEM_SYNTHENOID && i != 0x3D && i != ITEM_SHIELD_CHARGER && i != 0x4D) {
                total++;
                if (g_item_ammo_counts[i] < cls->max_ammo)
                    sum++;
            }
        }
    }
    if (sum != 0) {
        pick = math_random_int_below(sum);
        for (j = 0; j < 0x38; j++) {
            if (g_item_owned_flags[j] != 0) {
                cls = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[j]].is_weapon;
                if (cls->max_ammo != 0 && g_item_ammo_counts[j] < cls->max_ammo && j != ITEM_SYNTHENOID && j != 0x3D) {
                    if (pick == 0) {
                        *out = j;
                        break;
                    }
                    pick--;
                }
            }
        }
    } else {
        pick = math_random_int_below(total);
        for (k = 0; k < 0x38; k++) {
            if (g_item_owned_flags[k] != 0) {
                cls = (WeaponRow *)&g_weapon_table[g_item_slot_to_record[k]].is_weapon;
                if (cls->max_ammo != 0 && k != ITEM_SYNTHENOID && k != 0x3D && k != ITEM_SHIELD_CHARGER && k != 0x4D) {
                    if (pick == 0) {
                        *out = k;
                        break;
                    }
                    pick--;
                }
            }
        }
    }
    {
        int roll = math_random_int_below(5);
        int one;
        int result = 2;
        one = 1;
        if (roll != 0) result = one;
        return result;
    }
}

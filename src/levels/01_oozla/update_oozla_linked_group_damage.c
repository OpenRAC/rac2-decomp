#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateOozlaLinkedGroupDamageVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x2];
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0x10];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u16 unk_3C;
    /* 0x3E */ u8 pad_3E[0x6A];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x4];
    /* 0xB0 */ s32 unk_B0;
    /* 0xB4 */ u8 pad_B4[0x8];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x2C];
    /* 0xF0 */ s32 unk_F0;
} UpdateOozlaLinkedGroupDamageVars;

extern void swamp_monster_release_attack_slot(u8 *);
extern s32 FloatToInt(f32);
extern void moby_set_state(u8 *, s32, s32);
extern u8 *g_moby_l01_table;
extern s32 g_swamp_monster_thresholds[] __attribute__((sda));
extern u8 *D_L01_001B255C_base[] __asm__("D_L01_001B255C") __attribute__((sda));
extern u16 *g_group_list_table[];
extern u8 g_camera_l01_position[];
extern u8 g_water_l01_height[] __attribute__((sda));
extern f32 g_angle_limit_radians;
extern u8 *moby_get_hit(void *, s32, s32);
extern f32 moby_update_aim_target_strength(void *, void *);
extern u8 *moby_get_private_value_0(void *);
extern void gfx_start_color_fade(void *, void *);
extern void gfx_update_color_fade(void *, void *);
extern void anim_start_blended(void *, s32, s32, s32);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern s32 math_random_int_below(s32);
extern void vec_add_random_offset(void *, f32);
extern f32 level_get_water_height(void);
extern f32 math_random_float_range(f32, f32);
extern void *part_spawn_ripple(void *, void *, u32, f32, f32);
extern int weapon_select_aim_target(void *, s32, s32, s32, f32, f32);
extern f32 fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);

/* Applies incoming damage to the linked group or this object's timer, updates its
   animation and effects, and adjusts the nearby-object reaction and height.
   The isolated profile retains the timer branch's state + 0x50 calculation and
   keeps the shared floating-point branch labels on their hazard nops. */
/* Handles damage to the swamp monster parts and reacts with hit animations, pushes and bubbles. */
void UpdateOozlaLinkedGroupDamage(Moby *moby)
{
    u8 pos[16] __attribute__((aligned(16)));
    UpdateOozlaLinkedGroupDamageVars *state = moby->pvars;
    u8 *attacker, *group_member, *hit_record, *linked;
    u16 *member_list;
    f32 damage, push_strength;
    s32 hit_duration, other_state, ignores_hit;
    s32 particle_color;
    u16 class_id;

    if (moby->behavior == 1 || ((moby->behavior >= 5 && moby->behavior <= 6) && 0.0f < state->unk_20)) {
        attacker = moby_get_hit(moby, 0x10000, 0);
        if (state->unk_26 >= 1)
            attacker = 0;
        damage = moby_update_aim_target_strength(moby, attacker);
        if (attacker && 0.0f < damage && moby->behavior >= 5) {
            if (state->unk_B0 != -1) {
                state->unk_C0 = 240;
                if (moby->group != MOBY_NO_GROUP) {
                    class_id = *(u16 *)(*(u8 **)(attacker + 0x20) + 0xAA);
                    hit_duration = (class_id == 0xCE4 /* moby class 3300 */ || class_id == 0xCE5 /* moby class 3301 */) ? 60 : 0;
                    for (member_list = g_group_list_table[moby->group];
                         moby->group != MOBY_NO_GROUP && moby->group <= g_swamp_monster_thresholds[0] && member_list &&
                         ((member_list != 0 && (short)member_list[-1] >= 0) || member_list == g_group_list_table[moby->group]); member_list++) {
                        group_member = g_moby_l01_table + ((*member_list & 0x7FFF) << 8);
                        if (!group_member)
                            break;
                        hit_record = moby_get_private_value_0(group_member);
                        if (hit_record) {
                            *(u16 *)(hit_record + 6) = hit_duration;
                            *(f32 *)hit_record -= damage;
                            hit_record[0x17] = ((u8 *)state)[0x37];
                            *(s32 *)(hit_record + 0x18) = state->unk_38;
                            *(u16 *)(hit_record + 0x1C) = state->unk_3C;
                        }
                        group_member[0xA8] = 0xFF;
                    }
                }
            } else {
                state->unk_20 -= damage;
            }
        }
        moby->hit_slot = MOBY_NO_HIT;

        if (0.0f < damage) {
            ((u8 *)state)[0x57] = FloatToInt(damage * 20.0f) + 100;
            gfx_start_color_fade(moby, (u8 *)state + 0x50);
        }
        if (moby->behavior == 1 && attacker) {
            state->unk_BC = 0;
            if (moby->state == 0)
                moby_set_state(moby, 1, -1);
        } else {
            if (state->unk_20 < 0.0f ||
                (state->unk_B0 != -1 && (!(linked = D_L01_001B255C_base[0] + (state->unk_B0 << 8)) || (other_state = linked[0x20]) == 0xFE || other_state == 0xFD))) {
                swamp_monster_release_attack_slot(moby);
                if (moby->next_seq != 4)
                    anim_start_blended(moby, 4, 0, 10);
                state->unk_20 = 0;
                moby->flags &= ~MOBY_IS_TARGET;
                moby_set_state(moby, 0, 7);
            } else {
                ignores_hit = 0;
                if (attacker && *(u8 **)(attacker + 0x20))
                    ignores_hit = *(short *)(*(u8 **)(attacker + 0x20) + 0xAA) == 0x47 /* moby class 71 */;
                if (!ignores_hit) {
                    if (1.0f <= damage) {
                        swamp_monster_release_attack_slot(moby);
                        if (moby->seq == 1) {
                            if (moby->next_seq != 3)
                                anim_start_blended(moby, 3, 5, 5);
                        } else if (moby->seq == 2) {
                            if (moby->next_seq != 3)
                                anim_start_blended(moby, 3, 0, 20);
                        } else if (moby->next_seq != 3) {
                            anim_start_blended(moby, 3, 2, 10);
                        }
                        moby->flags &= ~MOBY_IS_TARGET;
                        moby_set_state(moby, 0, 7);
                    }
                    if (0.1f < damage) {
                        FastVecSub((u8 *)state + 0xA0, moby->position, g_hero.motion.pos);
                        push_strength = (damage + damage + 3.0f) * 0.016666668f;
                        if (0.20000002f < push_strength)
                            push_strength = 0.20000002f;
                        vec_scale_to_length((u8 *)state + 0xA0, (u8 *)state + 0xA0, push_strength);
                        state->unk_A8 = 0;
                    }
                }
            }
        }
    } else {
        moby->hit_slot = MOBY_NO_HIT;
    }
    gfx_update_color_fade(moby, (u8 *)state + 0x50);
    if (0.0f < moby->anim_speed && moby->behavior != 2 && moby->in_view && math_random_int_below(9) == 0) {
        qcopy(pos, moby->position);
        vec_add_random_offset(&pos, 0.15f);
        ((f32 *)pos)[2] = level_get_water_height();
        damage = math_random_float_range(0.5f, 3.0f);
        particle_color = ((math_random_int_below(6) + 20) << 24) | 0x5060;
        part_spawn_ripple(&pos, g_water_l01_height, particle_color, damage, 12000.0f);
    }
    weapon_select_aim_target(moby, state->unk_F0, 0, moby->behavior < 5, 0.0f, 0.0f);
    other_state = moby->in_view;
    if (other_state && fast_vec_dist(moby->position, g_camera_l01_position) < 48.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 45;
    }
    moby->height_max = 1.0f;
    moby->height_min = 109.0f - moby->position[2];
    if (moby->behavior >= 3 && moby->behavior <= 7)
        g_angle_limit_radians = 0.20943953f;
}

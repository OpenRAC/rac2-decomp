#include "include_asm.h"

#include "common.h"
#include "pvars/swamp_monster_arm.h"
#include "structs/moby.h"
#include "structs/hero.h"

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
extern f32 moby_update_aim_target_strength_pal(void *, void *);
extern u8 *moby_get_private_value_0(void *);
extern void gfx_start_color_fade_pal(void *, void *);
extern void gfx_update_color_fade_pal(void *, void *);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern s32 math_random_int_below(s32);
extern void vec_add_random_offset(void *, f32);
extern f32 level_get_water_height_pal(void);
extern f32 math_random_float_range(f32, f32);
extern void *part_spawn_ripple(void *, void *, u32, f32, f32);
extern int weapon_select_aim_target(void *, s32, s32, s32, f32, f32);
extern f32 fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);

/* Applies incoming damage to the linked group or this object's timer, updates its
   animation and effects, and adjusts the nearby-object reaction and height.
   The isolated profile retains the timer branch's state + 0x50 calculation and
   keeps the shared floating-point branch labels on their hazard nops. */
void UpdateOozlaLinkedGroupDamage_pal(Moby *moby)
{
    u8 pos[16] __attribute__((aligned(16)));
    SwampMonsterArmVars *state = moby->pvars;
    u8 *effect;
    Moby *entity;
    u8 *record, *linked;
    u16 *group_entry;
    f32 damage, push_speed;
    s32 duration, kind, exempt;
    s32 color;
    u16 cls;

    if (moby->behavior == 1 || ((moby->behavior >= 5 && moby->behavior <= 6) && 0.0f < state->info.health)) {
        effect = moby_get_hit(moby, 0x10000, 0);
        if (state->info.hit_timer >= 1)
            effect = 0;
        damage = moby_update_aim_target_strength_pal(moby, effect);
        if (effect && 0.0f < damage && moby->behavior >= 5) {
            if (state->body_index != -1) {
                state->rest_delay = 200;
                if (moby->group != MOBY_NO_GROUP) {
                    cls = *(u16 *)(*(u8 **)(effect + 0x20) + 0xAA);
                    duration = (cls == 0xCE4 || cls == 0xCE5) ? 50 : 0;
                    for (group_entry = g_group_list_table[moby->group];
                         moby->group != MOBY_NO_GROUP && moby->group <= g_swamp_monster_thresholds[0] && group_entry &&
                         ((group_entry != 0 && (short)group_entry[-1] >= 0) || group_entry == g_group_list_table[moby->group]); group_entry++) {
                        entity = g_moby_l01_table + ((*group_entry & 0x7FFF) << 8);
                        if (!entity)
                            break;
                        record = moby_get_private_value_0(entity);
                        if (record) {
                            *(u16 *)(record + 6) = duration;
                            *(f32 *)record -= damage;
                            record[0x17] = state->info.hit_kind;
                            *(s32 *)(record + 0x18) = (s32)state->info.attacker;
                            *(u16 *)(record + 0x1C) = *(u16 *)&state->info.attack_time;
                        }
                        entity->hit_slot = MOBY_NO_HIT;
                    }
                }
            } else {
                state->info.health -= damage;
            }
        }
        moby->hit_slot = MOBY_NO_HIT;

        if (0.0f < damage) {
            state->fade.color[0] = FloatToInt(damage * 20.0f) + 100;
            gfx_start_color_fade_pal(moby, (u8 *)state + 0x50);
        }
        if (moby->behavior == 1 && effect) {
            state->attack_delay = 0;
            if (moby->state == 0)
                moby_set_state(moby, 1, -1);
        } else {
            if (state->info.health < 0.0f ||
                (state->body_index != -1 && (!(linked = D_L01_001B255C_base[0] + (state->body_index << 8)) || (kind = linked[0x20]) == 0xFE || kind == 0xFD))) {
                swamp_monster_release_attack_slot(moby);
                if (moby->next_seq != 4)
                    anim_start_blended_pal(moby, 4, 0, 10);
                state->info.health = 0;
                moby->flags &= ~MOBY_IS_TARGET;
                moby_set_state(moby, 0, 7);
            } else {
                exempt = 0;
                if (effect && *(u8 **)(effect + 0x20))
                    exempt = *(short *)(*(u8 **)(effect + 0x20) + 0xAA) == 0x47;
                if (!exempt) {
                    if (1.0f <= damage) {
                        swamp_monster_release_attack_slot(moby);
                        if (moby->seq == 1) {
                            if (moby->next_seq != 3)
                                anim_start_blended_pal(moby, 3, 5, 5);
                        } else if (moby->seq == 2) {
                            if (moby->next_seq != 3)
                                anim_start_blended_pal(moby, 3, 0, 20);
                        } else if (moby->next_seq != 3) {
                            anim_start_blended_pal(moby, 3, 2, 10);
                        }
                        moby->flags &= ~MOBY_IS_TARGET;
                        moby_set_state(moby, 0, 7);
                    }
                    if (0.1f < damage) {
                        FastVecSub(state->push, moby->position, g_hero.motion.pos);
                        push_speed = (damage + damage + 3.0f) * 0.020000001f;
                        if (0.24000001f < push_speed)
                            push_speed = 0.24000001f;
                        vec_scale_to_length(state->push, state->push, push_speed);
                        state->unk_0A8 = 0;
                    }
                }
            }
        }
    } else {
        moby->hit_slot = MOBY_NO_HIT;
    }
    gfx_update_color_fade_pal(moby, (u8 *)state + 0x50);
    if (0.0f < moby->anim_speed && moby->behavior != 2 && moby->in_view && math_random_int_below(9) == 0) {
        qcopy(pos, moby->position);
        vec_add_random_offset(&pos, 0.15f);
        ((f32 *)pos)[2] = level_get_water_height_pal();
        damage = math_random_float_range(0.5f, 3.0f);
        color = ((math_random_int_below(6) + 20) << 24) | 0x5060;
        part_spawn_ripple(&pos, g_water_l01_height, color, damage, 14400.001f);
    }
    weapon_select_aim_target(moby, state->aim_target, 0, moby->behavior < 5, 0.0f, 0.0f);
    kind = moby->in_view;
    if (kind && fast_vec_dist(moby->position, g_camera_l01_position) < 48.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 45;
    }
    moby->height_max = 1.0f;
    moby->height_min = 109.0f - moby->position[2];
    if (moby->behavior >= 3 && moby->behavior <= 7)
        g_angle_limit_radians = 0.20943953f;
}

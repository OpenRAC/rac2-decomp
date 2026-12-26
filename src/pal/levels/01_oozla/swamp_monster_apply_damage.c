#include "include_asm.h"

#include "common.h"
#include "pvars/swamp_monster_eye.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern void DeleteMoby(void *a0);
extern u32 g_hit_l01_result[];
extern u32 g_pHeroMoby[];
extern s32 func_3120A8(void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5,
                      u32 a6, f32 f12, f32 f13);
extern s32 func_355780(u32 a0, u32 a1, void *a2);
extern void moby_set_state(void *a0, s32 a1, s32 a2);
extern u8 *D_L01_001B255C_sda[] __attribute__((sda));
extern u8 *g_path_l01_table[];
extern u8 *g_moby_l01_table __attribute__((sda));
extern u32 g_level_l01_word_table[];
extern u8 g_swamp_cutscene_flag __attribute__((sda));
extern u8 g_subtitle_history[];
extern u8 g_cutscene_vars[];
extern u8 *g_swamp_patrol_positions __attribute__((sda));
extern u32 g_frame_counter __attribute__((sda));
extern void anim_start_blended_pal(void *a0, s32 a1, s32 a2, s32 a3);
extern s32 math_closest_point_on_polygon_edge(void *a0, void *a1, void *a2, s32 a3);
extern s32 FloatToInt(f32 a0);
extern s32 g_swamp_monster_thresholds[] __attribute__((sda));
extern u16 *g_group_list_table[];
extern void *moby_get_hit(void *, s32, s32);
extern f32 moby_update_aim_target_strength_pal(void *, void *);
extern u8 *moby_get_private_value_0(u8 *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern f32 IntToFloat(s32);
extern void hud_start_overlay(s32, s32, f32);

/* While the owner's kind (+0x95) is 5 or 6 and its timer (+0x20) is positive, finds the entity
   func_002A9640 names (only when the state's halfword at +0x26 is below 1) and its distance
   f20 from func_PAL_002AA108; when that is positive, walks the id list of the owner's group and
   sets the effect record each entity hands out (func_002AB1F0: class-dependent 60 or 0 at +6,
   the distance taken off its float at +0), otherwise takes the distance off the timer. Then
   it runs the timer out (releasing the entity at +0xCC and switching to state 5), or, below it,
   enters state 4 for a distance of 1.0 or more and scales the vector at +0x90. At the end the
   shared update runs and the timer ratio is handed to func_L01_002F14E8. The function keeps
   the second `p != 0` guard of the walk; func_L01_003CDB40 returns a word, and the retail
   copy of the 0.2 limit holds one ulp more than 0.2f. */
void swamp_monster_apply_damage_pal(Moby *moby)
{
    SwampMonsterEyeVars *vars = moby->pvars;
    u8 *owned_effect;
    u8 *target_effect;
    Moby *entity;
    u8 *record;
    u16 *group_entry;
    f32 strength;
    f32 push_speed;
    s32 effect_value;
    u16 cls;

    if (moby->behavior >= 5 && moby->behavior <= 6 && 0.0f < vars->info.health) {
        owned_effect = moby_get_hit(moby, 0x10000, 0);
        target_effect = owned_effect;
        if (vars->info.hit_timer >= 1)
            target_effect = 0;
        strength = moby_update_aim_target_strength_pal(moby, target_effect);
        if (target_effect != 0 && 0.0f < strength) {
            if (moby->group != MOBY_NO_GROUP && vars->first_arm != -1) {
                cls = *(u16 *)(*(u8 **)(target_effect + 0x20) + 0xAA);
                effect_value = (cls == 0xCE4 || cls == 0xCE5) ? 50 : 0;
                for (group_entry = g_group_list_table[moby->group];
                     moby->group != MOBY_NO_GROUP && moby->group <= g_swamp_monster_thresholds[0] && group_entry != 0 &&
                     ((group_entry != 0 && (short)group_entry[-1] >= 0) || group_entry == g_group_list_table[moby->group]);
                     group_entry++) {
                    entity = D_L01_001B255C_sda[0] + ((*group_entry & 0x7FFF) << 8);
                    if (entity == 0)
                        break;
                    record = moby_get_private_value_0(entity);
                    if (record != 0) {
                        *(u16 *)(record + 6) = effect_value;
                        *(f32 *)record = *(f32 *)record - strength;
                        record[0x17] = vars->info.hit_kind;
                        *(s32 *)(record + 0x18) = (s32)vars->info.attacker;
                        *(u16 *)(record + 0x1C) = *(u16 *)&vars->info.attack_time;
                    }
                    entity->hit_slot = MOBY_NO_HIT;
                }
            } else {
                vars->info.health = vars->info.health - strength;
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        if (vars->info.health < 0.0f) {
            if (vars->linked_index != -1)
                DeleteMoby(D_L01_001B255C_sda[0] + (vars->linked_index << 8));
            vars->linked_index = -1;
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 10);
            vars->info.health = 0.0f;
            moby_set_state(moby, 0, 6);
            moby->flags = moby->flags & ~MOBY_IS_TARGET;
        } else {
            if (1.0f <= strength) {
                vars->has_goal = 0xC8;
                if (moby->next_seq != 4)
                    anim_start_blended_pal(moby, 4, 0, 3);
                moby->flags = moby->flags & ~MOBY_IS_TARGET;
                moby_set_state(moby, 0, 6);
            }
            if (0.1f < strength) {
                FastVecSub(vars->push, moby->position, g_hero.motion.pos);
                push_speed = (strength + strength + 3.0f) * 0.020000001f;
                if (0.24000001f < push_speed)
                    push_speed = 0.24000001f;
                vec_scale_to_length(vars->push, vars->push, push_speed);
                vars->unk_98 = 0;
            }
        }
    } else {
        moby->hit_slot = MOBY_NO_HIT;
    }
    swamp_monster_sync_linked_parts_health(moby);
    if (moby->behavior >= 5 && moby->behavior <= 6)
        hud_start_overlay(1, 0, vars->info.health / IntToFloat(vars->info.max_health));
}





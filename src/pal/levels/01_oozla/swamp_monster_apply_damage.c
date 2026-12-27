#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/impact.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "globals/request_queue.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/ui.h"

#include "pvars/swamp_monster_eye.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern u8 *D_L01_001B255C_sda[] __attribute__((sda));
extern void anim_start_blended_pal(void *a0, s32 a1, s32 a2, s32 a3);
extern s32 g_moby_group_count_l01[] __attribute__((sda));
extern u16 *g_moby_group_lists_l01[];
extern f32 moby_update_aim_target_strength_pal(void *, void *);

/* While the owner's kind (+0x95) is 5 or 6 and its timer (+0x20) is positive, finds the entity
   moby_get_hit names (only when the state's halfword at +0x26 is below 1) and its distance
   f20 from moby_update_aim_target_strength_pal; when that is positive, walks the id list of the owner's group and
   sets the effect record each entity hands out (moby_get_target_info: class-dependent 60 or 0 at +6,
   the distance taken off its float at +0), otherwise takes the distance off the timer. Then
   it runs the timer out (releasing the entity at +0xCC and switching to state 5), or, below it,
   enters state 4 for a distance of 1.0 or more and scales the vector at +0x90. At the end the
   shared update runs and the timer ratio is handed to hud_start_overlay. The function keeps
   the second `p != 0` guard of the walk; swamp_monster_sync_linked_parts_health returns a word, and the retail
   copy of the 0.2 limit holds one ulp more than 0.2f. */
void swamp_monster_apply_damage_pal(Moby *moby)
{
    SwampMonsterEyeVars *vars = moby->pvars;
    Impact *owned_effect;
    Impact *target_effect;
    Moby *entity;
    TargetInfo *record;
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
                cls = *(u16 *)((u8 *)target_effect->source + 0xAA);
                effect_value = (cls == 0xCE4 || cls == 0xCE5) ? 50 : 0;
                for (group_entry = g_moby_group_lists_l01[moby->group];
                     moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l01[0] && group_entry != 0 &&
                     ((group_entry != 0 && (short)group_entry[-1] >= 0) || group_entry == g_moby_group_lists_l01[moby->group]);
                     group_entry++) {
                    entity = D_L01_001B255C_sda[0] + ((*group_entry & 0x7FFF) << 8);
                    if (entity == 0)
                        break;
                    record = moby_get_target_info(entity);
                    if (record != 0) {
                        record->hit_timer = effect_value;
                        record->health = record->health - strength;
                        record->hit_kind = vars->info.hit_kind;
                        *(s32 *)&record->attacker = vars->info.attacker;
                        record->attack_time = vars->info.attack_time;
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
                push_speed = (strength + strength + 3.0f) * PAL_SPEED(PER_SEC(1));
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

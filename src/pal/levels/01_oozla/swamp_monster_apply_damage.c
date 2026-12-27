#include "common.h"
#include "moby_classes.h"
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
#include "pvars/swamp_monster.h"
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
    SwampMonsterEyeVars *state = moby->pvars;
    Impact *owned_effect;
    Impact *hit_source;
    Moby *group_member;
    TargetInfo *hit_record;
    u16 *member_list;
    f32 damage;
    f32 push_strength;
    s32 hit_duration;
    u16 class_id;

    if (moby->behavior >= SWAMP_MONSTER_RECOVERS && moby->behavior <= SWAMP_MONSTER_IS_HIT && 0.0f < state->info.health) {
        owned_effect = moby_get_hit(moby, 0x10000, 0);
        hit_source = owned_effect;
        if (state->info.hit_timer >= 1)
            hit_source = 0;
        damage = moby_update_aim_target_strength_pal(moby, hit_source);
        if (hit_source != 0 && 0.0f < damage) {
            if (moby->group != MOBY_NO_GROUP && state->first_arm != -1) {
                class_id = hit_source->source->oclass;
                hit_duration = (class_id == MOBY_CLASS_GRAVITY_BOMB_PROJECTILE || class_id == MOBY_CLASS_BLAST) ? 50 : 0;
                for (member_list = g_moby_group_lists_l01[moby->group];
                     moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l01[0] && member_list != 0 &&
                     ((member_list != 0 && (short)member_list[-1] >= 0) || member_list == g_moby_group_lists_l01[moby->group]);
                     member_list++) {
                    group_member = D_L01_001B255C_sda[0] + ((*member_list & 0x7FFF) << 8);
                    if (group_member == 0)
                        break;
                    hit_record = moby_get_target_info(group_member);
                    if (hit_record != 0) {
                        hit_record->hit_timer = hit_duration;
                        hit_record->health = hit_record->health - damage;
                        hit_record->hit_kind = state->info.hit_kind;
                        *(s32 *)&hit_record->attacker = state->info.attacker;
                        hit_record->attack_time = state->info.attack_time;
                    }
                    group_member->hit_slot = MOBY_NO_HIT;
                }
            } else {
                state->info.health = state->info.health - damage;
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        if (state->info.health < 0.0f) {
            if (state->linked_index != -1)
                DeleteMoby(D_L01_001B255C_sda[0] + (state->linked_index << 8));
            state->linked_index = -1;
            if (moby->next_seq != 5)
                anim_start_blended_pal(moby, 5, 0, 10);
            state->info.health = 0.0f;
            moby_set_state(moby, 0, SWAMP_MONSTER_IS_HIT);
            moby->flags = moby->flags & ~MOBY_IS_TARGET;
        } else {
            if (1.0f <= damage) {
                state->has_goal = 0xC8;
                if (moby->next_seq != 4)
                    anim_start_blended_pal(moby, 4, 0, 3);
                moby->flags = moby->flags & ~MOBY_IS_TARGET;
                moby_set_state(moby, 0, SWAMP_MONSTER_IS_HIT);
            }
            if (0.1f < damage) {
                FastVecSub(state->push, moby->position, g_hero.motion.pos);
                push_strength = (damage + damage + 3.0f) * PAL_SPEED(PER_SEC(1));
                if (0.24000001f < push_strength)
                    push_strength = 0.24000001f;
                vec_scale_to_length(state->push, state->push, push_strength);
                state->unk_98 = 0;
            }
        }
    } else {
        moby->hit_slot = MOBY_NO_HIT;
    }
    swamp_monster_sync_linked_parts_health(moby);
    if (moby->behavior >= SWAMP_MONSTER_RECOVERS && moby->behavior <= SWAMP_MONSTER_IS_HIT)
        hud_start_overlay(1, 0, state->info.health / IntToFloat(state->info.max_health));
}

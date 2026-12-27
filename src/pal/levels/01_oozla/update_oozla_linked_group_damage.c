#include "common.h"
#include "moby_classes.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"

#include "pvars/swamp_monster_arm.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/impact.h"
#include "structs/moby_blocks.h"

extern void swamp_monster_release_attack_slot(u8 *);
extern Moby *g_moby_pool_start_l01;
extern s32 g_moby_group_count_l01[] __attribute__((sda));
extern Moby *D_L01_001B255C_base[] __asm__("D_L01_001B255C") __attribute__((sda));
extern u16 *g_moby_group_lists_l01[];
extern CameraSystem g_camera_l01;
extern u8 g_water_height_l01[] __attribute__((sda));
extern f32 g_lancer_vertical_arc_l01;
extern f32 moby_update_aim_target_strength_pal(void *, void *);
extern void gfx_start_color_fade_pal(void *, void *);
extern void gfx_update_color_fade_pal(void *, void *);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern f32 level_get_water_height_pal(void);
extern int weapon_select_aim_target(void *, s32, s32, s32, f32, f32);

/* Applies incoming damage to the linked group or this object's timer, updates its
   animation and effects, and adjusts the nearby-object reaction and height.
   The isolated profile retains the timer branch's state + 0x50 calculation and
   keeps the shared floating-point branch labels on their hazard nops. */
void UpdateOozlaLinkedGroupDamage_pal(Moby *moby)
{
    u8 pos[16] __attribute__((aligned(16)));
    SwampMonsterArmVars *state = moby->pvars;
    Impact *effect;
    Moby *group_member;
    TargetInfo *hit_record;
    u8 *linked;
    u16 *member_list;
    f32 damage, push_strength;
    s32 hit_duration, other_state, ignores_hit;
    s32 particle_color;
    u16 class_id;

    if (moby->behavior == SWAMP_ARM_SLEEPS || ((moby->behavior >= SWAMP_ARM_WAITS && moby->behavior <= SWAMP_ARM_HITS) && 0.0f < state->info.health)) {
        effect = moby_get_hit(moby, 0x10000, 0);
        if (state->info.hit_timer >= 1)
            effect = 0;
        damage = moby_update_aim_target_strength_pal(moby, effect);
        if (effect && 0.0f < damage && moby->behavior >= SWAMP_ARM_WAITS) {
            if (state->body_index != -1) {
                state->rest_delay = 200;
                if (moby->group != MOBY_NO_GROUP) {
                    class_id = (u16)effect->source->oclass;
                    hit_duration = (class_id == MOBY_CLASS_GRAVITY_BOMB_PROJECTILE || class_id == MOBY_CLASS_BLAST) ? 50 : 0;
                    for (member_list = g_moby_group_lists_l01[moby->group];
                         moby->group != MOBY_NO_GROUP && moby->group <= g_moby_group_count_l01[0] && member_list &&
                         ((member_list != 0 && (short)member_list[-1] >= 0) || member_list == g_moby_group_lists_l01[moby->group]); member_list++) {
                        group_member = &g_moby_pool_start_l01[*member_list & 0x7FFF];
                        if (!group_member)
                            break;
                        hit_record = moby_get_target_info(group_member);
                        if (hit_record) {
                            hit_record->hit_timer = hit_duration;
                            hit_record->health -= damage;
                            hit_record->hit_kind = state->info.hit_kind;
                            hit_record->attacker = state->info.attacker;
                            hit_record->attack_time = state->info.attack_time;
                        }
                        group_member->hit_slot = MOBY_NO_HIT;
                    }
                }
            } else {
                state->info.health -= damage;
            }
        }
        moby->hit_slot = MOBY_NO_HIT;

        if (0.0f < damage) {
            state->fade.color[0] = FloatToInt(damage * 20.0f) + 100;
            gfx_start_color_fade_pal(moby, &state->fade);
        }
        if (moby->behavior == SWAMP_ARM_SLEEPS && effect) {
            state->attack_delay = 0;
            if (moby->state == 0)
                moby_set_state(moby, 1, -1);
        } else {
            if (state->info.health < 0.0f ||
                (state->body_index != -1 && (!(linked = &D_L01_001B255C_base[0][state->body_index]) || (other_state = linked[0x20]) == 0xFE || other_state == 0xFD))) {
                swamp_monster_release_attack_slot(moby);
                if (moby->next_seq != 4)
                    anim_start_blended_pal(moby, 4, 0, 10);
                state->info.health = 0;
                moby->flags &= ~MOBY_IS_TARGET;
                moby_set_state(moby, 0, SWAMP_ARM_IS_HIT);
            } else {
                ignores_hit = 0;
                if (effect && *(u8 **)(&effect->source))
                    ignores_hit = effect->source->oclass == MOBY_CLASS_WRENCH;
                if (!ignores_hit) {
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
                        moby_set_state(moby, 0, SWAMP_ARM_IS_HIT);
                    }
                    if (0.1f < damage) {
                        FastVecSub(state->push, moby->position, g_hero.motion.pos);
                        push_strength = (damage + damage + 3.0f) * PAL_SPEED(PER_SEC(1));
                        if (0.24000001f < push_strength)
                            push_strength = 0.24000001f;
                        vec_scale_to_length(state->push, state->push, push_strength);
                        state->push[2] = 0;
                    }
                }
            }
        }
    } else {
        moby->hit_slot = MOBY_NO_HIT;
    }
    gfx_update_color_fade_pal(moby, &state->fade);
    if (0.0f < moby->anim_speed && moby->behavior != SWAMP_ARM_GOES_DOWN && moby->in_view && math_random_int_below(9) == 0) {
        qcopy(pos, moby->position);
        vec_add_random_offset(&pos, 0.15f);
        ((f32 *)pos)[2] = level_get_water_height_pal();
        damage = math_random_float_range(0.5f, 3.0f);
        particle_color = ((math_random_int_below(6) + 20) << 24) | 0x5060;
        part_spawn_ripple(&pos, g_water_height_l01, particle_color, damage, PAL_SPEED(12000.0f));
    }
    weapon_select_aim_target(moby, state->aim_target, 0, moby->behavior < SWAMP_ARM_WAITS, 0.0f, 0.0f);
    other_state = moby->in_view;
    if (other_state && fast_vec_dist(moby->position, g_camera_l01.pos) < 48.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 45;
    }
    moby->height_max = 1.0f;
    moby->height_min = 109.0f - moby->position[2];
    if (moby->behavior >= SWAMP_ARM_COMES_UP && moby->behavior <= SWAMP_ARM_IS_HIT)
        g_lancer_vertical_arc_l01 = DEG(12);
}

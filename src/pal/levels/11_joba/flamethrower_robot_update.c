#include "common.h"
#include "globals/part_tex_by_type.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "moby_classes.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/render.h"
#include "globals/flamethrower_palette.h"

/* flamethrower_robot_update_l11_pal, the PAL copy of flamethrower_robot_update_l11: the Joba sentry's patrol, alert, attack
 * and launch states. The same C with 50 Hz values, where:
 * - Case 7's cooldown is rescaled in place and g_flamethrower_timer is read as a word.
 * - Case 7's first particle loop counts up: dbra reversal sets i = 2 after the preheader's other
 *   insns, which orders the $f22 copy before it in sched2 and gives gcse retail's bucket count.
 * - Case 9 replaces the moby_anim_passes test with a one-shot flag at state + 0x2DA and dist > 17.0f.
 *   cse reuses the known object[0xBC] == 1 for the flag's store.
 * - -frac2-hazard-labels: that test's false branch lands on the nop after the 17.0f mtc1.
 * - Spill slots: tmpl 0xC4, then case 12's reaching registers state + 0x2B0, object + 0xC0,
 *   object + 0xF0, &work[1] and &work[4] from 0xC8 to 0xD8, in hash-bucket order.
 * - work[6] is one function-scope scratch array: retail reuses sp+0x10..0x5F across the head
 *   and cases 7, 9 and 12.
 * - Case 12 sets spin = state + 0x2B0 before its loop, as smasher_robot_update does: the address
 *   then enters gcse's expression table before object+0xF0, which orders the PRE copies.
 * - Case 11 preserves moby_dispatch_action_by_kind's unsigned 64-bit return. Its early exit keeps the
 *   low-bit test in control flow; the compound OR spelling adds a 32-bit normalization.
 */
#include "pvars/joba_turret_enemy.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/particles.h"

extern PartTexByType g_particle_texture_table_l11;
extern s32 g_hollow_world_l11 __attribute__((sda));
extern float g_flamethrower_range_min __attribute__((sda));
extern float g_flamethrower_range_max __attribute__((sda));
extern s32 g_flamethrower_fire_chance __attribute__((sda));
extern s32 g_flamethrower_timer __attribute__((sda));
extern float g_flamethrower_cone_deg __attribute__((sda));
extern float g_flamethrower_attack_range __attribute__((sda));
extern float g_flamethrower_far_range __attribute__((sda));
extern float g_flamethrower_near_range __attribute__((sda));
extern float g_flamethrower_min_range __attribute__((sda));
extern CollisionHit g_collision_hit_l11;
extern Vec4 g_zero_vector_l11 MACRO_ADDR;

extern void turret_enemy_update_b_pal(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void anim_start_blended_pal(u8 *, s32, s32, s32);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern u8 *arena_get_center_point(u8 *);
extern void flamethrower_robot_pick_wander_point(u8 *, u8 *);
extern void flamethrower_robot_start_turn_around(u8 *);
extern void moby_aim_at_target_offset_pal(u8 *, void *);
extern int moby_turn_toward_target_l01_pal(u8 *, void *);
extern s32 arena_is_point_in_polygon(u8 *, u8 *);
extern int moby_step_at_own_position_factor_pal(u8 *, float);
extern s32 enemy_aim_at_group_entity_in_cone_c_pal(u8 *);
extern s32 moby_turn_toward_target_and_step_pal(u8 *, float *, float);
extern int coll_update_controller_pal(u8 *, void *, void *);
extern s32 moby_step_controller_pal(u8 *, void *, float);
extern void moby_transform_joint_point(u8 *, s32, void *);
extern s32 coll_sweep_from_object(void *, void *, float, u32, float, float, s32, s32, s32);
extern void *part_spawn_cloud_pal(void *, void *, s32, s32, u32, s32, float, float, float, float, float);
extern int coll_check_move_to_point_pal(u8 *, void *);
extern float moby_get_anim_value(u8 *);
extern void *part_spawn_spinning_effect_moby_pal(float, u8 *, void *, void *, s32, s32);
extern unsigned long moby_dispatch_action_by_kind(u8 *, void *);
extern void moby_set_anim_type_three_pal(u8 *, s32, s32);
extern void flamethrower_robot_deactivate_pal(u8 *);
extern void moby_rotate_about_point(float, float, float, u8 *, void *);
extern void flamethrower_robot_finish_frame(u8 *);
extern void flamethrower_robot_add_lights(u8 *);

/* Movement tuning with the sentry's usual turn limits. */
static __inline__ void turn(u8 *object, float rate, float speed)
{
    moby_set_controller_speed_limits(object, rate, speed, 0.0008377582f, 0.062831864f);
}

/* Update the Joba sentry's patrol, alert, attack and launch states. */
void flamethrower_robot_update_l11_pal(Moby *object)
{
    Vec4 target;
    Vec4 work[6];
    Vec4 effect;
    Vec4 near_point;
    Vec4 far_point;
    Vec4 velocity;
    Vec4 particle;
    s32 count;
    Vec4 *tmpl;
    JobaTurretEnemyVars *state;
    u8 *pos;
    float heading;
    float angle;
    float range;

    state = object->pvars;
    if (object->state == 1 || (state->active && !g_hollow_world_l11 && object->state != FLAMETHROWER_ROBOT_IS_THROWN_OUT && object->state != FLAMETHROWER_ROBOT_IS_HIT))
        return;
    turret_enemy_update_b_pal(object);
    if (object->state == 1 || (state->active && !g_hollow_world_l11))
        return;
    if (state->was_hit == 0 && object->behavior == 3) {
        moby_set_state(object, 4, 2);
        if (math_random_int_below(2)) {
            if (object->next_seq != 2)
                anim_start_blended_pal(object, 2, 0, PAL_FRAMES(10));
        } else if (object->next_seq != 3)
            anim_start_blended_pal(object, 3, 0, PAL_FRAMES(10));
    }
    if (state->target)
        target.q = *(VecQuad *)(((void *)state->target) + 0x10);
    else
        target.q = *(VecQuad *)&g_hero.motion;
    if (state->active) {
        FastVecSub(work, &target, object->position);
        pos = object->position;
        heading = 0.0f;
        angle = vec_get_heading_angle(object, work, state->rot_rows);
    } else {
        pos = object->position;
        heading = fast_arc_tan(target.f[0] - object->position[0], target.f[1] - object->position[1]);
        angle = FastDiffRots(heading, object->rot[2]);
    }
    range = fast_vec_dist(pos, &target);
    if (object->behavior == 2) {
        u8 *goal;
        if (moby_enters_behavior(object)) {
            if (object->next_seq != 9)
                anim_start_blended_pal(object, 9, 0, PAL_FRAMES(10));
            object->command = 0;
            turn(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)));
            flamethrower_robot_pick_wander_point(object, arena_get_center_point(object->parent));
            object->state_time = 10000;
        }
        if (object->command == 1 && object->state_time >= PAL_FRAMES(301)) {
            switch (math_random_int_below(5)) {
            case 0: if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, PAL_FRAMES(10)); break;
            case 1: if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, PAL_FRAMES(10)); break;
            case 2: if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, PAL_FRAMES(10)); break;
            case 3: if (object->next_seq != 6) anim_start_blended_pal(object, 6, 0, PAL_FRAMES(10)); break;
            }
            object->state_time = math_random_int_below(PAL_FRAMES(100));
        }
        if (state->was_hit) {
            moby_set_state(object, FLAMETHROWER_ROBOT_PAUSES, 3);
            if (math_random_int_below(2)) {
                if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, PAL_FRAMES(10));
            } else if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, PAL_FRAMES(10));
        }
        if (angle > DEG(160))
            flamethrower_robot_start_turn_around(object);
        goal = state->flame_goal;
        if (!object->command && vec_distance_xy(pos, goal) < 0.5f)
            object->command = 1;
        else if (state->active)
            moby_aim_at_target_offset_pal(object, goal);
        else
            moby_turn_toward_target_l01_pal(object, goal);
    }
    switch (object->state) {
    case FLAMETHROWER_ROBOT_STANDS:
        if (moby_enters_state(object)) {
            object->command = 0;
            if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 0);
            object->state_time = 0;
        }
        if (object->command == 0 && state->mode < (s32)object->state_time) {
            if (object->next_seq != 9) anim_start_blended_pal(object, 9, 0, PAL_FRAMES(10));
            object->command = 1;
        } else if (object->command == 1) {
            if (arena_is_point_in_polygon(object->parent, pos))
                moby_set_state(object, 4, 2);
            moby_turn_toward_target_l01_pal(object, arena_get_center_point(object->parent));
        }
        break;
    case FLAMETHROWER_ROBOT_PAUSES:
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, FLAMETHROWER_ROBOT_CHASES, -1);
        break;
    case FLAMETHROWER_ROBOT_IS_PUSHED:
        if (moby_enters_state(object)) {
            if (object->next_seq != 8) anim_start_blended_pal(object, 8, 0, 8);
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
        }
        moby_step_at_own_position_factor_pal(object, heading);
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, FLAMETHROWER_ROBOT_CHASES, -1);
        break;
    case FLAMETHROWER_ROBOT_CHASES:
        if (moby_enters_state(object)) {
            if (object->next_seq != 9) anim_start_blended_pal(object, 9, 0, PAL_FRAMES(15));
            state->timer = 0;
        }
        if (g_flamethrower_min_range < range)
            turn(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)));
        else if (range < g_flamethrower_near_range)
            turn(object, PAL_ACCEL(PER_SEC_SQ(4)), PAL_SPEED(PER_SEC(2)));
        if (object->seq != 12 && range < g_flamethrower_attack_range && angle < DEG(90)) {
            if (object->next_seq != 12) anim_start_blended_pal(object, 12, 0, 8);
        } else if (object->seq == 12 && g_flamethrower_far_range < range) {
            if (object->next_seq != 9) anim_start_blended_pal(object, 9, 0, PAL_FRAMES(15));
        } else if (object->seq != 12 && g_flamethrower_range_min < range && range < g_flamethrower_range_max && !math_random_int_below(g_flamethrower_fire_chance)) {
            if (FastDecTimer(&state->timer) && object->in_view) {
                Moby *other;
                s16 id;
                if (!CollLine(pos, &target, 1, object, 0) ||
                    ((other = (u8 *)g_collision_hit_l11.moby) != 0 && (id = other->oclass) != MOBY_CLASS_SECURITY_ROBOT && id != MOBY_CLASS_SMASHER_ROBOT &&
                     id != MOBY_CLASS_FLAMETHROWER_ROBOT && id != MOBY_CLASS_DRONE && id != MOBY_CLASS_JOBA_COMBAT_ACTOR && id != MOBY_CLASS_FLYING_ENEMY_2)) {
                    moby_set_state(object, FLAMETHROWER_ROBOT_BURNS, -1);
                    state->timer = PAL_FRAMES(g_flamethrower_timer);
                }
            }
        } else if (range > 2.8f) {
            if (state->active)
                moby_aim_at_target_offset_pal(object, &target);
            else if (!enemy_aim_at_group_entity_in_cone_c_pal(object))
                moby_turn_toward_target_and_step_pal(object, target.f, state->turn_direction);
        } else if (state->active) {
            FastVecSub(work, &target, pos);
            coll_update_controller_pal(object, pos, work);
        } else
            moby_step_controller_pal(object, pos, heading);
        if (angle > DEG(160))
            flamethrower_robot_start_turn_around(object);
        if (object->seq == 12) {
            work[1].q = 0;
            work[1].f[0] = object->position[0];
            work[1].f[1] = object->position[1];
            work[1].f[2] = object->position[2];
            work[1].f[3] = 2.0f;
            work[0].q = (VecQuad)work[1].q;
            if (object->in_view || fast_bsphere_check(work, 128.0f) > 0) {
                s32 i;
                s32 j;
                moby_transform_joint_point(object, 4, &work[2]);
                qcopy(&work[1], &work[3]);
                moby_transform_joint_to_world(object, 4, &effect);
                vec_scale_to_length(&near_point, work + 1, 0.85f);
                vec_scale_to_length(&far_point, work + 1, 1.6f);
                vec_scale_to_length(&velocity, work + 3, PAL_SPEED(0.25f));
                vec_scale_to_length(work + 1, work + 1, 3.0f);
                FastVecAdd(&near_point, &near_point, &effect);
                FastVecAdd(&far_point, &far_point, &effect);
                near_point.f[2] -= 0.1f;
                far_point.f[2] -= 0.1f;
                for (i = 0; i < 3; i++) {
                    float first;
                    float second;
                    float third;
                    vec_add_random_offset(effect.f, 0.1f);
                    first = math_random_float_range(0.2f, 0.4f) * 210000.0f;
                    second = math_random_float_range(1.0f, 1.5f) * 210000.0f;
                    third = math_random_signed_float_range(0.0f, 0.01f);
                    part_spawn_gravity_fade(&effect, &velocity, 7, 0x808080, 30, 127, 32, first, second, third, 0);
                    if (range < 3.0f) {
                        coll_sweep_from_object(object, &effect, 0.3f, 0x4000001, (float)state->info.damage, 1.0f, 0, 1, 0);
                        coll_sweep_from_object(object, &near_point, 0.3f, 0x4000001, (float)state->info.damage, 1.0f, 0, 1, 0);
                        coll_sweep_from_object(object, &far_point, 0.3f, 0x4000001, (float)state->info.damage, 1.0f, 0, 1, 0);
                    }
                }
                tmpl = &particle;
                particle.f[0] = 0.0f;
                particle.f[1] = 0.0f;
                particle.f[2] = 0.1f;
                particle.f[3] = 1.0f;
                for (j = 0; j < 2; j++) {
                    Particle *part = part_spawn_cloud_pal(&near_point, tmpl, 12, 60, 0x606060, 3,
                        105000.0f, 21000.0f, 1.0f, -0.0002f, 0.0f);
                    if (part) {
                        part->texture = *g_particle_texture_table_l11.texture;
                        part->blend = 0x44;
                        if (math_random_int_range(0, 1)) {
                            u8 *tail;
                            u16 alpha;
                            part->blend = 0x48;
                            alpha = 127;
                            part->color = 0x70707F;
                            tail = part->data;
                            tail[0x11] = 0x70;
                            tail[0x12] = 0x70;
                            tail[0x13] = 0x70;
                            *(u16 *)(tail + 0x1E) = alpha;
                        }
                    }
                }
            }
        }
        break;
    case FLAMETHROWER_ROBOT_BURNS:
        if (moby_enters_state(object)) {
            object->command = 0;
            if (object->next_seq != 7) anim_start_blended_pal(object, 7, 0, 8);
            state->unk_2DA = 0;
        }
        if (!object->command && angle < g_flamethrower_cone_deg * DEG(1)) {
            object->command = 1;
            if (object->next_seq != 17) anim_start_blended_pal(object, 17, 0, 8);
        } else if (state->active)
            coll_check_move_to_point_pal(object, &target);
        else
            moby_step_at_own_position_factor_pal(object, heading);
        if (object->command == 1) {
            float dist = moby_get_anim_value(object);
            if (state->unk_2DA == 0 && 17.0f < dist) {
                state->unk_2DA = 1;
                work[2].q = 0;
                work[2].f[2] = 1.0f;
                moby_transform_joint_to_world(object, 4, work);
                if (state->target)
                    matrix_mul_vec3(&work[2], &work[2], state->target->rot_rows[0]);
                else
                    matrix_mul_vec3(&work[2], &work[2], g_hero.moby->rot_rows);
                FastVecAdd(&work[2], &work[2], &target);
                FastVecSub(&work[1], &work[2], work);
                vec_scale_to_length(&work[1], &work[1], PAL_SPEED(PER_SEC(20)));
                part_spawn_spinning_effect_moby_pal((float)state->info.attack_damage[0], object, &work[1], work, 0, 0);
            } else if (dist < 17.0f && object->next_seq == 17) {
                float first;
                float second;
                moby_transform_joint_to_world(object, 4, work);
                first = math_random_float_range(1.0f, 1.5f) * 210000.0f;
                second = math_random_float_range(0.2f, 0.4f) * 210000.0f;
                part_spawn_gravity_fade(work, &g_zero_vector_l11, 3, 0x808080, 9, 0x4F, 0, first, second, math_random_signed_float_range(0.0f, 0.1f), 0);
            }
            if (object->anim_flags & MOBY_ANIM_ENDED) {
                if (g_hero.damage_source_moby == object || !math_random_int_below(6))
                    moby_set_state(object, FLAMETHROWER_ROBOT_CELEBRATES, -1);
                else
                    moby_set_state(object, FLAMETHROWER_ROBOT_CHASES, -1);
            }
        }
        break;
    case FLAMETHROWER_ROBOT_CELEBRATES:
        if (moby_enters_state(object) && object->next_seq != 11)
            anim_start_blended_pal(object, 11, 0, 6);
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, FLAMETHROWER_ROBOT_CHASES, -1);
        break;
    case FLAMETHROWER_ROBOT_IS_HIT: {
        unsigned long flags = moby_dispatch_action_by_kind(object, &state->reaction.fade.timer);
        if (object->seq == 15) {
            if (math_random_int_below(30) && (flags & 1UL) == 0)
                break;
            if (moby_get_anim_value(object) < 15.0f && state->active && !math_random_int_below(2))
                moby_set_state(object, FLAMETHROWER_ROBOT_IS_THROWN_OUT, -1);
            else {
                moby_set_anim_type_three_pal(object, 0, -1);
                flamethrower_robot_deactivate_pal(object);
            }
        } else if ((flags & 2UL) != 0)
            moby_set_state(object, FLAMETHROWER_ROBOT_CHASES, 3);
        break;
    }
    case FLAMETHROWER_ROBOT_IS_THROWN_OUT: {
        u8 *launch = (u8 *)state->move.velocity;
        s32 started = moby_enters_state(object);
        if (started) {
            s32 k;
            float *spin;
            FastVecSub(launch, arena_get_center_point(object->parent), pos);
            state->move.velocity[2] = 0.0f;
            vec_scale_to_length(launch, launch, math_random_float_range(3.0f, 5.0f) * PAL_SPEED(PER_SEC(1)));
            state->active = 0;
            spin = state->pivot;
            for (k = 0; k < 3; k++) {
                spin[k] = math_random_float_range(240.0f, 720.0f) * PAL_SPEED(DEG_PER_SEC(1));
                qcopy(&work[k], &((Vec4 *)object->rot_rows)[k]);
            }
            mat_get_euler_angles(work, object->rot);
            if (object->next_seq != 18) anim_start_blended_pal(object, 18, 0, 25);
            object->flags &= ~MOBY_IS_TARGET;
        }
        state->move.velocity[2] -= state->move.gravity;
        hero_set_control_motion_and_step(object, launch);
        FastVecScale(state->pivot, state->pivot, 0.98f);
        {
            float f = object->scale * 0.0009765625f;
            count = 3;
            get_moby_joint_matrices(object, 1, &count, &work[1]);
            FastVecScale(work, &work[4], f);
        }
        moby_rotate_about_point(state->pivot[0], state->pivot[1], state->pivot[2], object, work);
        euler_rotation_basis(object->rot_rows, object->rot);
        if (object->position[2] < ((float *)arena_get_center_point(((u8 *)object->parent)))[2] + 5.0f ||
            !math_random_int_below(450) || object->state_time >= 301) {
            moby_set_anim_type_three_pal(object, 0, -1);
            flamethrower_robot_deactivate_pal(object);
        }
        break;
    }
    }
    flamethrower_robot_finish_frame(object);
    gfx_add_draw_callback_third(flamethrower_robot_add_lights, object);
}

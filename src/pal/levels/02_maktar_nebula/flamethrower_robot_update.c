/* flamethrower_l02_robot_update_pal, the PAL copy of flamethrower_l02_robot_update: the same C with 50 Hz values, and own unit
 * for the same -frac2-gcse-unsplit-edges. The velocity scale is 0.3f here, so the 0.3f hoisted from the
 * first particle loop is a copy of it. That loop counts up (loop.c reverses it): its counter is then set
 * after the hoisted copies, which sched needs to issue the copy first.
 */
#include "common.h"
#include "pal_units.h"
#include "structs/particle.h"
#include "pvars/flamethrower_robot.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "globals/chain_link_palette.h"

extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);

typedef struct {
    u8 reserved_00[0x18]; u8 enabled; u8 count; u8 kind;
    u8 reserved_1b[0x65]; u8 payload[1];
} SDataCallDispatchContext;
extern ChainLinkPalette g_chain_link_palette;
extern void flamethrower_robot_update_common_pal(u8 *);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern char *arena_get_camera_point(char *);
extern void robot_pick_random_walk_target(u8 *, void *);
extern void flamethrower_robot_save_state_turn(u8 *);
extern void moby_set_anim_type_three_pal(void *, s32, s32);
extern void flamethrower_robot_knock_out_pal(u8 *);
extern s32 arena_get_state_word(char *);
extern int moby_step_at_own_position_factor_pal(void *, float);
extern s32 moby_turn_toward_target_and_step_pal(char *, float *, float);
extern s32 moby_step_controller_pal(void *, void *, float);
extern s32 robot_turn_toward_target_pal(u8 *);
extern s32 coll_sweep_from_object(void *, void *, float, u32, float, float, s32, s32, s32);
extern void *part_spawn_cloud_pal(void *, void *, s32, s32, u32, s32, float, float, float, float, float);
extern void flamethrower_robot_update_hit_effects(u8 *);
extern void flamethrower_robot_draw_glow_trails(u8 *);

/* Update the sentry's patrol, alert state and close-range flame effect. */
void flamethrower_l02_robot_update_pal(Moby *object)
{
    Vec4 target;
    Vec4 bounds[2];
    Vec4 matrix[4];
    Vec4 effect;
    Vec4 near_point;
    Vec4 far_point;
    Vec4 velocity;
    Vec4 particle;
    FlamethrowerRobotVars *state;
    float heading;
    float range;
    float angle;
    s32 selection;
    u8 *unused_hp;
    float unused_dx;
    float unused_dy;
    u8 *goal;

    if (object->state == 1 || object == 0 || object->state == MOBY_FREE || object->state == MOBY_DELETED)
        return;
    state = object->pvars;
    flamethrower_robot_update_common_pal(object);
    if (object->state == 1 || object->state == MOBY_FREE || object->state == MOBY_DELETED)
        return;
    if (*(s16 *)&state->was_hit == 0 && object->behavior == 3) {
        moby_set_state(object, 4, 2);
        if (math_random_int_below(2)) {
            if (object->next_seq != 2)
                anim_start_blended_pal(object, 2, 0, 8);
        } else if (object->next_seq != 3)
            anim_start_blended_pal(object, 3, 0, 8);
    }
    if (state->target) {
        target.q = *(VecQuad *)(((u8 *)state->target) + 0x10);
        heading = fast_arc_tan(*(float *)(((u8 *)state->target) + 0x10) - object->position[0], *(float *)(((u8 *)state->target) + 0x14) - object->position[1]);
    } else {
        target.q = *(VecQuad *)&g_hero.motion;
        heading = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
    }
    range = vec_distance_xy(object->position, &target);
    switch (object->behavior) {
    case 2: {
        if (flag_set_second_pending(object)) {
            if (object->next_seq != 10)
                anim_start_blended_pal(object, 10, 0, 8);
            object->command = 0;
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)), PAL_ACCEL(DEG_PER_SEC(2)), PAL_SPEED(PER_SEC(DEG(180))));
            robot_pick_random_walk_target(object, arena_get_camera_point(object->parent));
            object->state_time = 10000;
        }
        if (object->command == 1 && object->state_time >= 251) {
            selection = math_random_int_below(5);
            switch (selection) {
            case 0: if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 8); break;
            case 1: if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 8); break;
            case 2: if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, 8); break;
            case 3: if (object->next_seq != 6) anim_start_blended_pal(object, 6, 0, 8); break;
            }
            object->state_time = math_random_int_below(83);
        }
        if (*(s16 *)&state->was_hit) {
            moby_set_state(object, 5, 3);
            if (math_random_int_below(2)) {
                if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 8);
            } else if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 8);
        }
        angle = fast_arc_tan(target.f[0] - object->position[0], target.f[1] - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) > DEG(160))
            flamethrower_robot_save_state_turn(object);
        goal = ((u8 *)state->flame_goal);
        if (!object->command && vec_distance_xy(object->position, goal) < 0.5f)
            object->command = 1;
        else
            moby_l01_turn_toward_target_pal((char *)object, (char *)goal);
        break;
    }
    case 4: {
        s32 flags = moby_dispatch_action_by_kind(object, (SDataCallDispatchContext *)&state->reaction.fade.timer);
        if ((object->seq == 16 && math_random_int_below(30) == 0) || (flags & 1)) {
            moby_set_anim_type_three_pal(object, 0, -1);
            flamethrower_robot_knock_out_pal(object);
        } else if (flags & 2)
            moby_set_state(object, 7, 3);
    }
        break;
    }
    switch (object->state) {
    case 3:
        if (flag_set_first_pending(object)) {
            object->command = 0;
            if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 0);
            state->move.area_path = -1;
        }
        if (object->command == 0 && (s32)object->state_time > *(s16 *)&state->alert_delay) {
            if (object->next_seq != 10) anim_start_blended_pal(object, 10, 0, 8);
            object->command = 1;
        } else if (object->command == 1) {
            if (coll_point_inside_record_volume(object->position, arena_get_state_word(object->parent))) {
                moby_set_state(object, 4, 2);
                state->move.area_path = cam_hook_return_minus_one(object->parent);
            }
            moby_l01_turn_toward_target_pal((char *)object, arena_get_camera_point(object->parent));
        }
        break;
    case 6:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 9) anim_start_blended_pal(object, 9, 0, 8);
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)), PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(1440))));
        }
        moby_step_at_own_position_factor_pal(object, heading);
        /* Fall through: both states leave when the movement flag is set. */
    case 5:
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, 7, -1);
        break;
    case 7:
        if (flag_set_first_pending(object)) {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(16)), PAL_SPEED(PER_SEC(8)), PAL_ACCEL(DEG_PER_SEC(2)), PAL_SPEED(PER_SEC(DEG(180))));
            if (object->next_seq != 10) anim_start_blended_pal(object, 10, 0, 12);
        }
        if (object->seq != 13 && vec_distance_xy(object->position, g_hero.motion.pos) < 15.0f &&
            FastDiffRots(object->rot[2], fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1])) < DEG(90)) {
            if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 8);
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(4)), PAL_SPEED(PER_SEC(2)), PAL_ACCEL(DEG_PER_SEC(2)), PAL_SPEED(PER_SEC(DEG(180))));
        } else if (vec_distance_xy(object->position, g_hero.motion.pos) > 2.8f) {
            if (!robot_turn_toward_target_pal(object))
                moby_turn_toward_target_and_step_pal((char *)object, target.f, state->turn_direction);
        } else {
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
            moby_step_controller_pal(object, object->position, angle);
        }
        angle = fast_arc_tan(target.f[0] - object->position[0], target.f[1] - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) > DEG(160))
            flamethrower_robot_save_state_turn(object);
        if (object->seq == 13) {
            bounds[1].q = 0;
            bounds[1].f[0] = object->position[0];
            bounds[1].f[1] = object->position[1];
            bounds[1].f[2] = object->position[2];
            bounds[1].f[3] = 2.0f;
            bounds[0].q = (VecQuad)bounds[1].q;
            if (fast_bsphere_check(bounds, 128.0f) > 0) {
                s32 i;
                s32 j;
                Vec4 *particle_ptr;
                moby_transform_joint_point((char *)object, 4, (char *)matrix);
                qcopy(&bounds[1], &matrix[1]);
                moby_transform_joint_to_world((char *)object, 4, (char *)&effect);
                vec_scale_to_length(&near_point, bounds + 1, 0.85f);
                vec_scale_to_length(&far_point, bounds + 1, 1.6f);
                vec_scale_to_length(&velocity, matrix + 1, PAL_SPEED(0.25f));
                vec_scale_to_length(bounds + 1, bounds + 1, 3.0f);
                FastVecAdd(&near_point, &near_point, &effect);
                FastVecAdd(&far_point, &far_point, &effect);
                near_point.f[2] -= 0.1f;
                particle_ptr = &particle;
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
                particle.f[0] = 0.0f;
                particle.f[1] = 0.0f;
                particle.f[2] = 0.1f;
                particle.f[3] = 1.0f;
                for (j = 0; j < 2; j++) {
                    Particle *part = part_spawn_cloud_pal(&near_point, particle_ptr, 12, 60, 0x606060, 3,
                        105000.0f, 21000.0f, 1.0f, -0.0002f, 0.0f);
                    if (part) {
                        part->texture = *g_chain_link_palette.ids;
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
    }
    flamethrower_robot_update_hit_effects(object);
    gfx_add_draw_callback_third(flamethrower_robot_draw_glow_trails, object);
}

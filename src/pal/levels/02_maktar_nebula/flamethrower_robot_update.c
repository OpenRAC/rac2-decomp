/* func_PAL_L02_0040F0C0, the PAL copy of func_L02_0040A4A8: the same C with 50 Hz values, and own unit
 * for the same -frac2-gcse-unsplit-edges. The velocity scale is 0.3f here, so the 0.3f hoisted from the
 * first particle loop is a copy of it. That loop counts up (loop.c reverses it): its counter is then set
 * after the hoisted copies, which sched needs to issue the copy first.
 */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FlamethrowerRobotPalVars {
    /* 0x00 */ u8 pad_00[0x13C];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ u8 pad_140[0x194];
    /* 0x2D4 */ void *unk_2D4;
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0x6];
    /* 0x2E2 */ s16 unk_2E2;
    /* 0x2E4 */ u8 pad_2E4[0x4];
    /* 0x2E8 */ s16 unk_2E8;
} FlamethrowerRobotPalVars;

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 quad; float f[4]; } ActorVector;
typedef struct {
    u8 reserved_00[0x18]; u8 enabled; u8 count; u8 kind;
    u8 reserved_1b[0x65]; u8 payload[1];
} SDataCallDispatchContext;
typedef struct { u8 pad00[0x5C]; u8 *ids; } L02_Palette;
extern L02_Palette g_chain_link_palette;
extern void flamethrower_robot_update_common_pal(u8 *);
extern void moby_set_state(u8 *, u8, s32);
extern s32 math_random_int_below(s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern float fast_arc_tan(float, float);
extern float vec_distance_xy(void *, void *);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern char *arena_get_camera_point(char *);
extern void robot_pick_random_walk_target(u8 *, void *);
extern void flamethrower_robot_save_state_turn(u8 *);
extern float FastDiffRots(float, float);
extern s32 moby_dispatch_action_by_kind(void *, SDataCallDispatchContext *);
extern void moby_set_anim_type_three_pal(void *, s32, s32);
extern void flamethrower_robot_knock_out_pal(u8 *);
extern s32 flag_set_first_pending(u8 *);
extern s32 flag_set_second_pending(u8 *);
extern s32 arena_get_state_word(char *);
extern s32 coll_point_inside_record_volume(void *, s32);
extern s32 cam_hook_return_minus_one(char *);
extern int moby_step_at_own_position_factor_pal(void *, float);
extern s32 moby_turn_toward_target_and_step_pal(char *, float *, float);
extern s32 moby_step_controller_pal(void *, void *, float);
extern s32 robot_turn_toward_target_pal(u8 *);
extern s32 fast_bsphere_check(void *, float);
extern void moby_transform_joint_point(char *, s32, char *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void vec_add_random_offset(float *, float);
extern float math_random_float_range(float, float);
extern float math_random_signed_float_range(float, float);
extern void *part_spawn_gravity_fade(void *, void *, s32, u32, s32, s32, s32, float, float, float, s32);
extern s32 coll_sweep_from_object(void *, void *, float, u32, float, float, s32, s32, s32);
extern void *part_spawn_cloud_pal(void *, void *, s32, s32, u32, s32, float, float, float, float, float);
extern s32 math_random_int_range(s32, s32);
extern void flamethrower_robot_update_hit_effects(u8 *);
extern void flamethrower_robot_draw_glow_trails(u8 *);
extern void gfx_add_draw_callback_third(void (*)(u8 *), void *);

/* Update the sentry's patrol, alert state and close-range flame effect. */
void flamethrower_l02_robot_update_pal(Moby *object)
{
    ActorVector target;
    ActorVector bounds[2];
    ActorVector matrix[4];
    ActorVector effect;
    ActorVector near_point;
    ActorVector far_point;
    ActorVector velocity;
    ActorVector particle;
    FlamethrowerRobotPalVars *state;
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
    if (state->unk_2E2 == 0 && object->behavior == 3) {
        moby_set_state(object, 4, 2);
        if (math_random_int_below(2)) {
            if (object->next_seq != 2)
                anim_start_blended_pal(object, 2, 0, 8);
        } else if (object->next_seq != 3)
            anim_start_blended_pal(object, 3, 0, 8);
    }
    if (state->unk_2D4) {
        target.quad = *(TI128 *)(((u8 *)state->unk_2D4) + 0x10);
        heading = fast_arc_tan(*(float *)(((u8 *)state->unk_2D4) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_2D4) + 0x14) - object->position[1]);
    } else {
        target.quad = *(TI128 *)&g_hero.motion;
        heading = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
    }
    range = vec_distance_xy(object->position, &target);
    switch (object->behavior) {
    case 2: {
        if (flag_set_second_pending(object)) {
            if (object->next_seq != 10)
                anim_start_blended_pal(object, 10, 0, 8);
            object->unk_BC = 0;
            moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f, 0.0008377582f, 0.062831864f);
            robot_pick_random_walk_target(object, arena_get_camera_point(object->parent));
            object->state_time = 10000;
        }
        if (object->unk_BC == 1 && object->state_time >= 251) {
            selection = math_random_int_below(5);
            switch (selection) {
            case 0: if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 8); break;
            case 1: if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 8); break;
            case 2: if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, 8); break;
            case 3: if (object->next_seq != 6) anim_start_blended_pal(object, 6, 0, 8); break;
            }
            object->state_time = math_random_int_below(83);
        }
        if (state->unk_2E2) {
            moby_set_state(object, 5, 3);
            if (math_random_int_below(2)) {
                if (object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 8);
            } else if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 8);
        }
        angle = fast_arc_tan(target.f[0] - object->position[0], target.f[1] - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) > 2.7925272f)
            flamethrower_robot_save_state_turn(object);
        goal = (u8 *)state + 0x2C0;
        if (!object->unk_BC && vec_distance_xy(object->position, goal) < 0.5f)
            object->unk_BC = 1;
        else
            moby_l01_turn_toward_target_pal((char *)object, (char *)goal);
        break;
    }
    case 4: {
        s32 flags = moby_dispatch_action_by_kind(object, (SDataCallDispatchContext *)((u8 *)state + 0x50));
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
            object->unk_BC = 0;
            if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 0);
            state->unk_13C = -1;
        }
        if (object->unk_BC == 0 && (s32)object->state_time > state->unk_2E8) {
            if (object->next_seq != 10) anim_start_blended_pal(object, 10, 0, 8);
            object->unk_BC = 1;
        } else if (object->unk_BC == 1) {
            if (coll_point_inside_record_volume(object->position, arena_get_state_word(object->parent))) {
                moby_set_state(object, 4, 2);
                state->unk_13C = cam_hook_return_minus_one(object->parent);
            }
            moby_l01_turn_toward_target_pal((char *)object, arena_get_camera_point(object->parent));
        }
        break;
    case 6:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 9) anim_start_blended_pal(object, 9, 0, 8);
            moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f, 0.005026549f, 0.5026549f);
        }
        moby_step_at_own_position_factor_pal(object, heading);
        /* Fall through: both states leave when the movement flag is set. */
    case 5:
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, 7, -1);
        break;
    case 7:
        if (flag_set_first_pending(object)) {
            moby_set_controller_speed_limits(object, 0.0064000003f, 0.16000001f, 0.0008377582f, 0.062831864f);
            if (object->next_seq != 10) anim_start_blended_pal(object, 10, 0, 12);
        }
        if (object->seq != 13 && vec_distance_xy(object->position, g_hero.motion.pos) < 15.0f &&
            FastDiffRots(object->rot[2], fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1])) < 1.5707965f) {
            if (object->next_seq != 13) anim_start_blended_pal(object, 13, 0, 8);
            moby_set_controller_speed_limits(object, 0.0016000001f, 0.040000003f, 0.0008377582f, 0.062831864f);
        } else if (vec_distance_xy(object->position, g_hero.motion.pos) > 2.8f) {
            if (!robot_turn_toward_target_pal(object))
                moby_turn_toward_target_and_step_pal((char *)object, target.f, state->unk_2D8);
        } else {
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
            moby_step_controller_pal(object, object->position, angle);
        }
        angle = fast_arc_tan(target.f[0] - object->position[0], target.f[1] - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) > 2.7925272f)
            flamethrower_robot_save_state_turn(object);
        if (object->seq == 13) {
            bounds[1].quad = 0;
            bounds[1].f[0] = object->position[0];
            bounds[1].f[1] = object->position[1];
            bounds[1].f[2] = object->position[2];
            bounds[1].f[3] = 2.0f;
            bounds[0].quad = bounds[1].quad;
            if (fast_bsphere_check(bounds, 128.0f) > 0) {
                s32 i;
                s32 j;
                ActorVector *particle_ptr;
                moby_transform_joint_point((char *)object, 4, (char *)matrix);
                qcopy(&bounds[1], &matrix[1]);
                moby_transform_joint_to_world((char *)object, 4, (char *)&effect);
                vec_scale_to_length(&near_point, bounds + 1, 0.85f);
                vec_scale_to_length(&far_point, bounds + 1, 1.6f);
                vec_scale_to_length(&velocity, matrix + 1, 0.3f);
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
                        coll_sweep_from_object(object, &effect, 0.3f, 0x4000001, (float)((u8 *)state)[0x34], 1.0f, 0, 1, 0);
                        coll_sweep_from_object(object, &near_point, 0.3f, 0x4000001, (float)((u8 *)state)[0x34], 1.0f, 0, 1, 0);
                        coll_sweep_from_object(object, &far_point, 0.3f, 0x4000001, (float)((u8 *)state)[0x34], 1.0f, 0, 1, 0);
                    }
                }
                particle.f[0] = 0.0f;
                particle.f[1] = 0.0f;
                particle.f[2] = 0.1f;
                particle.f[3] = 1.0f;
                for (j = 0; j < 2; j++) {
                    u8 *part = part_spawn_cloud_pal(&near_point, particle_ptr, 12, 60, 0x606060, 3,
                        105000.0f, 21000.0f, 1.0f, -0.0002f, 0.0f);
                    if (part) {
                        part[2] = *g_chain_link_palette.ids;
                        part[3] = 0x44;
                        if (math_random_int_range(0, 1)) {
                            u8 *tail;
                            u16 alpha;
                            part[3] = 0x48;
                            alpha = 127;
                            *(u32 *)(part + 4) = 0x70707F;
                            tail = part + 0x20;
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

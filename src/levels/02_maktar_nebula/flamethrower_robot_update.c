#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"
#include "globals/chain_link_palette.h"

extern struct Particle *part_spawn_cloud(struct Moby *position, void *velocity, int life, int alpha, int rgb,
    int spin_speed, float size, float size_step, float velocity_scale, float up_speed, float carry);
extern void *part_spawn_gravity_fade(void *, void *, int, unsigned int, int, int, int, float, float, float, int);
/* flamethrower_l02_robot_update: own unit for -frac2-gcse-unsplit-edges (hero %hi kept in $s1 across case 7).
 * The second particle loop's preheader follows loop.c move_movables: a movable is hoisted in
 * the first pass only while threshold * savings * lifetime >= the loop's insn count, with the
 * threshold starting at 61 and dropping by 3 per hoisted insn. Retail hoists all seven
 * constants in one pass in the order palette %hi/%lo, 0x44, 0x48, 0x7F, 0x70707F, 0x70, so
 * 127 is set before 0x70707F (alpha, set after the 0x48 store) and the loop has at most 46
 * insns: the particle template is passed through tmpl, a register argument, which drops the
 * argument copy gcse leaves for &particle.
 * Also needed: hero target/heading through one symbol (g_hero.motion.pos and
 * g_hero.motion.pos), qcopy() for the matrix row copy, the g_chain_link_palette
 * palette struct (+0x5C), the tail = part + 0x20 local, separate loop counters,
 * cam_hook_return_minus_one taking one argument, coll_sweep_from_object with its first float before the int,
 * int flags from moby_dispatch_action_by_kind, and an explicit goal = state + 0x2C0 local.
 */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/flamethrower_robot.h"
#include "structs/vector.h"

typedef struct {
    u8 reserved_00[0x18]; u8 enabled; u8 count; u8 kind;
    u8 reserved_1b[0x65]; u8 payload[1];
} SDataCallDispatchContext;
extern ChainLinkPalette g_chain_link_palette;
extern void flamethrower_robot_update_common(u8 *);
extern char *arena_get_camera_point(char *);
extern void robot_pick_random_walk_target(u8 *, void *);
extern void flamethrower_robot_save_state_turn(u8 *);
extern void flamethrower_robot_knock_out(u8 *);
extern s32 arena_get_state_word(char *);
extern s32 robot_turn_toward_target(u8 *);
extern s32 coll_sweep_from_object(void *, void *, float, u32, float, float, s32, s32, s32);
extern void flamethrower_robot_update_hit_effects(u8 *);
extern void flamethrower_robot_draw_glow_trails(u8 *);

/* Update the sentry's patrol, alert state and close-range flame effect. */
/* Update handler of the Megacorp Security Robot - Flamethrower (moby class 3131). */
void flamethrower_l02_robot_update(Moby *object)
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
    u8 *hp;
    float dx;
    float dy;
    u8 *goal;

    if (object->state == 1 || object == 0 || object->state == MOBY_FREE || object->state == MOBY_DELETED)
        return;
    state = object->pvars;
    flamethrower_robot_update_common(object);
    if (object->state == 1 || object->state == MOBY_FREE || object->state == MOBY_DELETED)
        return;
    if ((s16)state->was_hit == 0 && object->behavior == 3) {
        moby_set_state(object, 4, 2);
        if (math_random_int_below(2)) {
            if (object->next_seq != 2)
                anim_start_blended(object, 2, 0, 10);
        } else if (object->next_seq != 3)
            anim_start_blended(object, 3, 0, 10);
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
                anim_start_blended(object, 10, 0, 10);
            object->command = 0;
            moby_set_controller_speed_limits(object, PER_SEC_SQ(16), PER_SEC(8), DEG_PER_SEC(2), PER_SEC(DEG(180)));
            robot_pick_random_walk_target(object, arena_get_camera_point(object->parent));
            object->state_time = 10000;
        }
        if (object->command == 1 && object->state_time >= 301) {
            selection = math_random_int_below(5);
            switch (selection) {
            case 0: if (object->next_seq != 2) anim_start_blended(object, 2, 0, 10); break;
            case 1: if (object->next_seq != 3) anim_start_blended(object, 3, 0, 10); break;
            case 2: if (object->next_seq != 5) anim_start_blended(object, 5, 0, 10); break;
            case 3: if (object->next_seq != 6) anim_start_blended(object, 6, 0, 10); break;
            }
            object->state_time = math_random_int_below(100);
        }
        if (*(s16 *)&state->was_hit) {
            moby_set_state(object, 5, 3);
            if (math_random_int_below(2)) {
                if (object->next_seq != 1) anim_start_blended(object, 1, 0, 10);
            } else if (object->next_seq != 4) anim_start_blended(object, 4, 0, 10);
        }
        angle = fast_arc_tan(target.f[0] - object->position[0], target.f[1] - object->position[1]);
        if (FastDiffRots(object->rot[2], angle) > DEG(160))
            flamethrower_robot_save_state_turn(object);
        goal = ((u8 *)state->flame_goal);
        if (!object->command && vec_distance_xy(object->position, goal) < 0.5f)
            object->command = 1;
        else
            moby_l01_turn_toward_target((char *)object, (char *)goal);
        break;
    }
    case 4: {
        s32 flags = moby_dispatch_action_by_kind(object, (SDataCallDispatchContext *)&state->reaction.fade.timer);
        if ((object->seq == 16 && math_random_int_below(30) == 0) || (flags & 1)) {
            moby_set_anim_type_three(object, 0, -1);
            flamethrower_robot_knock_out(object);
        } else if (flags & 2)
            moby_set_state(object, 7, 3);
    }
        break;
    }
    switch (object->state) {
    case 3:
        if (flag_set_first_pending(object)) {
            object->command = 0;
            if (object->next_seq != 2) anim_start_blended(object, 2, 0, 0);
            state->move.area_path = -1;
        }
        if (object->command == 0 && (s32)object->state_time > (s16)state->alert_delay) {
            if (object->next_seq != 10) anim_start_blended(object, 10, 0, 10);
            object->command = 1;
        } else if (object->command == 1) {
            if (coll_point_inside_record_volume(object->position, arena_get_state_word(object->parent))) {
                moby_set_state(object, 4, 2);
                state->move.area_path = cam_hook_return_minus_one(object->parent);
            }
            moby_l01_turn_toward_target((char *)object, arena_get_camera_point(object->parent));
        }
        break;
    case 6:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 9) anim_start_blended(object, 9, 0, 10);
            moby_set_controller_speed_limits(object, PER_SEC_SQ(16), PER_SEC(8), DEG(0.2f), PER_SEC(DEG(1440)));
        }
        moby_step_at_own_position_factor(object, heading);
        /* Fall through: both states leave when the movement flag is set. */
    case 5:
        if (object->anim_flags & MOBY_ANIM_ENDED)
            moby_set_state(object, 7, -1);
        break;
    case 7:
        if (flag_set_first_pending(object)) {
            moby_set_controller_speed_limits(object, PER_SEC_SQ(16), PER_SEC(8), DEG_PER_SEC(2), PER_SEC(DEG(180)));
            if (object->next_seq != 10) anim_start_blended(object, 10, 0, 15);
        }
        if (object->seq != 13 && vec_distance_xy(object->position, g_hero.motion.pos) < 15.0f &&
            FastDiffRots(object->rot[2], fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1])) < DEG(90)) {
            if (object->next_seq != 13) anim_start_blended(object, 13, 0, 10);
            moby_set_controller_speed_limits(object, PER_SEC_SQ(4), PER_SEC(2), DEG_PER_SEC(2), PER_SEC(DEG(180)));
        } else if (vec_distance_xy(object->position, g_hero.motion.pos) > 2.8f) {
            if (!robot_turn_toward_target(object))
                moby_turn_toward_target_and_step((char *)object, target.f, state->turn_direction);
        } else {
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
            moby_step_controller(object, object->position, angle);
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
                Vec4 *tmpl;
                moby_transform_joint_point((char *)object, 4, (char *)matrix);
                qcopy(&bounds[1], &matrix[1]);
                moby_transform_joint_to_world((char *)object, 4, (char *)&effect);
                vec_scale_to_length(&near_point, bounds + 1, 0.85f);
                vec_scale_to_length(&far_point, bounds + 1, 1.6f);
                vec_scale_to_length(&velocity, matrix + 1, 0.25f);
                vec_scale_to_length(bounds + 1, bounds + 1, 3.0f);
                FastVecAdd(&near_point, &near_point, &effect);
                FastVecAdd(&far_point, &far_point, &effect);
                near_point.f[2] -= 0.1f;
                tmpl = &particle;
                far_point.f[2] -= 0.1f;
                i = 2;
                do {
                    float first;
                    float second;
                    float third;
                    vec_add_random_offset(effect.f, 0.1f);
                    first = math_random_float_range(0.2f, 0.4f) * 210000.0f;
                    second = math_random_float_range(1.0f, 1.5f) * 210000.0f;
                    third = math_random_signed_float_range(0.0f, 0.01f);
                    part_spawn_gravity_fade(&effect, &velocity, 9, 0x808080, 30, 127, 32, first, second, third, 0);
                    if (range < 3.0f) {
                        coll_sweep_from_object(object, &effect, 0.3f, 0x4000001, (float)state->info.damage, 1.0f, 0, 1, 0);
                        coll_sweep_from_object(object, &near_point, 0.3f, 0x4000001, (float)state->info.damage, 1.0f, 0, 1, 0);
                        coll_sweep_from_object(object, &far_point, 0.3f, 0x4000001, (float)state->info.damage, 1.0f, 0, 1, 0);
                    }
                } while (--i >= 0);
                particle.f[0] = 0.0f;
                particle.f[1] = 0.0f;
                particle.f[2] = 0.1f;
                particle.f[3] = 1.0f;
                for (j = 0; j < 2; j++) {
                    Particle *part = part_spawn_cloud(&near_point, tmpl, 15, 60, 0x606060, 3,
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

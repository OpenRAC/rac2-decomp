#include "names.h"
#include "game/render.h"
/* blade_ball_update_pal, the PAL copy of blade_ball_update: the same C with the 50 Hz literals and
 * PAL's own callees, where part_spawn_ground_effect's size argument is g_blade_ball_ground_effect_param * 1.44f and its 60 becomes 50. */
#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "pvars/blade_ball.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "pal_frames.h"

extern LevelPath *g_paths_l02[];
extern float g_blade_ball_turn_rate_x __attribute__((sda));
extern float g_blade_ball_turn_rate_y[] __attribute__((sda));
extern float g_blade_ball_turn_rate_z[] __attribute__((sda));
extern float g_blade_ball_size_min __attribute__((sda));
extern float g_blade_ball_size_max __attribute__((sda));
extern float g_blade_ball_spread_min __attribute__((sda));
extern float g_blade_ball_spread_max __attribute__((sda));
extern float g_blade_ball_up_speed_min __attribute__((sda));
extern float g_blade_ball_up_speed_max __attribute__((sda));
extern float g_blade_ball_ground_effect_param __attribute__((sda));
extern void blade_ball_update_common_pal(u8 *);
extern s32 coll_sweep_from_object(void *, void *, u32, float, float, float, s32, s32, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern void moby_set_anim_type_three_pal(void *, s32, s32);
extern void blade_ball_explode_pal(u8 *);
extern char *arena_get_camera_point(char *);
extern s32 arena_get_state_word(char *);
extern int moby_turn_toward_target_l01_pal(char *, char *);
extern s32 moby_turn_toward_target_and_step_pal(char *, float *, float);
/* The second GPR is a bone index, consumed by moby_transform_joint_to_world. */
extern s32 coll_test_hit_at_bone(float, float, float, void *, s32, s32, s32, s32, s32);
extern void *part_spawn_ground_effect(float, float, float, void *, s32, u32, s32, s32, float *, s32);
extern void blade_ball_update_hit_reaction(u8 *);

/* Follow the patrol path, handle landing and contact states, then emit the trail. */
void blade_ball_update_pal(Moby *object)
{
    Vec4 target;
    Vec4 point;
    Vec4 velocity;
    BladeBallVars *state;
    u8 *ground;
    float range;
    float height;
    s32 i;

    if (object->state == 1 || object == 0 || object->state == MOBY_FREE || object->state == MOBY_DELETED)
        return;
    state = object->pvars;
    blade_ball_update_common_pal(object);
    if (state->target) {
        target.q = *(VecQuad *)(((void *)state->target) + 0x10);
        fast_arc_tan(state->target->position[0] - object->position[0], state->target->position[1] - object->position[1]);
    } else {
        target.q = ((Vec4 *)&g_hero.motion)->q;
        fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
    }
    range = vec_distance_xy(object->position, &target);
    if (object->state == 1 || object == 0 || object->state == MOBY_FREE || object->state == MOBY_DELETED)
        return;
    if (object->behavior == 4) {
        qcopy(&point, object->position);
        state->move.velocity[2] -= state->move.gravity;
        FastVecAdd(object->position, object->position, state->move.velocity);
        if (CollLine(&point, object->position, 0, object, 0) ||
            coll_test_point(object->position, 4, object, 0.3f) || math_random_int_below(30) == 0) {
            coll_sweep_from_object(object, object->position, 0x10000, 0.5f, (float)(state->info.damage * 3), 1.0f, 0, 1, 0);
            if (state->info.health > 0.0f) {
                moby_set_state(object, BLADE_BALL_COMES_CLOSER, 3);
                if (object->next_seq) anim_start_blended_pal(object, 0, 0, 4);
            } else {
                moby_set_anim_type_three_pal(object, 0, 1);
                blade_ball_explode_pal(object);
            }
        }
    }
    ground = 0;
    if (object->parent)
        ground = (float *)arena_get_camera_point(object->parent);
    switch (object->state) {
    case BLADE_BALL_STANDS:
        if (flag_set_first_pending(object)) {
            moby_set_controller_speed_limits(object, 0.024f, PAL_SPEED(PER_SEC(20)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            object->command = 0;
        }
        if (!object->command && (s32)object->state_time > state->alert_delay)
            object->command = 1;
        else if (object->command == 1) {
            if (coll_point_inside_record_volume(object->position, arena_get_state_word(object->parent)))
                moby_set_state(object, BLADE_BALL_WANDERS, 3);
            moby_turn_toward_target_l01_pal((char *)object, arena_get_camera_point(object->parent));
        }
        break;
    case BLADE_BALL_STARTS_FIGHT:
        if (object->state_time > 21) {
            if (object->next_seq) anim_start_blended_pal(object, 0, 0, 4);
            moby_set_state(object, BLADE_BALL_COMES_CLOSER, 3);
        }
        break;
    case BLADE_BALL_WANDERS:
        {
            LevelPath *path = g_paths_l02[state->area];
            if (flag_set_first_pending(object)) {
                u8 *cursor = (unsigned char *)path->points;
                s32 closest = 0;
                s32 index;
                float best;
                moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(100)), PAL_SPEED(PER_SEC(200)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
                state->height = *(float *)(ground + 8) + math_random_float_range(1.0f, 3.0f);
                best = vec_distance_xy(object->position, cursor);
                for (index = 0; index < path->count - 1; index++) {
                    float next = vec_distance_xy(object->position, cursor);
                    if (next < best) { best = next; closest = index; }
                    cursor += 0x10;
                }
                state->closest = closest;
                state->unk_1B4 = math_random_int_below(2);
            } else {
                qcopy(&point, &path->points[state->closest]);
                point.f[2] = state->height;
                FastVecSub(&velocity, &point, object->position);
                vec_scale_to_length(&velocity, &velocity, state->speed);
                FastVecAdd(object->position, object->position, &velocity);
                if (*(s16 *)&state->unk_1B4) {
                    if (vec_distance_xy(object->position, &point) < 2.0f)
                        --state->closest;
                    if (state->closest < 0)
                        state->closest = path->count - 1;
                } else {
                    if (vec_distance_xy(object->position, &point) < 2.0f)
                        ++state->closest;
                    if (state->closest >= path->count)
                        state->closest = 0;
                }
                if (state->closest >= path->count - 6 && state->speed >= 0.120000005f)
                    state->speed -= PAL_ACCEL(0.0025f);
                light_moby_from_zones(object);
                moby_turn_toward_target_and_step_pal((char *)object, point.f, state->swerve);
                math_step_value_toward_target(&object->position[2], &state->move.velocity[2], state->height, PAL_ACCEL(PER_SEC_SQ(10)), PAL_ACCEL(PER_SEC_SQ(10)), PAL_SPEED(PER_SEC(10)));
            }
            if (*(s16 *)&state->was_hit) moby_set_state(object, BLADE_BALL_COMES_CLOSER, 3);
        }
        break;
    case BLADE_BALL_COMES_CLOSER:
        if (flag_set_first_pending(object))
            moby_set_controller_speed_limits(object, 0.012f, PAL_SPEED(1.0f), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
        if (range >= 1.7f)
            moby_turn_toward_target_and_step_pal((char *)object, target.f, state->swerve);
        height = *(float *)(ground + 8) + 0.7f;
        math_step_value_toward_target(&object->position[2], &state->move.velocity[2], height, PAL_ACCEL(PER_SEC_SQ(10)), PAL_ACCEL(PER_SEC_SQ(10)), PAL_SPEED(PER_SEC(10)));
        if (range < 1.7f && math_fabs(object->position[2] - height) < 0.1f) {
            object->state_time = 0;
            moby_set_state(object, BLADE_BALL_LANDS, -1);
        }
        break;
    case BLADE_BALL_SHOWS_BLADES:
        if (flag_set_first_pending(object) && object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 2);
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 4);
            moby_set_state(object, BLADE_BALL_ROLLS_AT_PLAYER, -1);
        }
        /* Emits nothing, but keeps a label here, so case 9's tail stays apart from case 12's. */
        height = 0.0f;
        break;
    case BLADE_BALL_ROLLS_AT_PLAYER:
        if (flag_set_second_pending(object)) {
            moby_set_controller_speed_limits(object, PAL_ACCEL(PER_SEC_SQ(4)), PAL_SPEED(PER_SEC(2)), PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
            object->state_time = 0;
        }
        object->anim_speed = 1.75f;
        math_step_value_toward_target(&object->position[2], &state->move.velocity[2], *(float *)(ground + 8) + 0.7f, PAL_ACCEL(PER_SEC_SQ(10)), PAL_ACCEL(PER_SEC_SQ(10)), PAL_SPEED(PER_SEC(10)));
        if (range >= 1.7f)
            moby_turn_toward_target_l01_pal((char *)object, (char *)&target);
        else if (range < 1.7f) {
            FastVecSub(&point, object->position, &target);
            vec_scale_to_length(&point, &point, 2.0f);
            FastVecAdd(&point, &point, object->position);
            moby_turn_toward_target_l01_pal((char *)object, (char *)&point);
        }
        i = 0;
        do {
            coll_test_hit_at_bone(0.5f, (float)state->info.damage, 1.0f, object, i, 0x4000001, 0, 1, 0);
        } while (++i < 4);
        if (g_hero.damage_source_moby == object) {
            moby_set_state(object, BLADE_BALL_HIDES_BLADES, -1);
            if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 4);
            object->anim_speed = 1.0f;
        }
        if (range > 4.0f && object->state_time > PAL_FRAMES(120)) {
            if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, PAL_FRAMES(15));
            moby_set_state(object, BLADE_BALL_STARTS_FIGHT, -1);
            object->anim_speed = 1.0f;
        }
        break;
    case BLADE_BALL_HIDES_BLADES:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (object->next_seq) anim_start_blended_pal(object, 0, 0, PAL_FRAMES(15));
            moby_set_state(object, BLADE_BALL_COMES_CLOSER, -1);
        }
        break;
    case BLADE_BALL_LANDS:
        if (object->state_time > 36) {
            moby_set_state(object, BLADE_BALL_SHOWS_BLADES, -1);
            if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 2);
            object->anim_speed = 1.0f;
        }
        break;
    }
    state->angle_170 = math_move_angle_toward_target(state->angle_170, g_blade_ball_turn_rate_x * PAL_SPEED(DEG_PER_SEC(1)), 0.0625f);
    state->angle_174 = math_move_angle_toward_target(state->angle_174, g_blade_ball_turn_rate_y[0] * PAL_SPEED(DEG_PER_SEC(1)), 0.0625f);
    state->angle_178 = math_move_angle_toward_target(state->angle_178, g_blade_ball_turn_rate_z[0] * PAL_SPEED(DEG_PER_SEC(1)), 0.0625f);
    object->rot[0] = FastAddRotations(object->rot[0], state->angle_170);
    object->rot[1] = FastAddRotations(object->rot[1], state->angle_174);
    object->rot[2] = FastAddRotations(object->rot[2], state->angle_178);
    if (ground && object->position[2] <= *(float *)(ground + 8) + 0.4f) {
        if (!object->in_view) {
            state->move.velocity[2] = PAL_SPEED(PER_SEC(1));
            object->position[2] = *(float *)(ground + 8) + 0.3f;
        } else if (coll_test_point(object->position, 6, 0, 0.3f)) {
            float size;
            s32 side;
            state->move.velocity[2] = PAL_SPEED(PER_SEC(1));
            object->position[2] = *(float *)(ground + 8) + 0.3f;
            point.f[0] = object->position[0] + math_random_float_range(-0.01f, 0.01f);
            point.f[1] = object->position[1] + math_random_float_range(-0.01f, 0.01f);
            point.f[2] = object->position[2] - 0.3f;
            size = math_random_float_range(g_blade_ball_size_min, g_blade_ball_size_max);
            side = math_random_int_below(2);
            if (!side) side--;
            vec_random_direction(velocity.f, g_blade_ball_spread_min * PAL_SPEED(PER_SEC(1)), g_blade_ball_spread_max * PAL_SPEED(PER_SEC(1)));
            velocity.f[2] = math_random_float_range(g_blade_ball_up_speed_min, g_blade_ball_up_speed_max) * PAL_SPEED(PER_SEC(1));
            part_spawn_ground_effect(size * 0.1f, size, g_blade_ball_ground_effect_param * 1.44f, &point, 50, 0x7F007F7F, 0, side, velocity.f, 0);
        }
    }
    if (state->move.blocked_frames > PAL_FRAMES(180)) {
        moby_set_anim_type_three_pal(object, 0, 1);
        blade_ball_explode_pal(object);
        state->move.blocked_frames = 0;
    }
    coll_sweep_from_object(object, object->position, 0x4000000, 0.8f, 1.0f, 1.0f, 0, 1, 0);
    blade_ball_update_hit_reaction(object);
}

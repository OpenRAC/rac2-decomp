/* func_PAL_L02_00410A1C, the PAL copy of func_L02_0040BE08: the same C with the 50 Hz literals and
 * PAL's own callees, where func_002C2210's size argument is D_L02_001B1948 * 1.44f and its 60 becomes 50. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BladeBallPalVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x68];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x50];
    /* 0xE0 */ s32 unk_E0;
    /* 0xE4 */ u8 pad_E4[0x1C];
    /* 0x100 */ f32 unk_100[4];
    /* 0x110 */ u8 pad_110[0x60];
    /* 0x170 */ f32 angle_170;
    /* 0x174 */ f32 angle_174;
    /* 0x178 */ f32 angle_178;
    /* 0x17C */ u8 pad_17C[0x4];
    /* 0x180 */ s32 unk_180;
    /* 0x184 */ void *unk_184;
    /* 0x188 */ f32 unk_188;
    /* 0x18C */ u8 pad_18C[0x4];
    /* 0x190 */ f32 unk_190;
    /* 0x194 */ s32 closest;
    /* 0x198 */ f32 unk_198;
    /* 0x19C */ u8 pad_19C[0x18];
    /* 0x1B4 */ u16 unk_1B4;
    /* 0x1B6 */ u8 pad_1B6[0x2];
    /* 0x1B8 */ s16 unk_1B8;
    /* 0x1BA */ s16 alert_delay;
} BladeBallPalVars;

typedef int TI128 __attribute__((mode(TI)));
typedef union { TI128 quad; float f[4]; u32 word[4]; } PatrolVector;
extern u8 *g_route_polygons[];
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
extern float fast_arc_tan(float, float);
extern float vec_distance_xy(void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern s32 CollLine(void *, void *, s32, void *, s32);
extern s32 coll_test_point(void *, s32, void *, float);
extern s32 math_random_int_below(s32);
extern s32 coll_sweep_from_object(void *, void *, u32, float, float, float, s32, s32, s32);
extern void moby_set_state(u8 *, u8, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern void moby_set_anim_type_three_pal(void *, s32, s32);
extern void blade_ball_explode_pal(u8 *);
extern char *arena_get_camera_point(char *);
extern s32 flag_set_first_pending(u8 *);
extern s32 flag_set_second_pending(u8 *);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern s32 arena_get_state_word(char *);
extern s32 coll_point_inside_record_volume(void *, s32);
extern int moby_l01_turn_toward_target_pal(char *, char *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void func_002A677C(void *);
extern s32 moby_turn_toward_target_and_step_pal(char *, float *, float);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern float math_random_float_range(float, float);
extern float math_fabs(float);
/* The second GPR is a bone index, consumed by func_0029FCC0. */
extern s32 coll_test_hit_at_bone(float, float, float, void *, s32, s32, s32, s32, s32);
extern float math_move_angle_toward_target(float, float, float);
extern float FastAddRotations(float, float);
extern void vec_random_direction(float *, float, float);
extern void *part_spawn_ground_effect(float, float, float, void *, s32, u32, s32, s32, float *, s32);
extern void blade_ball_update_hit_reaction(u8 *);

/* Follow the patrol path, handle landing and contact states, then emit the trail. */
void blade_ball_update_pal(Moby *object)
{
    PatrolVector target;
    PatrolVector point;
    PatrolVector velocity;
    BladeBallPalVars *state;
    u8 *ground;
    float range;
    float height;
    s32 i;

    if (object->state == 1 || object == 0 || object->state == MOBY_FREE || object->state == MOBY_DELETED)
        return;
    state = object->pvars;
    blade_ball_update_common_pal(object);
    if (state->unk_184) {
        target.quad = *(TI128 *)(((u8 *)state->unk_184) + 0x10);
        fast_arc_tan(*(float *)(((u8 *)state->unk_184) + 0x10) - object->position[0], *(float *)(((u8 *)state->unk_184) + 0x14) - object->position[1]);
    } else {
        target.quad = *(TI128 *)(PatrolVector *)&g_hero.motion;
        fast_arc_tan(g_hero.motion.pos[0] - object->position[0], g_hero.motion.pos[1] - object->position[1]);
    }
    range = vec_distance_xy(object->position, &target);
    if (object->state == 1 || object == 0 || object->state == MOBY_FREE || object->state == MOBY_DELETED)
        return;
    if (object->behavior == 4) {
        qcopy(&point, object->position);
        state->unk_100[2] -= state->unk_8C;
        FastVecAdd(object->position, object->position, state->unk_100);
        if (CollLine(&point, object->position, 0, object, 0) ||
            coll_test_point(object->position, 4, object, 0.3f) || math_random_int_below(30) == 0) {
            coll_sweep_from_object(object, object->position, 0x10000, 0.5f, (float)(((u8 *)state)[0x34] * 3), 1.0f, 0, 1, 0);
            if (state->unk_20 > 0.0f) {
                moby_set_state(object, 8, 3);
                if (object->next_seq) anim_start_blended_pal(object, 0, 0, 4);
            } else {
                moby_set_anim_type_three_pal(object, 0, 1);
                blade_ball_explode_pal(object);
            }
        }
    }
    ground = 0;
    if (object->parent)
        ground = (u8 *)arena_get_camera_point(object->parent);
    switch (object->state) {
    case 3:
        if (flag_set_first_pending(object)) {
            moby_set_controller_speed_limits(object, 0.024f, 0.40000004f, 0.0016755164f, 0.12566373f);
            object->unk_BC = 0;
        }
        if (!object->unk_BC && (s32)object->state_time > state->alert_delay)
            object->unk_BC = 1;
        else if (object->unk_BC == 1) {
            if (coll_point_inside_record_volume(object->position, arena_get_state_word(object->parent)))
                moby_set_state(object, 7, 3);
            moby_l01_turn_toward_target_pal((char *)object, arena_get_camera_point(object->parent));
        }
        break;
    case 4:
        if (object->state_time > 21) {
            if (object->next_seq) anim_start_blended_pal(object, 0, 0, 4);
            moby_set_state(object, 8, 3);
        }
        break;
    case 7:
        {
            u8 *path = g_route_polygons[state->unk_180];
            if (flag_set_first_pending(object)) {
                u8 *cursor = path + 0x10;
                s32 closest = 0;
                s32 index;
                float best;
                moby_set_controller_speed_limits(object, 0.040000003f, 4.0000005f, 0.0016755164f, 0.12566373f);
                state->unk_188 = *(float *)(ground + 8) + math_random_float_range(1.0f, 3.0f);
                best = vec_distance_xy(object->position, cursor);
                for (index = 0; index < *(s32 *)path - 1; index++) {
                    float next = vec_distance_xy(object->position, cursor);
                    if (next < best) { best = next; closest = index; }
                    cursor += 0x10;
                }
                state->closest = closest;
                state->unk_1B4 = math_random_int_below(2);
            } else {
                qcopy(&point, &((PatrolVector *)(path + 0x10))[state->closest]);
                point.f[2] = state->unk_188;
                FastVecSub(&velocity, &point, object->position);
                vec_scale_to_length(&velocity, &velocity, state->unk_198);
                FastVecAdd(object->position, object->position, &velocity);
                if (*(s16 *)((u8 *)state + 0x1B4)) {
                    if (vec_distance_xy(object->position, &point) < 2.0f)
                        --state->closest;
                    if (state->closest < 0)
                        state->closest = *(s32 *)path - 1;
                } else {
                    if (vec_distance_xy(object->position, &point) < 2.0f)
                        ++state->closest;
                    if (state->closest >= *(s32 *)path)
                        state->closest = 0;
                }
                if (state->closest >= *(s32 *)path - 6 && state->unk_198 >= 0.120000005f)
                    state->unk_198 -= 0.0036000002f;
                func_002A677C(object);
                moby_turn_toward_target_and_step_pal((char *)object, point.f, state->unk_190);
                math_step_value_toward_target(&object->position[2], &state->unk_100[2], state->unk_188, 0.004f, 0.004f, 0.20000002f);
            }
            if (state->unk_1B8) moby_set_state(object, 8, 3);
        }
        break;
    case 8:
        if (flag_set_first_pending(object))
            moby_set_controller_speed_limits(object, 0.012f, 1.2f, 0.0016755164f, 0.12566373f);
        if (range >= 1.7f)
            moby_turn_toward_target_and_step_pal((char *)object, target.f, state->unk_190);
        height = *(float *)(ground + 8) + 0.7f;
        math_step_value_toward_target(&object->position[2], &state->unk_100[2], height, 0.004f, 0.004f, 0.20000002f);
        if (range < 1.7f && math_fabs(object->position[2] - height) < 0.1f) {
            object->state_time = 0;
            moby_set_state(object, 10, -1);
        }
        break;
    case 9:
        if (flag_set_first_pending(object) && object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 2);
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (object->next_seq != 3) anim_start_blended_pal(object, 3, 0, 4);
            moby_set_state(object, 11, -1);
        }
        /* Emits nothing, but keeps a label here, so case 9's tail stays apart from case 12's. */
        height = 0.0f;
        break;
    case 11:
        if (flag_set_second_pending(object)) {
            moby_set_controller_speed_limits(object, 0.0016000001f, 0.040000003f, 0.0016755164f, 0.12566373f);
            object->state_time = 0;
        }
        object->anim_speed = 1.75f;
        math_step_value_toward_target(&object->position[2], &state->unk_100[2], *(float *)(ground + 8) + 0.7f, 0.004f, 0.004f, 0.20000002f);
        if (range >= 1.7f)
            moby_l01_turn_toward_target_pal((char *)object, (char *)&target);
        else if (range < 1.7f) {
            FastVecSub(&point, object->position, &target);
            vec_scale_to_length(&point, &point, 2.0f);
            FastVecAdd(&point, &point, object->position);
            moby_l01_turn_toward_target_pal((char *)object, (char *)&point);
        }
        i = 0;
        do {
            coll_test_hit_at_bone(0.5f, (float)((u8 *)state)[0x34], 1.0f, object, i, 0x4000001, 0, 1, 0);
        } while (++i < 4);
        if (g_hero.damage_source_moby == object) {
            moby_set_state(object, 12, -1);
            if (object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 4);
            object->anim_speed = 1.0f;
        }
        if (range > 4.0f && object->state_time > 100) {
            if (object->next_seq != 5) anim_start_blended_pal(object, 5, 0, 12);
            moby_set_state(object, 4, -1);
            object->anim_speed = 1.0f;
        }
        break;
    case 12:
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (object->next_seq) anim_start_blended_pal(object, 0, 0, 12);
            moby_set_state(object, 8, -1);
        }
        break;
    case 10:
        if (object->state_time > 36) {
            moby_set_state(object, 9, -1);
            if (object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 2);
            object->anim_speed = 1.0f;
        }
        break;
    }
    state->angle_170 = math_move_angle_toward_target(state->angle_170, g_blade_ball_turn_rate_x * 0.0003490659f, 0.0625f);
    state->angle_174 = math_move_angle_toward_target(state->angle_174, g_blade_ball_turn_rate_y[0] * 0.0003490659f, 0.0625f);
    state->angle_178 = math_move_angle_toward_target(state->angle_178, g_blade_ball_turn_rate_z[0] * 0.0003490659f, 0.0625f);
    object->rot[0] = FastAddRotations(object->rot[0], state->angle_170);
    object->rot[1] = FastAddRotations(object->rot[1], state->angle_174);
    object->rot[2] = FastAddRotations(object->rot[2], state->angle_178);
    if (ground && object->position[2] <= *(float *)(ground + 8) + 0.4f) {
        if (!object->in_view) {
            state->unk_100[2] = 0.020000001f;
            object->position[2] = *(float *)(ground + 8) + 0.3f;
        } else if (coll_test_point(object->position, 6, 0, 0.3f)) {
            float size;
            s32 side;
            state->unk_100[2] = 0.020000001f;
            object->position[2] = *(float *)(ground + 8) + 0.3f;
            point.f[0] = object->position[0] + math_random_float_range(-0.01f, 0.01f);
            point.f[1] = object->position[1] + math_random_float_range(-0.01f, 0.01f);
            point.f[2] = object->position[2] - 0.3f;
            size = math_random_float_range(g_blade_ball_size_min, g_blade_ball_size_max);
            side = math_random_int_below(2);
            if (!side) side--;
            vec_random_direction(velocity.f, g_blade_ball_spread_min * 0.020000001f, g_blade_ball_spread_max * 0.020000001f);
            velocity.f[2] = math_random_float_range(g_blade_ball_up_speed_min, g_blade_ball_up_speed_max) * 0.020000001f;
            part_spawn_ground_effect(size * 0.1f, size, g_blade_ball_ground_effect_param * 1.44f, &point, 50, 0x7F007F7F, 0, side, velocity.f, 0);
        }
    }
    if (state->unk_E0 > 150) {
        moby_set_anim_type_three_pal(object, 0, 1);
        blade_ball_explode_pal(object);
        state->unk_E0 = 0;
    }
    coll_sweep_from_object(object, object->position, 0x4000000, 0.8f, 1.0f, 1.0f, 0, 1, 0);
    blade_ball_update_hit_reaction(object);
}

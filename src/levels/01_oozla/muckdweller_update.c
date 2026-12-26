#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/muckdweller.h"
#include "structs/vector.h"

extern void muckdweller_update_targeting(void *);
extern void muckdweller_init(void *);
extern void part_spawn_moving_bubbles(void *);
extern void muckdweller_tick_timers(void *);
extern void muckdweller_find_farthest_anchor(void *, void *);
extern void moby_move_keeping_transform_alt(void *, void *);
extern s32 moby_move_keeping_transform(void *, void *);
extern void muckdweller_fire_spit_shot(void *, s32);
extern void part_spawn_puffs_around_point(void *, s32);
extern void part_queue_moby_for_glow(void *, s32, s32);
extern s32 FastDecTimer(void *);
extern s32 func_001163B0(void);
extern s32 math_random_int_range(s32, s32);
extern s32 math_random_int_below(s32);
extern s32 moby_dispatch_action_by_kind(void *, void *);
extern s32 level_has_pending_inner_flag(void *);
extern void anim_start_blended(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void SetDeathBits(void *, s32, s32);
extern f32 math_fabs(f32);
extern f32 FastVecLength(void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern f32 moby_get_anim_value(void *);
extern f32 math_random_signed_float_range(f32, f32);
extern f32 coll_probe_ground_height_below(void *, s32, f32);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, f32);
extern void matrix_mul_vec3(void *, void *, void *);
extern void euler_to_matrix(void *, void *);
extern void matrix_from_basis_rows(void *, void *);
extern f32 weapon_compute_shot_launch_speed(void *, void *, void *, f32, f32);
extern void MobySpringTurn(void *, f32, f32, f32, f32, void *);
extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, s32);
extern int coll_test_hit_at_bone(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 g_monster_vector_template[] MACRO_ADDR;

/* A 16-bit struct stays in HImode, so a local copy loads with lhu and tests with sll. */
typedef struct { s16 value; } Timer16;


/* Runs the moby's state machine on obj[0x95]; from state 3 on, except 5, it then eases the
   rotation at 0xF4 and 0xF0 towards a direction, each angle clamped to 40 degrees. */
/* Update handler for the Mutant Muckdweller moby. */
void muckdweller_update(Moby *obj)
{
    f32 delta[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    f32 matrix[16] __attribute__((aligned(16)));
    f32 inverse[16] __attribute__((aligned(16)));
    f32 oldInverse[16] __attribute__((aligned(16)));
    f32 height;
    MuckdwellerVars *state = obj->pvars;
    f32 rate, speed, angle, pitch;
    s32 result;

    if (obj->behavior)
        muckdweller_update_targeting(obj);
    switch (obj->behavior) {
    case 0:
        muckdweller_init(obj);
        break;
    case 1:
        if (state->unk_3D0) {
            obj->flags |= MOBY_HIDDEN;
            obj->collision = 0;
            obj->in_view = 0;
        }
        if (state->aim.found == 1 && FastDecTimer(&state->timer_3D4)) {
            if (state->unk_3D0) {
                muckdweller_find_farthest_anchor(obj, pos);
                FastVecSub(delta, pos, obj->position);
                rate = 0.033333335071802139282f;
                if (FastVecLength(delta) * rate < 0.13333334028720855713f)
                    speed = FastVecLength(delta) * rate;
                else
                    speed = 0.13333334028720855713f;
                vec_scale_to_length(delta, delta, speed);
                height = 0;
                delta[2] = weapon_compute_shot_launch_speed(obj->position, pos, &height, speed, -0.005f);
                qcopy(state->reaction.velocity, delta);
                qcopy(state->target_390, pos);
                if (obj->next_seq != 12)
                    anim_start_blended(obj, 12, 0, 2);
                if (height > 0)
                    obj->anim_speed = 51.0f / height;
                obj->collision = obj->pclass->collision;
                obj->in_view = 1;
                obj->flags &= ~MOBY_HIDDEN;
                moby_set_state(obj, 0, 2);
            } else {
                if (state->path_c != -1)
                    state->aim_target = state->path_c;
                if (obj->next_seq != 7)
                    anim_start_blended(obj, 7, 0, math_random_int_range(7, 12));
                moby_set_state(obj, 3, 3);
            }
        }
        break;
    case 2: {
        f32 distance;

        FastVecAdd(obj->position, obj->position, state->reaction.velocity);
        MobySpringTurn(obj, fast_arc_tan(state->aim.position[0] - obj->position[0], state->aim.position[1] - obj->position[1]),
                      state->move.turn_accel, state->move.braking, state->move.max_turn_speed * 2, &state->move.turn_velocity);
        state->reaction.velocity[2] -= 0.005f;
        if (state->reaction.velocity[2] <= 0 && math_fabs(obj->position[2] - state->target_390[2]) < -state->reaction.velocity[2]) {
            obj->anim_speed = 1;
            obj->position[2] = state->target_390[2];
            state->reaction.velocity[2] = 0;
            distance = vec_distance_xy(obj->position, state->target_390);
            if (distance < FastVecLength(state->reaction.velocity)) {
                qcopy(obj->position, state->target_390);
                qzero(state->reaction.velocity);
            }
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                qcopy(state->target_2B0, obj->position);
                if (obj->next_seq != 6)
                    anim_start_blended(obj, 6, 0, 10);
                obj->anim_speed = 1;
                state->turn_offset = math_random_signed_float_range(20, 45) * 0.01745329424738884f;
                if (state->path_c != -1)
                    state->aim_target = state->path_c;
                if (state->unk_3D3)
                    moby_set_state(obj, 2, 3);
                else {
                    if (state->chase_path != -1)
                        state->move.area_path = state->chase_path;
                    moby_set_state(obj, 3, 3);
                }
            }
        }
        break;
    }
    case 3:
        switch (obj->state) {
        case 1:
            if ((obj->anim_flags & MOBY_ANIM_ENDED) && !state->timer_3D8) {
                state->timer_3D8 = math_random_int_range(180, 440);
                if (obj->next_seq != 6)
                    anim_start_blended(obj, 6, 7, math_random_int_range(7, 12));
                moby_set_state(obj, 2, -1);
            }
            break;
        case 2:
            moby_move_keeping_transform_alt(obj, state->target_2B0);
            if (!obj->frame) {
                if ((state->aim.found == 1 || state->timer_3D6) &&
                    (state->linked_moby != -1 || (*((s32 *)state->target_uid) == obj->uid && !state->timer_404))) {
                    if (state->chase_path != -1)
                        state->move.area_path = state->chase_path;
                    state->timer_3D6 = 360;
                    if (state->linked_moby != -1) {
                        if (obj->next_seq != 7)
                            anim_start_blended(obj, 7, 0, math_random_int_range(7, 12));
                        moby_set_state(obj, 3, -1);
                    } else {
                        if (obj->next_seq != (func_001163B0() & 1) + 2)
                            anim_start_blended(obj, (func_001163B0() & 1) + 2, 0, math_random_int_range(7, 12));
                        moby_set_state(obj, 5, -1);
                    }
                } else {
                    Timer16 timer = *(Timer16 *)&state->timer_3D8;

                    if (state->timer_3D8)
                        break;
                    if (!state->timer_3D6 && state->linked_moby == -1) {
                        state->timer_3D8 = 120;
                        if (obj->next_seq != (func_001163B0() & 1))
                            anim_start_blended(obj, func_001163B0() & 1, 0, 12);
                        moby_set_state(obj, 1, 3);
                    } else if (!timer.value && state->linked_moby == -1) {
                        if (obj->next_seq != (func_001163B0() & 1) + 4)
                            anim_start_blended(obj, (func_001163B0() & 1) | 4, 0, 12);
                        moby_set_state(obj, 1, 3);
                    }
                }
            }
            break;
        case 3: {
            f32 distance;

            moby_move_keeping_transform(obj, state->target_390);
            distance = vec_distance_xy(obj->position, state->target_390);
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                if ((state->aim.moby->oclass != 0xB1A && distance <= 3) ||
                    (state->aim.moby->oclass == 0xB1A && distance < 1)) {
                    state->timer_404 = 180;
                    state->distance = 0.3f;
                    *(s32 *)&state->particle = 0;
                    if (obj->next_seq != 8)
                        anim_start_blended(obj, 8, 0, math_random_int_range(4, 7));
                    moby_set_state(obj, 0, 4);
                }
                if (state->aim.found != 1 && !state->timer_3D6 && state->linked_moby == -1 && !math_random_int_below(39)) {
                    if (!math_random_int_below(3)) {
                        state->timer_404 = 180;
                        state->distance = 0.3f;
                        *(s32 *)&state->particle = 0;
                        if (obj->next_seq != 8)
                            anim_start_blended(obj, 8, 0, math_random_int_range(4, 7));
                        moby_set_state(obj, 0, 4);
                    } else {
                        if (obj->next_seq != 6)
                            anim_start_blended(obj, 6, 0, math_random_int_range(12, 18));
                        moby_set_state(obj, 4, 3);
                    }
                }
            }
            break;
        }
        case 4:
            moby_move_keeping_transform_alt(obj, state->target_2B0);
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                if (!state->timer_404 || vec_distance_xy(obj->position, g_hero.motion.pos) > 7) {
                    state->timer_3D8 = 60;
                    if (obj->next_seq != (func_001163B0() & 1) + 4)
                        anim_start_blended(obj, (func_001163B0() & 1) | 4, 0, 12);
                    moby_set_state(obj, 1, 3);
                }
            }
            break;
        case 5:
            MobySpringTurn(obj, fast_arc_tan(state->aim.position[0] - obj->position[0], state->aim.position[1] - obj->position[1]),
                          state->move.turn_accel * 2, state->move.braking, state->move.max_turn_speed * 2, &state->move.turn_velocity);
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                if (obj->next_seq != 7)
                    anim_start_blended(obj, 7, 0, math_random_int_range(7, 12));
                moby_set_state(obj, 3, -1);
            }
            break;
        }
        break;
    case 4: {
        f32 distance;
        Moby *target;

        distance = moby_get_anim_value(obj);
        target = (void *)state->aim.moby;
        math_approach_target_with_direction_mode(&obj->rot[2], fast_arc_tan(target->position[0] - obj->position[0], target->position[1] - obj->position[1]),
                      state->move.turn_accel, state->move.turn_braking, state->move.max_turn_speed, &state->move.turn_velocity, 0);
        if (obj->seq == 8 && distance >= 18 && distance <= 23) {
            obj->anim_speed = 0.4f;
            coll_test_hit_at_bone(obj, 0, 0x4000001, 0, 1, 0, 0.2f, (f32)state->info.damage, 1);
            muckdweller_fire_spit_shot(obj, 0);
        } else {
            obj->anim_speed = 1;
            muckdweller_fire_spit_shot(obj, 1);
        }
        if (obj->seq == 8 && distance >= 25) {
            state->mouth_x = FastCos(obj->rot[2]) * 3.25f;
            state->mouth_y = FastSin(obj->rot[2]) * 3.25f;
            state->mouth_z = 0;
            FastVecAdd(&state->mouth_x, &state->mouth_x, obj->position);
            *(f32 *)&state->mouth_z = coll_probe_ground_height_below(&state->mouth_x, 0, 0.5f) + 0.025f;
            part_spawn_puffs_around_point(obj, 1);
        }
        if (obj->anim_flags & MOBY_ANIM_ENDED) {
            if (obj->next_seq != 6)
                anim_start_blended(obj, 6, 0, math_random_int_range(12, 18));
            moby_set_state(obj, 4, 3);
        }
        break;
    }
    case 5:
        result = moby_dispatch_action_by_kind(obj, &state->reaction.fade.timer);
        if (result & 1)
            moby_set_state(obj, 0, 6);
        else if (result & 2) {
            state->group_index = -1;
            part_spawn_moving_bubbles(obj);
            if (state->chase_path != -1)
                state->move.area_path = state->chase_path;
            if (state->path_c != -1)
                state->aim_target = state->path_c;
            state->timer_3D6 = 600;
            state->timer_3D8 = 30;
            if (obj->next_seq != (func_001163B0() & 1) + 4)
                anim_start_blended(obj, (func_001163B0() & 1) | 4, 0, 12);
            moby_set_state(obj, 1, 3);
        }
        break;
    case 6:
        SetDeathBits(obj, 0, 3);
        part_spawn_moving_bubbles(obj);
        part_spawn_puffs_around_point(obj, 1);
        part_queue_moby_for_glow(obj, 0, 0);
        break;
    }
    if (obj->behavior != 5 && obj->behavior >= 3) {
        *(VecQuad *)pos = 0;
        pos[2] = obj->rot[2];
        *(VecQuad *)delta = *(VecQuad *)pos;
        euler_to_matrix(matrix, delta);
        matrix_from_basis_rows(inverse, matrix);
        matrix_from_basis_rows(oldInverse, obj->rot_rows);
        {
            f32 *v;
            u8 *target = (void *)state->move.ground_moby;

            if (target && !level_has_pending_inner_flag(target)) {
                v = pos;
                qcopy(v, g_monster_vector_template);
            } else
                vec_scale_to_length(pos, state->move.ground_normal, 1);
            v = pos;
            matrix_mul_vec3(v, v, inverse);
        }
        angle = fast_arc_tan(pos[2], pos[0]);
        pitch = -fast_arc_tan(pos[2], pos[1]);
        if (angle > 0.69813179969787597656f)
            angle = 0.69813179969787597656f;
        else if (angle < -0.69813179969787597656f)
            angle = -0.69813179969787597656f;
        if (pitch > 0.69813179969787597656f)
            pitch = 0.69813179969787597656f;
        else if (pitch < -0.69813179969787597656f)
            pitch = -0.69813179969787597656f;
        math_approach_target_with_direction_mode(&obj->rot[1], angle, 0.0017453294713050127f, 0.0017453294713050127f,
                      0.10471977293491363525f, &state->pitch_velocity, 0);
        math_approach_target_with_direction_mode(obj->rot, pitch, 0.0017453294713050127f, 0.0017453294713050127f,
                      0.10471977293491363525f, &state->yaw_velocity, 0);
    }
    muckdweller_tick_timers(obj);
}

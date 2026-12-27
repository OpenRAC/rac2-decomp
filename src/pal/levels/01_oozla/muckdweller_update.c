#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/hero.h"
/* muckdweller_update_pal, the PAL copy of muckdweller_update: the same C at 50 Hz, with its frame counts,
   rates and accelerations rescaled and the random wait in state 3 scaled by 5/6. */
#include "moby_classes.h"
#include "pvars/muckdweller.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern void muckdweller_update_targeting(void *);
extern void muckdweller_init_pal(void *);
extern void part_spawn_moving_bubbles_pal(void *);
extern void muckdweller_tick_timers_pal(void *);
extern void muckdweller_find_farthest_anchor(void *, void *);
extern void moby_move_keeping_transform_alt_pal(void *, void *);
extern s32 moby_move_keeping_transform_pal(void *, void *);
extern void muckdweller_fire_spit_shot_pal(void *, s32);
extern void part_spawn_puffs_around_point(void *, s32);
extern void anim_start_blended_pal(void *, s32, s32, s32);
extern void SetDeathBits_pal(void *, s32, s32);
extern void MobySpringTurn(void *, f32, f32, f32, f32, void *);
extern f32 math_approach_target_with_direction_mode(void *, f32, f32, f32, f32, void *, s32);
extern int coll_test_hit_at_bone(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 g_monster_vector_template[] MACRO_ADDR;

/* A 16-bit struct stays in HImode, so a local copy loads with lhu and tests with sll. */
typedef struct { s16 value; } Timer16;


/* Runs the moby's state machine on obj[0x95]; from state 3 on, except 5, it then eases the
   rotation at 0xF4 and 0xF0 towards a direction, each angle clamped to 40 degrees. */
void muckdweller_update_pal(Moby *obj)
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
    case MUCKDWELLER_STARTS:
        muckdweller_init_pal(obj);
        break;
    case MUCKDWELLER_WAITS:
        if (state->starts_hidden) {
            obj->flags |= MOBY_HIDDEN;
            obj->collision = 0;
            obj->in_view = 0;
        }
        if (state->aim.found == 1 && FastDecTimer(&state->timer_3D4)) {
            if (state->starts_hidden) {
                muckdweller_find_farthest_anchor(obj, pos);
                FastVecSub(delta, pos, obj->position);
                rate = PER_SEC(2);
                if (FastVecLength(delta) * rate < PAL_SPEED(PER_SEC(8)))
                    speed = FastVecLength(delta) * rate;
                else
                    speed = PAL_SPEED(PER_SEC(8));
                vec_scale_to_length(delta, delta, speed);
                height = 0;
                delta[2] = weapon_compute_shot_launch_speed(obj->position, pos, &height, speed, -PAL_ACCEL(0.005f));
                qcopy(state->reaction.velocity, delta);
                qcopy(state->target_390, pos);
                if (obj->next_seq != 12)
                    anim_start_blended_pal(obj, 12, 0, 2);
                if (height > 0)
                    obj->anim_speed = 51.0f / height;
                obj->collision = obj->pclass->collision;
                obj->in_view = 1;
                obj->flags &= ~MOBY_HIDDEN;
                moby_set_state(obj, 0, MUCKDWELLER_JUMPS_OUT);
            } else {
                if (state->path_c != -1)
                    state->aim_target = state->path_c;
                if (obj->next_seq != 7)
                    anim_start_blended_pal(obj, 7, 0, math_random_int_range(7, 12));
                moby_set_state(obj, 3, MUCKDWELLER_IS_ON_LAND);
            }
        }
        break;
    case MUCKDWELLER_JUMPS_OUT: {
        f32 distance;

        FastVecAdd(obj->position, obj->position, state->reaction.velocity);
        MobySpringTurn(obj, fast_arc_tan(state->aim.position[0] - obj->position[0], state->aim.position[1] - obj->position[1]),
                      state->move.turn_accel, state->move.braking, state->move.max_turn_speed * 2, &state->move.turn_velocity);
        state->reaction.velocity[2] -= PAL_ACCEL(0.005f);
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
                    anim_start_blended_pal(obj, 6, 0, 10);
                obj->anim_speed = 1;
                state->turn_offset = math_random_signed_float_range(20, 45) * DEG(1);
                if (state->path_c != -1)
                    state->aim_target = state->path_c;
                if (state->unk_3D3)
                    moby_set_state(obj, 2, MUCKDWELLER_IS_ON_LAND);
                else {
                    if (state->chase_path != -1)
                        state->move.area_path = state->chase_path;
                    moby_set_state(obj, 3, MUCKDWELLER_IS_ON_LAND);
                }
            }
        }
        break;
    }
    case MUCKDWELLER_IS_ON_LAND:
        switch (obj->state) {
        case 1:
            if ((obj->anim_flags & MOBY_ANIM_ENDED) && !state->timer_3D8) {
                int wait = math_random_int_range(180, 440);

                wait = PAL_FRAMES(wait);
                state->timer_3D8 = wait;
                if (obj->next_seq != 6)
                    anim_start_blended_pal(obj, 6, 7, math_random_int_range(7, 12));
                moby_set_state(obj, 2, -1);
            }
            break;
        case 2:
            moby_move_keeping_transform_alt_pal(obj, state->target_2B0);
            if (!obj->frame) {
                if ((state->aim.found == 1 || state->timer_3D6) &&
                    (state->linked_moby != -1 || (*(s32 *)state->target_uid == obj->uid && !state->timer_404))) {
                    if (state->chase_path != -1)
                        state->move.area_path = state->chase_path;
                    state->timer_3D6 = 300;
                    if (state->linked_moby != -1) {
                        if (obj->next_seq != 7)
                            anim_start_blended_pal(obj, 7, 0, math_random_int_range(7, 12));
                        moby_set_state(obj, 3, -1);
                    } else {
                        if (obj->next_seq != (rand() & 1) + 2)
                            anim_start_blended_pal(obj, (rand() & 1) + 2, 0, math_random_int_range(7, 12));
                        moby_set_state(obj, 5, -1);
                    }
                } else {
                    Timer16 timer = *(Timer16 *)&state->timer_3D8;

                    if (state->timer_3D8)
                        break;
                    if (!state->timer_3D6 && state->linked_moby == -1) {
                        state->timer_3D8 = 100;
                        if (obj->next_seq != (rand() & 1))
                            anim_start_blended_pal(obj, rand() & 1, 0, 12);
                        moby_set_state(obj, 1, MUCKDWELLER_IS_ON_LAND);
                    } else if (!timer.value && state->linked_moby == -1) {
                        if (obj->next_seq != (rand() & 1) + 4)
                            anim_start_blended_pal(obj, (rand() & 1) | 4, 0, 12);
                        moby_set_state(obj, 1, MUCKDWELLER_IS_ON_LAND);
                    }
                }
            }
            break;
        case 3: {
            f32 distance;

            moby_move_keeping_transform_pal(obj, state->target_390);
            distance = vec_distance_xy(obj->position, state->target_390);
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                if ((state->aim.moby->oclass != MOBY_CLASS_BURSTING_POD && distance <= 3) ||
                    (state->aim.moby->oclass == MOBY_CLASS_BURSTING_POD && distance < 1)) {
                    state->timer_404 = 150;
                    state->distance = 0.3f;
                    state->particle = 0;
                    if (obj->next_seq != 8)
                        anim_start_blended_pal(obj, 8, 0, math_random_int_range(4, 7));
                    moby_set_state(obj, 0, MUCKDWELLER_SPITS);
                }
                if (state->aim.found != 1 && !state->timer_3D6 && state->linked_moby == -1 && !math_random_int_below(39)) {
                    if (!math_random_int_below(3)) {
                        state->timer_404 = 150;
                        state->distance = 0.3f;
                        state->particle = 0;
                        if (obj->next_seq != 8)
                            anim_start_blended_pal(obj, 8, 0, math_random_int_range(4, 7));
                        moby_set_state(obj, 0, MUCKDWELLER_SPITS);
                    } else {
                        if (obj->next_seq != 6)
                            anim_start_blended_pal(obj, 6, 0, math_random_int_range(12, 18));
                        moby_set_state(obj, 4, MUCKDWELLER_IS_ON_LAND);
                    }
                }
            }
            break;
        }
        case 4:
            moby_move_keeping_transform_alt_pal(obj, state->target_2B0);
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                if (!state->timer_404 || vec_distance_xy(obj->position, g_hero.motion.pos) > 7) {
                    state->timer_3D8 = 50;
                    if (obj->next_seq != (rand() & 1) + 4)
                        anim_start_blended_pal(obj, (rand() & 1) | 4, 0, 12);
                    moby_set_state(obj, 1, MUCKDWELLER_IS_ON_LAND);
                }
            }
            break;
        case 5:
            MobySpringTurn(obj, fast_arc_tan(state->aim.position[0] - obj->position[0], state->aim.position[1] - obj->position[1]),
                          state->move.turn_accel * 2, state->move.braking, state->move.max_turn_speed * 2, &state->move.turn_velocity);
            if (obj->anim_flags & MOBY_ANIM_ENDED) {
                if (obj->next_seq != 7)
                    anim_start_blended_pal(obj, 7, 0, math_random_int_range(7, 12));
                moby_set_state(obj, 3, -1);
            }
            break;
        }
        break;
    case MUCKDWELLER_SPITS: {
        f32 distance;
        Moby *target;

        distance = moby_get_anim_value(obj);
        target = state->aim.moby;
        math_approach_target_with_direction_mode(&obj->rot[2], fast_arc_tan(target->position[0] - obj->position[0], target->position[1] - obj->position[1]),
                      state->move.turn_accel, state->move.turn_braking, state->move.max_turn_speed, &state->move.turn_velocity, 0);
        if (obj->seq == 8 && distance >= 18 && distance <= 23) {
            obj->anim_speed = 0.4f;
            coll_test_hit_at_bone(obj, 0, 0x4000001, 0, 1, 0, 0.2f, (f32)state->info.damage, 1);
            muckdweller_fire_spit_shot_pal(obj, 0);
        } else {
            obj->anim_speed = 1;
            muckdweller_fire_spit_shot_pal(obj, 1);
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
                anim_start_blended_pal(obj, 6, 0, math_random_int_range(12, 18));
            moby_set_state(obj, 4, MUCKDWELLER_IS_ON_LAND);
        }
        break;
    }
    case MUCKDWELLER_IS_HIT:
        result = moby_update_hit_reaction(obj, &state->reaction.fade.timer);
        if (result & 1)
            moby_set_state(obj, 0, MUCKDWELLER_DIES);
        else if (result & 2) {
            state->group_index = -1;
            part_spawn_moving_bubbles_pal(obj);
            if (state->chase_path != -1)
                state->move.area_path = state->chase_path;
            if (state->path_c != -1)
                state->aim_target = state->path_c;
            state->timer_3D6 = 500;
            state->timer_3D8 = 25;
            if (obj->next_seq != (rand() & 1) + 4)
                anim_start_blended_pal(obj, (rand() & 1) | 4, 0, 12);
            moby_set_state(obj, 1, MUCKDWELLER_IS_ON_LAND);
        }
        break;
    case MUCKDWELLER_DIES:
        SetDeathBits_pal(obj, 0, 3);
        part_spawn_moving_bubbles_pal(obj);
        part_spawn_puffs_around_point(obj, 1);
        part_queue_moby_for_glow(obj, 0, 0);
        break;
    }
    if (obj->behavior != MUCKDWELLER_IS_HIT && obj->behavior >= MUCKDWELLER_IS_ON_LAND) {
        *(VecQuad *)pos = 0;
        pos[2] = obj->rot[2];
        vec_copy(delta, pos);
        euler_to_matrix(matrix, delta);
        matrix_from_basis_rows(inverse, matrix);
        matrix_from_basis_rows(oldInverse, obj->rot_rows);
        {
            f32 *v;
            Moby *target = state->move.ground_moby;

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
        if (angle > DEG(40))
            angle = DEG(40);
        else if (angle < -DEG(40))
            angle = -DEG(40);
        if (pitch > DEG(40))
            pitch = DEG(40);
        else if (pitch < -DEG(40))
            pitch = -DEG(40);
        math_approach_target_with_direction_mode(&obj->rot[1], angle, PAL_ACCEL(DEG_PER_SEC(6)), PAL_ACCEL(DEG_PER_SEC(6)),
                      PAL_SPEED(PER_SEC(DEG(360))), &state->pitch_velocity, 0);
        math_approach_target_with_direction_mode(obj->rot, pitch, PAL_ACCEL(DEG_PER_SEC(6)), PAL_ACCEL(DEG_PER_SEC(6)),
                      PAL_SPEED(PER_SEC(DEG(360))), &state->yaw_velocity, 0);
    }
    muckdweller_tick_timers_pal(obj);
}

#include "common.h"
#include "structs/impact.h"
#include "structs/collision.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/collision.h"
#include "game/gameplay.h"

/* hoverbike_update_racing_movement_pal, the PAL copy of hoverbike_update_racing_movement: the same C, where the rates become
   per-50 Hz-frame values, frame counts are rescaled, the idle speed step scales by 1.44f (0.72f when
   boosted) instead of halving, and *(s32 *)(bike + 0x148) takes the 50 Hz scale PAL_FRAMES(x).
   part_spawn_burst_l04 becomes part_spawn_burst_l04_pal; ResolveVehicleMovementCollisions becomes resolve_vehicle_movement_collisions_pal;
   anim_start_blended becomes anim_start_blended_pal; debris_spawn becomes debris_spawn_pal;
   SpawnExplosion becomes SpawnExplosion_pal. */
#include "enums/level.h"
#include "enums/cheat.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/vehicles.h"
#include "game/hero.h"
#include "pvars/hoverbike_racer.h"

extern char g_linked_level_number_c[];
extern int g_current_map_index __attribute__((sda));
extern int g_race_time_ticks __attribute__((sda));
extern u8 g_cheats[] __attribute__((sda));
extern CollisionHit g_collision_hit_l04;
extern Vec4 g_zero_vector_l04 __attribute__((sda));
extern void part_spawn_impact_smoke_and_sparks(Vec4 *, int, int, float, float);
extern void part_spawn_burst_l04_pal(Vec4 *, void *, int, int);
extern int resolve_vehicle_movement_collisions_pal(u8 *, u8 *, u8 *, u8 *, Vec4 *, Vec4 *, Vec4 *, u8 *, int, int *,
                             float, float, float, float, float);
extern Impact *moby_get_hit(void *, int, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern u8 *debris_spawn_pal(u8 *, int, Vec4 *, u8 *, int, int, float, Vec4 *, char *, float, char *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Hoverbike race movement (Barlow and Joba): follows the track target or steers freely, sets
 * speed, hover height and landing, applies the collision result and, on a crash (result 2),
 * spawns debris and an explosion.  g_linked_level_number_c is the link-time level number (4 or 11).
 * object+0x10, bike+0xD0 and bike+0xE0 are written as expressions: retail keeps them in
 * gcse's PRE registers, not in source variables. */
void hoverbike_update_racing_movement_pal(Moby *object, EnemyHoverbikeVars *bike)
{
    Vec4 hit, burst_velocity, up_target, start, crash_velocity, delta;
    Vec4 matrix[4];
    Vec4 target_pos, local_offset, local_delta;
    int flag;
    float ground, height, limit, speed, rate, side, blend;
    HoverbikeRacerVars *rider;
    int crash_result;

    hit.q = 0;
    hit.f[3] = -1.0f;
    start.q = *(VecQuad *)object->position;
    ground = coll_probe_ground_height_below(object->position, 0, 0.5f);
    limit = 0.0f;
    speed = limit;
    flag = 0;
    height = object->position[2] - ground;
    rider = (HoverbikeRacerVars *)(((Moby *)bike->target)->pvars);
    if (GetCollHitMaterial() == 7 && bike->in_air == 0)
        bike->near_hero = 1;
    else
        bike->near_hero = 0;
    if (bike->fight_frames > 0) {
        float cap;
        set_identity_matrix(matrix[0].f);
        matrix_from_basis_rows(matrix, bike->target->rot_rows);
        FastVecSub(delta.f, object->position, bike->target->position);
        transform_vector(local_delta.f, delta.f, matrix[0].f);
        side = math_fabs(local_delta.f[0]);
        if (bike->fight_state == 0 && bike->side_distance >= 1.0f && side < 1.5f && math_fabs(local_delta.f[1]) >= 1.0f) {
            bike->fight_state = 1;
            bike->side_distance_goal = 0.05f;
            bike->rate_scale = 2.0f;
            if (local_delta.f[1] > 0.0f) bike->target_roll = DEG(20);
            else bike->target_roll = -DEG(20);
        }
        bike->rider_turn.goal[0] = 0.0f;
        if (bike->fight_state == 1 && rider->is_airborne == 0) {
            bike->rider_turn.goal[0] = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), object->rot[2]) * 0.9f;
            if (bike->rider_turn.goal[0] > (PI / 2)) bike->rider_turn.goal[0] = PI / 2;
            if (bike->rider_turn.goal[0] < -(PI / 2)) bike->rider_turn.goal[0] = -(PI / 2);
            if (bike->knock_frames > 0) bike->rider_turn.goal[0] = bike->rider_turn.goal[0] * 0.45f;
            math_step_value_toward_target((float *)&bike->side_distance, (float *)(&bike->side_distance_velocity), bike->side_distance_goal, PAL_ACCEL(0.0025f), PAL_ACCEL(0.0025f), 0.24000001f);
            if (bike->side_distance_goal == 1.0f && bike->side_distance >= 1.0f) {
                bike->side_distance_goal = 1.0f;
                bike->fight_state = 0;
            }
        } else {
            math_step_value_toward_target((float *)&bike->side_distance, (float *)(&bike->side_distance_velocity), bike->side_distance_goal, PAL_ACCEL(PER_SEC_SQ(1)), PAL_ACCEL(PER_SEC_SQ(1)), PAL_SPEED(PER_SEC(8)));
        }
        if (local_delta.f[1] > 0.0f)
            FastVecScale(delta.f, bike->target->rot_rows[1], bike->side_distance);
        else
            FastVecScale(delta.f, bike->target->rot_rows[1], -bike->side_distance);
        FastVecAdd(target_pos.f, bike->target->position, delta.f);
        FastVecScale(delta.f, (float *)(rider->velocity), 5.0f);
        FastVecAdd(target_pos.f, target_pos.f, delta.f);
        set_identity_matrix(matrix[0].f);
        matrix_from_basis_rows(matrix, object->rot_rows);
        FastVecSub(delta.f, target_pos.f, object->position);
        transform_vector(local_offset.f, delta.f, matrix[0].f);
        rate = math_fabs(local_delta.f[0]) * 0.8f;
        if (rate > 1.0f) rate = 1.0f;
        if (rate < 0.0f) rate = 0.0f;
        rider->turn_scale = (1.0f - rate) * 1.75f;
        if (rider->turn_scale < 1.0f) rider->turn_scale = 1.0f;
        rate = (0.1f - local_delta.f[0]) * 12.5f;
        bike->goal_speed = rider->speed + rider->boost_speed;
        if (rate > 0.0f) {
            if (rate < 1.0f) rate = 0.0f;
            else if (rate > 4.0f) rate = 4.0f;
        } else if (rate > -1.0f) {
            rate = 0.0f;
        } else if (rate < -4.0f) {
            rate = -4.0f;
        }
        blend = bike->goal_speed * (rate * 0.03f);
        bike->goal_speed = bike->goal_speed + blend;
        if (math_fabs(bike->marker_angle) > 1.0471976f || rider->wrong_way_frames > 0 ||
            FastVecDot(&local_delta, &local_delta) > 121.0f || bike->goal_speed < PAL_SPEED(0.1f)) {
            bike->fight_frames = 0;
            bike->fight_state = 5;
        }
        if (bike->extra_speed > 0.0f) {
            cap = bike->speed_2D4 * PAL_SPEED(PER_SEC(1));
            if (cap < bike->goal_speed) bike->goal_speed = cap;
        }
        math_spring_float_to_goal((float *)&bike->speed, (float *)(&bike->speed_velocity), bike->goal_speed, PAL_ACCEL(0.027f), PAL_ACCEL(0.2f), PAL_ACCEL(PER_SEC_SQ(20)));
        if (local_offset.f[0] < 5.0f) local_offset.f[0] = 5.0f;
        matrix_mul_vec3(delta.f, local_offset.f, object->rot_rows);
        FastVecScale((float *)bike->velocity, delta.f, bike->speed / FastVecLength(delta.f));
        bike->velocity[2] = bike->gravity[2];
        math_approach_with_velocity(&object->rot[2], bike->target->rot[2], &bike->turn_speed, PAL_ACCEL(0.03f), PAL_ACCEL(0.3f), 0.08726648f, 0);
        if (--bike->fight_frames <= 0) hoverbike_select_route_point(object, bike, 0);
    } else {
        int idle = 1;
        bike->rider_turn.goal[0] = 0.0f;
        bike->rider_turn.goal[1] = 0;
        bike->rider_turn.goal[2] = 0;
        bike->target_roll = 0;
        if (bike->ground_hit != 0 && bike->in_air == 0) {
            ApproachValue((float *)&bike->speed, 0.060000002f, 0.0044f);
            idle = 0;
        } else if (GetCollHitMaterial() == 0 && bike->in_air == 0) {
            float ground_z;
            if (bike->speed > PAL_SPEED(PER_SEC(11.5f))) {
                ApproachValue((float *)&bike->speed, PAL_SPEED(PER_SEC(11.5f)), 0.0046f);
                idle = 0;
            }
            bike->boost_time = 0;
            ground_z = ground - 0.25f;
            matrix[0].q = *(VecQuad *)object->position;
            matrix[0].f[2] = ground_z;
            part_spawn_impact_smoke_and_sparks(matrix, 2, 0, ground_z, bike->speed + bike->boost_speed);
        }
        if (idle) {
            if (g_race_time_ticks < 200 && bike->start_place >= 11)
                rate = 0.0162f;
            else
                rate = (float)(bike->skill / 10) * 0.05f + 0.027f;
            math_spring_float_to_goal((float *)&bike->speed, (float *)(&bike->speed_velocity), bike->goal_speed,
                          rate * (bike->near_hero != 0 ? 0.72f : 1.44f), PAL_ACCEL(0.2f),
                          bike->near_hero != 0 ? PAL_ACCEL(PER_SEC_SQ(10)) : PAL_ACCEL(PER_SEC_SQ(20)));
        }
        if (bike->target->state == 2 && (u32)(((u8 *)bike->target)[0xBC] - 3) < 2) {
            bike->speed = 0.0f;
            speed = bike->speed;
        } else {
            float damping, heading, factor;
            speed = bike->speed + bike->boost_speed;
            if (bike->fight_state == 5 && bike->speed >= 0.3987f) bike->fight_state = 0;
            if (bike->fight_state == 4 && bike->is_nearest == 0) bike->fight_state = 0;
            side = 1.0f;
            damping = PAL_ACCEL(0.03f);
            limit = 0.0f;
            heading = fast_arc_tan(bike->route_point[0] - object->position[0], bike->route_point[1] - object->position[1]);
            blend = bike->speed * 2.2573361f;
            if (blend > side) blend = side;
            if (vec_apply_scaled_value(object, IntToFloat(object->draw_dist)) < 0) blend = limit;
            limit = math_lerp_float(0.08726648f, 0.04188791f, blend);
            factor = (side - blend) + side;
            if (factor > 1.9f) factor = 1.9f;
            if (bike->near_hero != 0) {
                limit = limit * 1.25f;
                factor = 2.75f;
            }
            damping = factor * damping;
            if (limit < PAL_SPEED(PER_SEC(DEG(0.1f)))) limit = PAL_SPEED(PER_SEC(DEG(0.1f)));
            math_approach_with_velocity(&object->rot[2], heading, &bike->turn_speed, damping, PAL_ACCEL(0.3f), limit, 0);
        }
        if (rider->aimer == object) speed = rider->speed + rider->boost_speed;
        if (bike->extra_speed > 0.0f) {
            float cap = bike->speed_2D4 * PAL_SPEED(PER_SEC(1));
            if (cap < speed) speed = cap;
        }
        blend = object->rot[2];
        delta.f[0] = FastCos(blend) * speed;
        delta.f[1] = FastSin(blend) * speed;
        delta.i[2] = 0;
        if (bike->near_hero != 0) {
            if (bike->knock_frames != 0 && bike->can_crash != 0) {
                FastVecScale(delta.f, bike->knock_direction, (float)bike->knock_frames * 0.030303031f);
                FastVecSub((float *)bike->velocity, bike->velocity, delta.f);
                bike->can_crash = 0;
            }
            FastVecScale(delta.f, delta.f, 0.025f);
            FastVecAdd((float *)bike->velocity, bike->velocity, delta.f);
            vec_clamp_length((float *)bike->velocity, speed);
        } else {
            *(VecQuad *)bike->velocity = (VecQuad)delta.q;
        }
    }
    if (g_cheats[CHEAT_BIG_HEAD_ENEMIES] != 0) bike->rider_turn.scale = 2.5f;
    else bike->rider_turn.scale = 1.0f;
    if ((u8 *)bike->rider != 0) joint_turn_update(bike->rider, &bike->rider_turn, 0, PAL_ACCEL(0.08f), PAL_ACCEL(0.5f));
    if (!fast_dec_word_timer(&bike->knock_frames)) {
        FastVecScale(delta.f, bike->knock_direction, (float)bike->knock_frames * 0.030303031f);
        FastVecAdd((float *)bike->velocity, bike->velocity, delta.f);
        bike->can_crash = 1;
    }
    if (bike->land_frames >= 7) {
        bike->velocity[2] = bike->gravity[2] + PAL_ACCEL(0.0033333334f);
    } else if (height > 0.3f) {
        float extra;
        if (((int)g_linked_level_number_c == 0x28 || g_current_map_index == LEVEL_BARLOW) && bike->in_air != 0 && bike->course_path == -1 && bike->course_point >= 476) {
            blend = bike->boost_speed * 8.333333f;
            if (blend > 1.0f) blend = 1.0f;
            else if (blend < 0.0f) blend = 0.0f;
            extra = blend * 3.0f + 1.5f;
        } else {
            extra = 0.0f;
        }
        blend = ((height - 0.2f) + 0.1f) * 3.3333333f;
        if (blend > 1.0f) blend = 1.0f;
        if (blend < 0.0f) blend = 0.0f;
        bike->velocity[2] = bike->gravity[2] - (extra + 12.0f) * blend * PAL_ACCEL(PER_SEC_SQ(1));
    } else {
        blend = ((0.2f - height) + 0.1f) * 5.0f;
        if (blend > 1.0f) blend = 1.0f;
        if (blend < 0.0f) blend = 0.0f;
        blend *= 0.23f;
        bike->velocity[2] = bike->gravity[2] + blend * PAL_ACCEL(0.0033333334f);
    }
    if (height > 0.44f) {
        bike->in_air = 1;
        bike->air_frames = bike->air_frames + 1;
    } else {
        if (bike->in_air != 0 && *(s16 *)&bike->air_frames >= PAL_FRAMES(13) && bike->sink < 0.0f) {
            if (GetCollHitMaterial() == 0) {
                if (*(s16 *)&bike->air_frames >= PAL_FRAMES(46)) {
                    float ground_z = ground - 0.25f;
                    matrix[0].q = *(VecQuad *)object->position;
                    matrix[0].f[2] = ground_z;
                    part_spawn_impact_smoke_and_sparks(matrix, 10, 1, ground_z, bike->speed + bike->boost_speed);
                }
            } else {
                if (*(s16 *)&bike->air_frames >= 38) {
                    FastVecScale(hit.f, bike->gravity, 0.75f);
                    add_vectors(matrix[0].f, hit.f, object->position);
                    burst_velocity.q = *(VecQuad *)bike->gravity;
                    hit.f[2] = object->position[2];
                    burst_velocity.f[2] = PAL_SPEED(PER_SEC(1));
                    FastVecScale(burst_velocity.f, burst_velocity.f, 0.85f);
                    part_spawn_burst_l04_pal(&hit, &burst_velocity, 8, 1);
                }
                if (bike->ramp_phase == 0 && GetCollHitMaterial() != 5) {
                    float sink;
                    if (bike->sink > -0.05f) bike->sink = -0.05f;
                    sink = bike->sink;
                    blend = 1.0f - (sink + 0.35f) * 2.857143f;
                    if (blend > 1.0f) blend = 1.0f;
                    if (blend < 0.0f) blend = 0.0f;
                    bike->land_frames = PAL_FRAMES((int)(blend * 5.0f) + 15);
                    if (blend < 0.5f) blend = 0.5f;
                    bike->ramp_phase = 1;
                    bike->land_tilt = blend * 0.06f;
                    bike->gravity[2] = sink * -0.3f;
                }
            }
        }
        bike->in_air = 0;
        bike->air_frames = 0;
    }
    {
        blend = object->rot[0];
        if (bike->ramp_phase != 0) {
            object->rot[1] = object->rot[1] + bike->land_tilt;
            fast_dec_word_timer(&bike->land_frames);
            if (bike->land_frames == 0) bike->ramp_phase = 0;
        } else if (bike->in_air == 0) {
            vec_scale_to_length(up_target.f, g_collision_hit_l04.normal.f, 1.0f);
            mat_aim_with_spring(object->rot_rows, object->rot, &bike->up_velocity, &up_target, 0.03f, 0.3f, 0.0f);
        } else {
            vec_build_spherical_offset(up_target.f, 1.0f, FastAddRotations(object->rot[2], PI), DEG(50));
            mat_aim_with_spring(object->rot_rows, object->rot, &bike->up_velocity, &up_target, 0.03f, 0.3f, 0.0f);
        }
        object->rot[0] = blend;
    }
    {
        float wobble;
        bike->wobble_phase = FastAddRotations(bike->wobble_phase, 0.15f);
        wobble = FastCos(bike->wobble_phase) * 0.004f;
        object->rot[1] = object->rot[1] + FastSin(bike->wobble_phase) * 0.004f;
        object->rot[0] = object->rot[0] + wobble;
    }
    vec_copy(bike->gravity, bike->velocity);
    bike->sink = bike->gravity[2];
    crash_result = resolve_vehicle_movement_collisions_pal(object, object->position, bike->velocity, bike->gravity, &hit, &crash_velocity, &up_target, &bike->ground_hit, 0, &flag,
                               speed, limit, bike->goal_speed, bike->height, bike->radius);
    if (crash_result != 0 && bike->near_hero != 0) FastVecScale((float *)bike->velocity, bike->velocity, 0.85f);
    if (flag != 0)
        bike->crash_count = bike->crash_count + 1;
    else
        bike->crash_count = 0;
    if (object->position[2] < bike->bounce_z || racer_is_in_jump_window(bike->course_path, bike->course_point, object->position[2])) crash_result = 2;
    if (moby_get_hit(object, -1, 0)) {
        crash_result = 2;
        crash_velocity.q = *(VecQuad *)bike->velocity;
    }
    object->hit_slot = MOBY_NO_HIT;
    if (bike->crash_count >= 2 && bike->fight_frames > 0 && bike->knock_frames > 0 && bike->ram_count >= 4) crash_result = 2;
    if ((u32)(((u8 *)bike->target)[0xBC] - 5) < 2) {
        FastVecSub(delta.f, object->position, start.f);
        delta.i[2] = 0;
        if (FastVecDot(&delta, &delta) < 0.01f) {
            if (++bike->wall_frames >= PAL_FRAMES(26)) crash_result = 2;
        } else {
            bike->wall_frames = 0;
        }
    }
    /* Result 1 is a bump: turn toward the hit point and play the matching reaction. Result 2 is
       a crash: the bike breaks into debris and explodes. */
    switch (crash_result) {
    case 1: {
        float hit_angle = FastAddRotations(fast_arc_tan(hit.f[0] - object->position[0], hit.f[1] - object->position[1]), PI);
        math_approach_with_velocity(&object->rot[2], hit_angle, &bike->turn_speed, PAL_ACCEL(0.011f), PAL_ACCEL(0.3f), 6.0f, 0);
        if ((u8 *)bike->rider != 0) {
            int dir;
            hit_angle = fast_subtract_rotations(object->rot[2], fast_arc_tan(hit.f[0] - object->position[0], hit.f[1] - object->position[1]));
            if (hit_angle > DEG(30) && hit_angle < DEG(150)) dir = 2;
            else if (hit_angle < -DEG(30) && hit_angle > -DEG(150)) dir = 1;
            else if (math_fabs(hit_angle) < DEG(30)) dir = 4;
            else dir = 3;
            if (bike->was_bumped != 0 && bike->hit_side == dir) {
                bike->was_bumped = 25;
            } else {
                bike->was_bumped = 25;
                bike->hit_side = dir;
                anim_start_blended_pal(bike->rider, dir, 3, 2);
            }
        }
        if (hit.f[2] > 0.0f) {
            hit.f[2] = object->position[2] + 0.05f;
            part_spawn_burst_l04_pal(&hit, bike->velocity, 4, 0);
        }
        break;
    }
    case 2: {
        FastVecAdd(matrix[0].f, object->position, bike->velocity);
        object->state_time = 0;
        object->state = 3;
        bike->near_hero = 0;
        if (bike->fight_frames > 0) hoverbike_select_route_point(object, bike, 1);
        object->flags &= ~MOBY_IS_TARGET;
        object->collision = 0;
        FastVecScale(crash_velocity.f, crash_velocity.f, math_random_float_range(0.7f, 1.0f));
        vec_build_spherical_offset(matrix[1].f, PAL_SPEED(PER_SEC(5)), math_random_angle(), math_random_float_range(DEG(45), DEG(90)));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn_pal(object, 0xB3D, matrix, object->rot, 0, 0, 0.0f, &matrix[1], &g_zero_vector_l04, 0.1f, &g_zero_vector_l04);
        vec_build_spherical_offset(matrix[1].f, PAL_SPEED(PER_SEC(5)), math_random_angle(), math_random_float_range(DEG(45), DEG(90)));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn_pal(object, 0xB3E, matrix, object->rot, 0, 0, 0.0f, &matrix[1], &g_zero_vector_l04, 0.1f, &g_zero_vector_l04);
        vec_build_spherical_offset(matrix[1].f, PAL_SPEED(PER_SEC(5)), math_random_angle(), math_random_float_range(DEG(45), DEG(90)));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn_pal(object, 0xB3F, matrix, object->rot, 0, 0, 0.0f, &matrix[1], &g_zero_vector_l04, 0.0f, &g_zero_vector_l04);
        vec_build_spherical_offset(matrix[1].f, PAL_SPEED(PER_SEC(5)), math_random_angle(), math_random_float_range(DEG(45), DEG(90)));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn_pal(object, 0xB40, matrix, object->rot, 0, 0, 0.0f, &matrix[1], &g_zero_vector_l04, 0.1f, &g_zero_vector_l04);
        vec_build_spherical_offset(matrix[1].f, PAL_SPEED(PER_SEC(5)), math_random_angle(), math_random_float_range(DEG(45), DEG(90)));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn_pal(object, 0xB40, matrix, object->rot, 0, 0, 0.0f, &matrix[1], &g_zero_vector_l04, 0.1f, &g_zero_vector_l04);
        object->flags = (object->flags | 0x41) & 0xFBFF;
        SpawnExplosion_pal(matrix, 0, 4, 4, 4, 8, 4, 0, 0.42f, 20.0f, 1, 0, 0, 0);
        if ((u8 *)bike->rider != 0) bike->rider->flags |= 0x41;
        break;
    }
    }
}

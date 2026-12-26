#include "common.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern char ref_L04_00400EE0_00[];
extern int g_current_map_index __attribute__((sda));
extern int g_race_time_ticks __attribute__((sda));
extern u8 g_unlocked_item_flags[] __attribute__((sda));
extern float g_scratch_direction_quad[];
extern char g_effect_default_params[] __attribute__((sda));
extern float coll_probe_ground_height_below(char *, int, float);
extern int GetCollHitMaterial(void);
extern void set_identity_matrix(float *);
extern void matrix_from_basis_rows(void *dst, void *src);
extern void FastVecSub(float *out, float *a, float *b);
extern void transform_vector(float *out, float *a, float *m);
extern float math_fabs(float);
extern float fast_arc_tan(float, float);
extern float fast_subtract_rotations(float, float);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern void FastVecScale(float *out, float *in, float scale);
extern void FastVecAdd(float *out, float *a, float *b);
extern void add_vectors(float *out, float *a, float *b);
extern float FastVecDot(void *, void *);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);
extern void matrix_mul_vec3(float *out, float *in, void *m);
extern float FastVecLength(float *);
extern float math_approach_with_velocity(float *position, float target, float *velocity,
                           float acceleration, float damping, float limit, int direction);
extern void hoverbike_select_route_point(u8 *, u8 *, int);
extern float ApproachValue(float *value, float target, float step);
extern void part_spawn_impact_smoke_and_sparks(Vec4 *, int, int, float, float);
extern float IntToFloat(int);
extern int vec_apply_scaled_value(u8 *, float);
extern float math_lerp_float(float, float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void vec_clamp_length(float *p, float threshold);
extern void moby_update_eased_node(void *a0, void *a1, int a2, float f12, float f13);
extern int fast_dec_word_timer(void *);
extern void part_l04_spawn_burst(Vec4 *, void *, int, int);
extern void vec_scale_to_length(float *, float *, float);
extern void mat_aim_with_spring(void *a0, void *a1, void *a2, void *a3, float f1, float f2, float f3);
extern float FastAddRotations(float, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern int ResolveVehicleMovementCollisions(u8 *, u8 *, u8 *, u8 *, Vec4 *, Vec4 *, Vec4 *, u8 *, int, int *,
                             float, float, float, float, float);
extern int racer_is_in_jump_window(int a0, int a1, float f12);
extern void *moby_get_hit(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern u8 *debris_spawn(u8 *, int, Vec4 *, u8 *, int, int, float, Vec4 *, char *, float, char *);
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
/* Struct views for the rider lookup: retail schedules these loads as struct-field accesses
 * (no alias with the stack slot of `flag`), unlike plain pointer casts. */
typedef struct { u8 pad[0x68]; u8 *rider; } TrackTarget;

/* Hoverbike race movement (Barlow and Joba): follows the track target or steers freely, sets
 * speed, hover height and landing, applies the collision result and, on a crash (result 2),
 * spawns debris and an explosion.  ref_L04_00400EE0_00 is the link-time level number (4 or 11).
 * object+0x10, bike+0xD0 and bike+0xE0 are written as expressions: retail keeps them in
 * gcse's PRE registers, not in source variables. */
/* Moves a racing hoverbike each frame: it follows the track or steers freely, hovers above the ground, and crashes into debris and an explosion when hit. */
void hoverbike_update_racing_movement(Moby *object, EnemyHoverbikeVars *bike)
{
    Vec4 hit, burst_velocity, up_target, start, crash_velocity, delta;
    Vec4 matrix[4];
    Vec4 target_pos, local_offset, local_delta;
    int flag;
    float ground, height, limit, speed, rate, side, blend;
    u8 *rider;
    int crash_result;

    hit.q = 0;
    hit.f[3] = -1.0f;
    start.q = *(VecQuad *)object->position;
    ground = coll_probe_ground_height_below(object->position, 0, 0.5f);
    limit = 0.0f;
    speed = limit;
    flag = 0;
    height = object->position[2] - ground;
    rider = ((TrackTarget *)bike->target)->rider;
    if (GetCollHitMaterial() == 7 && bike->in_air == 0)
        bike->near_hero = 1;
    else
        bike->near_hero = 0;
    if (bike->route_frames > 0) {
        float cap;
        set_identity_matrix(matrix[0].f);
        matrix_from_basis_rows(matrix, bike->target->rot_rows);
        FastVecSub(delta.f, object->position, (float *)(bike->target->position));
        transform_vector(local_delta.f, delta.f, matrix[0].f);
        side = math_fabs(local_delta.f[0]);
        if (bike->boost_mode == 0 && bike->boost >= 1.0f && side < 1.5f && math_fabs(local_delta.f[1]) >= 1.0f) {
            bike->boost_mode = 1;
            bike->boost_target = 0.05f;
            bike->rate_scale = 2.0f;
            if (local_delta.f[1] > 0.0f) bike->target_roll = 0.3490659f;
            else bike->target_roll = -0.3490659f;
        }
        bike->child_turn.goal[0] = 0.0f;
        if (bike->boost_mode == 1 && *(s16 *)(rider + 0x274) == 0) {
            bike->child_turn.goal[0] = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), object->rot[2]) * 0.9f;
            if (bike->child_turn.goal[0] > 1.5707964f) bike->child_turn.goal[0] = 1.5707964f;
            if (bike->child_turn.goal[0] < -1.5707964f) bike->child_turn.goal[0] = -1.5707964f;
            if (bike->knock_frames > 0) bike->child_turn.goal[0] = bike->child_turn.goal[0] * 0.45f;
            math_step_value_toward_target((float *)&bike->boost, (float *)(&bike->boost_velocity), bike->boost_target, 0.0025f, 0.0025f, 0.200000018f);
            if (bike->boost_target == 1.0f && bike->boost >= 1.0f) {
                bike->boost_target = 1.0f;
                bike->boost_mode = 0;
            }
        } else {
            math_step_value_toward_target((float *)&bike->boost, (float *)(&bike->boost_velocity), bike->boost_target, 0.000277777785f, 0.000277777785f, 0.13333334f);
        }
        if (local_delta.f[1] > 0.0f)
            FastVecScale(delta.f, (float *)(bike->target->rot_rows[1]), bike->boost);
        else
            FastVecScale(delta.f, (float *)(bike->target->rot_rows[1]), -bike->boost);
        FastVecAdd(target_pos.f, (float *)(bike->target->position), delta.f);
        FastVecScale(delta.f, (float *)(rider + 0x290), 5.0f);
        FastVecAdd(target_pos.f, target_pos.f, delta.f);
        set_identity_matrix(matrix[0].f);
        matrix_from_basis_rows(matrix, object->rot_rows);
        FastVecSub(delta.f, target_pos.f, object->position);
        transform_vector(local_offset.f, delta.f, matrix[0].f);
        rate = math_fabs(local_delta.f[0]) * 0.8f;
        if (rate > 1.0f) rate = 1.0f;
        if (rate < 0.0f) rate = 0.0f;
        *(float *)(rider + 0x63C) = (1.0f - rate) * 1.75f;
        if (*(float *)(rider + 0x63C) < 1.0f) *(float *)(rider + 0x63C) = 1.0f;
        rate = (0.1f - local_delta.f[0]) * 12.5f;
        bike->cap = *(float *)(rider + 0x30C) + *(float *)(rider + 0x27C);
        if (rate > 0.0f) {
            if (rate < 1.0f) rate = 0.0f;
            else if (rate > 4.0f) rate = 4.0f;
        } else if (rate > -1.0f) {
            rate = 0.0f;
        } else if (rate < -4.0f) {
            rate = -4.0f;
        }
        blend = bike->cap * (rate * 0.03f);
        bike->cap = bike->cap + blend;
        if (math_fabs(bike->steer) > 1.04719758f || *(int *)(rider + 0x3A4) > 0 ||
            FastVecDot(&local_delta, &local_delta) > 121.0f || bike->cap < 0.100000009f) {
            bike->route_frames = 0;
            bike->boost_mode = 5;
        }
        if (bike->extra_speed > 0.0f) {
            cap = bike->speed_2D4 * 0.0166666675f;
            if (cap < bike->cap) bike->cap = cap;
        }
        math_spring_float_to_goal((float *)&bike->speed_138, (float *)(&bike->speed_velocity), bike->cap, 0.027f, 0.2f, 0.00555555569f);
        if (local_offset.f[0] < 5.0f) local_offset.f[0] = 5.0f;
        matrix_mul_vec3(delta.f, local_offset.f, object->rot_rows);
        FastVecScale((float *)bike->velocity, delta.f, bike->speed_138 / FastVecLength(delta.f));
        bike->velocity[2] = bike->gravity[2];
        math_approach_with_velocity(&object->rot[2], bike->target->rot[2], (float *)&bike->turn_speed, 0.03f, 0.3f, 0.0727220625f, 0);
        if (--bike->route_frames <= 0) hoverbike_select_route_point(object, bike, 0);
    } else {
        int idle = 1;
        bike->child_turn.goal[0] = 0.0f;
        bike->child_turn.goal[1] = 0;
        bike->child_turn.goal[2] = 0;
        *(s32 *)&bike->target_roll = 0;
        if (bike->ground_hit != 0 && bike->in_air == 0) {
            ApproachValue((float *)&bike->speed_138, 0.0500000045f, 0.00305555575f);
            idle = 0;
        } else if (GetCollHitMaterial() == 0 && bike->in_air == 0) {
            float ground_z;
            if (bike->speed_138 > 0.191666678f) {
                ApproachValue((float *)&bike->speed_138, 0.191666678f, 0.00319444458f);
                idle = 0;
            }
            bike->skid_frames = 0;
            ground_z = ground - 0.25f;
            matrix[0].q = *(VecQuad *)object->position;
            matrix[0].f[2] = ground_z;
            part_spawn_impact_smoke_and_sparks(matrix, 2, 0, ground_z, bike->speed_138 + bike->effect_speed);
        }
        if (idle) {
            if (g_race_time_ticks < 240 && bike->start_boost >= 11)
                rate = 0.0162000004f;
            else
                rate = (float)(bike->difficulty / 10) * 0.05f + 0.027f;
            math_spring_float_to_goal((float *)&bike->speed_138, (float *)(&bike->speed_velocity), bike->cap,
                          bike->near_hero != 0 ? rate * 0.5f : rate, 0.2f,
                          bike->near_hero != 0 ? 0.00277777785f : 0.00555555569f);
        }
        if (((u8 *)bike->target)[0x20] == 2 && (u32)(((u8 *)bike->target)[0xBC] - 3) < 2) {
            bike->speed_138 = 0.0f;
            speed = bike->speed_138;
        } else {
            float damping, heading, factor;
            speed = bike->speed_138 + bike->effect_speed;
            if (bike->boost_mode == 5 && bike->speed_138 >= 0.33225f) bike->boost_mode = 0;
            if (bike->boost_mode == 4 && bike->can_boost == 0) bike->boost_mode = 0;
            side = 1.0f;
            damping = 0.03f;
            limit = 0.0f;
            heading = fast_arc_tan(bike->route_target[0] - object->position[0], bike->route_target[1] - object->position[1]);
            blend = bike->speed_138 * 2.70880365f;
            if (blend > side) blend = side;
            if (vec_apply_scaled_value(object, IntToFloat(object->draw_dist)) < 0) blend = limit;
            limit = math_lerp_float(0.0727220625f, 0.034906592f, blend);
            factor = (side - blend) + side;
            if (factor > 1.9f) factor = 1.9f;
            if (bike->near_hero != 0) {
                limit = limit * 1.25f;
                factor = 2.75f;
            }
            damping = factor * damping;
            if (limit < 2.9088826e-05f) limit = 2.9088826e-05f;
            math_approach_with_velocity(&object->rot[2], heading, (float *)&bike->turn_speed, damping, 0.3f, limit, 0);
        }
        if (*(u8 **)(rider + 0x730) == object) speed = *(float *)(rider + 0x30C) + *(float *)(rider + 0x27C);
        if (bike->extra_speed > 0.0f) {
            float cap = bike->speed_2D4 * 0.0166666675f;
            if (cap < speed) speed = cap;
        }
        blend = object->rot[2];
        delta.f[0] = FastCos(blend) * speed;
        delta.f[1] = FastSin(blend) * speed;
        delta.i[2] = 0;
        if (bike->near_hero != 0) {
            if (bike->knock_frames != 0 && bike->can_crash != 0) {
                FastVecScale(delta.f, (float *)bike->knock_direction, (float)bike->knock_frames * 0.025f);
                FastVecSub((float *)bike->velocity, (float *)bike->velocity, delta.f);
                bike->can_crash = 0;
            }
            FastVecScale(delta.f, delta.f, 0.025f);
            FastVecAdd((float *)bike->velocity, (float *)bike->velocity, delta.f);
            vec_clamp_length((float *)bike->velocity, speed);
        } else {
            *(VecQuad *)bike->velocity = (VecQuad)delta.q;
        }
    }
    if (g_unlocked_item_flags[7] != 0) bike->child_turn.scale = 2.5f;
    else bike->child_turn.scale = 1.0f;
    if ((u8 *)bike->child != 0) moby_update_eased_node((u8 *)bike->child, &bike->child_turn, 0, 0.08f, 0.5f);
    if (!fast_dec_word_timer(&bike->knock_frames)) {
        FastVecScale(delta.f, (float *)bike->knock_direction, (float)bike->knock_frames * 0.025f);
        FastVecAdd((float *)bike->velocity, (float *)bike->velocity, delta.f);
        bike->can_crash = 1;
    }
    if (bike->land_frames >= 8) {
        bike->velocity[2] = bike->gravity[2] + 0.00333333341f;
    } else if (height > 0.3f) {
        float extra;
        if (((int)ref_L04_00400EE0_00 == 0x28 || g_current_map_index == 4) && bike->in_air != 0 && bike->anim_id == -1 && bike->anim_frame >= 476) {
            blend = bike->effect_speed * 9.99999905f;
            if (blend > 1.0f) blend = 1.0f;
            else if (blend < 0.0f) blend = 0.0f;
            extra = blend * 3.0f + 1.5f;
        } else {
            extra = 0.0f;
        }
        blend = ((height - 0.2f) + 0.1f) * 3.33333325f;
        if (blend > 1.0f) blend = 1.0f;
        if (blend < 0.0f) blend = 0.0f;
        bike->velocity[2] = bike->gravity[2] - (extra + 12.0f) * blend * 0.000277777785f;
    } else {
        blend = ((0.2f - height) + 0.1f) * 5.0f;
        if (blend > 1.0f) blend = 1.0f;
        if (blend < 0.0f) blend = 0.0f;
        blend *= 0.23f;
        bike->velocity[2] = bike->gravity[2] + blend * 0.00333333341f;
    }
    if (height > 0.44f) {
        bike->in_air = 1;
        bike->air_frames = bike->air_frames + 1;
    } else {
        if (bike->in_air != 0 && *(s16 *)&bike->air_frames >= 13 && bike->sink < 0.0f) {
            if (GetCollHitMaterial() == 0) {
                if (*(s16 *)&bike->air_frames >= 46) {
                    float ground_z = ground - 0.25f;
                    matrix[0].q = *(VecQuad *)object->position;
                    matrix[0].f[2] = ground_z;
                    part_spawn_impact_smoke_and_sparks(matrix, 10, 1, ground_z, bike->speed_138 + bike->effect_speed);
                }
            } else {
                if (*(s16 *)&bike->air_frames >= 46) {
                    FastVecScale(hit.f, (float *)bike->gravity, 0.5f);
                    add_vectors(matrix[0].f, hit.f, object->position);
                    burst_velocity.q = *(VecQuad *)bike->gravity;
                    hit.f[2] = object->position[2];
                    burst_velocity.f[2] = 0.0166666675f;
                    FastVecScale(burst_velocity.f, burst_velocity.f, 0.85f);
                    part_l04_spawn_burst(&hit, &burst_velocity, 8, 1);
                }
                if (bike->ramp_phase == 0 && GetCollHitMaterial() != 5) {
                    float sink;
                    if (bike->sink > -0.05f) bike->sink = -0.05f;
                    sink = bike->sink;
                    blend = 1.0f - (sink + 0.35f) * 2.85714293f;
                    if (blend > 1.0f) blend = 1.0f;
                    if (blend < 0.0f) blend = 0.0f;
                    bike->land_frames = (int)(blend * 5.0f) + 15;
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
            vec_scale_to_length(up_target.f, g_scratch_direction_quad, 1.0f);
            mat_aim_with_spring(object->rot_rows, object->rot, &bike->up_velocity, &up_target, 0.03f, 0.3f, 0.0f);
        } else {
            vec_build_spherical_offset(up_target.f, 1.0f, FastAddRotations(object->rot[2], 3.14159274f), 0.87266469f);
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
    *(VecQuad *)bike->gravity = *(VecQuad *)bike->velocity;
    bike->sink = bike->gravity[2];
    crash_result = ResolveVehicleMovementCollisions(object, object->position, bike->velocity, bike->gravity, &hit, &crash_velocity, &up_target, &bike->ground_hit, 0, &flag,
                               speed, limit, bike->cap, bike->height, bike->radius);
    if (crash_result != 0 && bike->near_hero != 0) FastVecScale((float *)bike->velocity, (float *)bike->velocity, 0.85f);
    if (flag != 0)
        bike->crash_count = bike->crash_count + 1;
    else
        bike->crash_count = 0;
    if (object->position[2] < bike->bounce_z || racer_is_in_jump_window(bike->anim_id, bike->anim_frame, object->position[2])) crash_result = 2;
    if (moby_get_hit(object, -1, 0)) {
        crash_result = 2;
        crash_velocity.q = *(VecQuad *)bike->velocity;
    }
    object->hit_slot = MOBY_NO_HIT;
    if (bike->crash_count >= 2 && bike->route_frames > 0 && bike->knock_frames > 0 && bike->spin_frames >= 4) crash_result = 2;
    if ((u32)(((u8 *)bike->target)[0xBC] - 5) < 2) {
        FastVecSub(delta.f, object->position, start.f);
        delta.i[2] = 0;
        if (FastVecDot(&delta, &delta) < 0.01f) {
            if (++bike->wall_frames >= 26) crash_result = 2;
        } else {
            bike->wall_frames = 0;
        }
    }
    /* Result 1 is a bump: turn toward the hit point and play the matching reaction. Result 2 is
       a crash: the bike breaks into debris and explodes. */
    switch (crash_result) {
    case 1: {
        float hit_angle = FastAddRotations(fast_arc_tan(hit.f[0] - object->position[0], hit.f[1] - object->position[1]), 3.14159274f);
        math_approach_with_velocity(&object->rot[2], hit_angle, (float *)&bike->turn_speed, 0.011f, 0.3f, 6.0f, 0);
        if ((u8 *)bike->child != 0) {
            int hit_side;
            hit_angle = fast_subtract_rotations(object->rot[2], fast_arc_tan(hit.f[0] - object->position[0], hit.f[1] - object->position[1]));
            if (hit_angle > 0.52359885f && hit_angle < 2.61799407f) hit_side = 2;
            else if (hit_angle < -0.52359885f && hit_angle > -2.61799407f) hit_side = 1;
            else if (math_fabs(hit_angle) < 0.52359885f) hit_side = 4;
            else hit_side = 3;
            if (bike->was_bumped != 0 && bike->hit_side == hit_side) {
                bike->was_bumped = 30;
            } else {
                bike->was_bumped = 30;
                bike->hit_side = hit_side;
                anim_start_blended((u8 *)bike->child, hit_side, 3, 3);
            }
        }
        if (hit.f[2] > 0.0f) {
            hit.f[2] = object->position[2] + 0.05f;
            part_l04_spawn_burst(&hit, bike->velocity, 4, 0);
        }
        break;
    }
    case 2: {
        FastVecAdd(matrix[0].f, object->position, (float *)bike->velocity);
        object->state_time = 0;
        object->state = 3;
        bike->near_hero = 0;
        if (bike->route_frames > 0) hoverbike_select_route_point(object, bike, 1);
        object->flags &= ~MOBY_IS_TARGET;
        object->collision = 0;
        FastVecScale(crash_velocity.f, crash_velocity.f, math_random_float_range(0.7f, 1.0f));
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB3D, matrix, object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.1f, g_effect_default_params);
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB3E, matrix, object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.1f, g_effect_default_params);
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB3F, matrix, object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.0f, g_effect_default_params);
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB40, matrix, object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.1f, g_effect_default_params);
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB40, matrix, object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.1f, g_effect_default_params);
        object->flags = (object->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xFBFF;
        SpawnExplosion(matrix, 0, 4, 4, 4, 8, 4, 0, 0.42f, 20.0f, 1, 0, 0, 0);
        if ((u8 *)bike->child != 0) bike->child->flags |= 0x41;
        break;
    }
    }
}

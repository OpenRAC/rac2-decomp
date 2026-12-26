#include "common.h"
#include "structs/moby.h"
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; int i[4]; } Vec;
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
extern void part_spawn_impact_smoke_and_sparks(Vec *, int, int, float, float);
extern float IntToFloat(int);
extern int vec_apply_scaled_value(u8 *, float);
extern float math_lerp_float(float, float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void vec_clamp_length(float *p, float threshold);
extern void moby_update_eased_node(void *a0, void *a1, int a2, float f12, float f13);
extern int fast_dec_word_timer(void *);
extern void part_l04_spawn_burst(Vec *, void *, int, int);
extern void vec_scale_to_length(float *, float *, float);
extern void mat_aim_with_spring(void *a0, void *a1, void *a2, void *a3, float f1, float f2, float f3);
extern float FastAddRotations(float, float);
extern void vec_build_spherical_offset(float *, float, float, float);
extern int ResolveVehicleMovementCollisions(u8 *, u8 *, u8 *, u8 *, Vec *, Vec *, Vec *, u8 *, int, int *,
                             float, float, float, float, float);
extern int racer_is_in_jump_window(int a0, int a1, float f12);
extern void *moby_get_hit(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern float math_random_float_range(float, float);
extern float math_random_angle(void);
extern u8 *debris_spawn(u8 *, int, Vec *, u8 *, int, int, float, Vec *, char *, float, char *);
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
/* Struct views for the rider lookup: retail schedules these loads as struct-field accesses
 * (no alias with the stack slot of `flag`), unlike plain pointer casts. */
typedef struct { u8 pad[0x68]; u8 *rider; } TrackTarget;
typedef struct { u8 pad[0x164]; TrackTarget *target; } BikeTarget;

/* Hoverbike race movement (Barlow and Joba): follows the track target or steers freely, sets
 * speed, hover height and landing, applies the collision result and, on a crash (result 2),
 * spawns debris and an explosion.  ref_L04_00400EE0_00 is the link-time level number (4 or 11).
 * object+0x10, bike+0xD0 and bike+0xE0 are written as expressions: retail keeps them in
 * gcse's PRE registers, not in source variables. */
/* Moves a racing hoverbike each frame: it follows the track or steers freely, hovers above the ground, and crashes into debris and an explosion when hit. */
void hoverbike_update_racing_movement(Moby *object, u8 *bike)
{
    Vec hit, burst_velocity, up_target, start, crash_velocity, delta;
    Vec matrix[4];
    Vec target_pos, local_offset, local_delta;
    int flag;
    float ground, height, limit, speed, rate, side, blend;
    u8 *rider;
    int crash_result;

    hit.q = 0;
    hit.f[3] = -1.0f;
    start.q = *(Quad *)object->position;
    ground = coll_probe_ground_height_below(object->position, 0, 0.5f);
    limit = 0.0f;
    speed = limit;
    flag = 0;
    height = object->position[2] - ground;
    rider = ((BikeTarget *)bike)->target->rider;
    if (GetCollHitMaterial() == 7 && bike[0xA5] == 0)
        *(s32 *)(bike + 0x244) = 1;
    else
        *(s32 *)(bike + 0x244) = 0;
    if (*(s32 *)(bike + 0x1C0) > 0) {
        float cap;
        set_identity_matrix(matrix[0].f);
        matrix_from_basis_rows(matrix, *(u8 **)(bike + 0x164) + 0xC0);
        FastVecSub(delta.f, object->position, (float *)(*(u8 **)(bike + 0x164) + 0x10));
        transform_vector(local_delta.f, delta.f, matrix[0].f);
        side = math_fabs(local_delta.f[0]);
        if (*(s32 *)(bike + 0x1F0) == 0 && *(float *)(bike + 0x1E4) >= 1.0f && side < 1.5f && math_fabs(local_delta.f[1]) >= 1.0f) {
            *(s32 *)(bike + 0x1F0) = 1;
            *(float *)(bike + 0x1E8) = 0.05f;
            *(float *)(bike + 0x1F8) = 2.0f;
            if (local_delta.f[1] > 0.0f) *(float *)(bike + 0x1F4) = 0.3490659f;
            else *(float *)(bike + 0x1F4) = -0.3490659f;
        }
        *(float *)(bike + 0x2B0) = 0.0f;
        if (*(s32 *)(bike + 0x1F0) == 1 && *(s16 *)(rider + 0x274) == 0) {
            *(float *)(bike + 0x2B0) = fast_subtract_rotations(fast_arc_tan(delta.f[0], delta.f[1]), object->rot[2]) * 0.9f;
            if (*(float *)(bike + 0x2B0) > 1.5707964f) *(float *)(bike + 0x2B0) = 1.5707964f;
            if (*(float *)(bike + 0x2B0) < -1.5707964f) *(float *)(bike + 0x2B0) = -1.5707964f;
            if (*(s32 *)(bike + 0x178) > 0) *(float *)(bike + 0x2B0) = *(float *)(bike + 0x2B0) * 0.45f;
            math_step_value_toward_target((float *)(bike + 0x1E4), (float *)(bike + 0x1EC), *(float *)(bike + 0x1E8), 0.0025f, 0.0025f, 0.200000018f);
            if (*(float *)(bike + 0x1E8) == 1.0f && *(float *)(bike + 0x1E4) >= 1.0f) {
                *(float *)(bike + 0x1E8) = 1.0f;
                *(s32 *)(bike + 0x1F0) = 0;
            }
        } else {
            math_step_value_toward_target((float *)(bike + 0x1E4), (float *)(bike + 0x1EC), *(float *)(bike + 0x1E8), 0.000277777785f, 0.000277777785f, 0.13333334f);
        }
        if (local_delta.f[1] > 0.0f)
            FastVecScale(delta.f, (float *)(*(u8 **)(bike + 0x164) + 0xD0), *(float *)(bike + 0x1E4));
        else
            FastVecScale(delta.f, (float *)(*(u8 **)(bike + 0x164) + 0xD0), -*(float *)(bike + 0x1E4));
        FastVecAdd(target_pos.f, (float *)(*(u8 **)(bike + 0x164) + 0x10), delta.f);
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
        *(float *)(bike + 0x134) = *(float *)(rider + 0x30C) + *(float *)(rider + 0x27C);
        if (rate > 0.0f) {
            if (rate < 1.0f) rate = 0.0f;
            else if (rate > 4.0f) rate = 4.0f;
        } else if (rate > -1.0f) {
            rate = 0.0f;
        } else if (rate < -4.0f) {
            rate = -4.0f;
        }
        blend = *(float *)(bike + 0x134) * (rate * 0.03f);
        *(float *)(bike + 0x134) = *(float *)(bike + 0x134) + blend;
        if (math_fabs(*(float *)(bike + 0x1D4)) > 1.04719758f || *(int *)(rider + 0x3A4) > 0 ||
            FastVecDot(&local_delta, &local_delta) > 121.0f || *(float *)(bike + 0x134) < 0.100000009f) {
            *(s32 *)(bike + 0x1C0) = 0;
            *(s32 *)(bike + 0x1F0) = 5;
        }
        if (*(float *)(bike + 0x2D0) > 0.0f) {
            cap = *(float *)(bike + 0x2D4) * 0.0166666675f;
            if (cap < *(float *)(bike + 0x134)) *(float *)(bike + 0x134) = cap;
        }
        math_spring_float_to_goal((float *)(bike + 0x138), (float *)(bike + 0x158), *(float *)(bike + 0x134), 0.027f, 0.2f, 0.00555555569f);
        if (local_offset.f[0] < 5.0f) local_offset.f[0] = 5.0f;
        matrix_mul_vec3(delta.f, local_offset.f, object->rot_rows);
        FastVecScale((float *)(bike + 0xD0), delta.f, *(float *)(bike + 0x138) / FastVecLength(delta.f));
        *(float *)(bike + 0xD8) = *(float *)(bike + 0xE8);
        math_approach_with_velocity(&object->rot[2], *(float *)(*(u8 **)(bike + 0x164) + 0xF8), (float *)(bike + 0x130), 0.03f, 0.3f, 0.0727220625f, 0);
        if (--*(s32 *)(bike + 0x1C0) <= 0) hoverbike_select_route_point(object, bike, 0);
    } else {
        int idle = 1;
        *(float *)(bike + 0x2B0) = 0.0f;
        *(s32 *)(bike + 0x2B4) = 0;
        *(s32 *)(bike + 0x2B8) = 0;
        *(s32 *)(bike + 0x1F4) = 0;
        if (*(s32 *)(bike + 0x144) != 0 && bike[0xA5] == 0) {
            ApproachValue((float *)(bike + 0x138), 0.0500000045f, 0.00305555575f);
            idle = 0;
        } else if (GetCollHitMaterial() == 0 && bike[0xA5] == 0) {
            float ground_z;
            if (*(float *)(bike + 0x138) > 0.191666678f) {
                ApproachValue((float *)(bike + 0x138), 0.191666678f, 0.00319444458f);
                idle = 0;
            }
            *(s16 *)(bike + 0x140) = 0;
            ground_z = ground - 0.25f;
            matrix[0].q = *(Quad *)object->position;
            matrix[0].f[2] = ground_z;
            part_spawn_impact_smoke_and_sparks(&matrix[0], 2, 0, ground_z, *(float *)(bike + 0x138) + *(float *)(bike + 0x13C));
        }
        if (idle) {
            if (g_race_time_ticks < 240 && *(s32 *)(bike + 0x9C) >= 11)
                rate = 0.0162000004f;
            else
                rate = (float)(*(s32 *)(bike + 0x1A8) / 10) * 0.05f + 0.027f;
            math_spring_float_to_goal((float *)(bike + 0x138), (float *)(bike + 0x158), *(float *)(bike + 0x134),
                          *(s32 *)(bike + 0x244) != 0 ? rate * 0.5f : rate, 0.2f,
                          *(s32 *)(bike + 0x244) != 0 ? 0.00277777785f : 0.00555555569f);
        }
        if ((*(u8 **)(bike + 0x164))[0x20] == 2 && (u32)((*(u8 **)(bike + 0x164))[0xBC] - 3) < 2) {
            *(float *)(bike + 0x138) = 0.0f;
            speed = *(float *)(bike + 0x138);
        } else {
            float damping, heading, factor;
            speed = *(float *)(bike + 0x138) + *(float *)(bike + 0x13C);
            if (*(s32 *)(bike + 0x1F0) == 5 && *(float *)(bike + 0x138) >= 0.33225f) *(s32 *)(bike + 0x1F0) = 0;
            if (*(s32 *)(bike + 0x1F0) == 4 && *(s32 *)(bike + 0x168) == 0) *(s32 *)(bike + 0x1F0) = 0;
            side = 1.0f;
            damping = 0.03f;
            limit = 0.0f;
            heading = fast_arc_tan(*(float *)(bike + 0xF0) - object->position[0], *(float *)(bike + 0xF4) - object->position[1]);
            blend = *(float *)(bike + 0x138) * 2.70880365f;
            if (blend > side) blend = side;
            if (vec_apply_scaled_value(object, IntToFloat(object->draw_dist)) < 0) blend = limit;
            limit = math_lerp_float(0.0727220625f, 0.034906592f, blend);
            factor = (side - blend) + side;
            if (factor > 1.9f) factor = 1.9f;
            if (*(s32 *)(bike + 0x244) != 0) {
                limit = limit * 1.25f;
                factor = 2.75f;
            }
            damping = factor * damping;
            if (limit < 2.9088826e-05f) limit = 2.9088826e-05f;
            math_approach_with_velocity(&object->rot[2], heading, (float *)(bike + 0x130), damping, 0.3f, limit, 0);
        }
        if (*(u8 **)(rider + 0x730) == object) speed = *(float *)(rider + 0x30C) + *(float *)(rider + 0x27C);
        if (*(float *)(bike + 0x2D0) > 0.0f) {
            float cap = *(float *)(bike + 0x2D4) * 0.0166666675f;
            if (cap < speed) speed = cap;
        }
        blend = object->rot[2];
        delta.f[0] = FastCos(blend) * speed;
        delta.f[1] = FastSin(blend) * speed;
        delta.i[2] = 0;
        if (*(s32 *)(bike + 0x244) != 0) {
            if (*(s32 *)(bike + 0x178) != 0 && *(s32 *)(bike + 0x248) != 0) {
                FastVecScale(delta.f, (float *)(bike + 0x100), (float)*(s32 *)(bike + 0x178) * 0.025f);
                FastVecSub((float *)(bike + 0xD0), (float *)(bike + 0xD0), delta.f);
                *(s32 *)(bike + 0x248) = 0;
            }
            FastVecScale(delta.f, delta.f, 0.025f);
            FastVecAdd((float *)(bike + 0xD0), (float *)(bike + 0xD0), delta.f);
            vec_clamp_length((float *)(bike + 0xD0), speed);
        } else {
            *(Quad *)(bike + 0xD0) = delta.q;
        }
    }
    if (g_unlocked_item_flags[7] != 0) *(float *)(bike + 0x2C0) = 2.5f;
    else *(float *)(bike + 0x2C0) = 1.0f;
    if (*(u8 **)(bike + 0x8C) != 0) moby_update_eased_node(*(u8 **)(bike + 0x8C), bike + 0x250, 0, 0.08f, 0.5f);
    if (!fast_dec_word_timer(bike + 0x178)) {
        FastVecScale(delta.f, (float *)(bike + 0x100), (float)*(s32 *)(bike + 0x178) * 0.025f);
        FastVecAdd((float *)(bike + 0xD0), (float *)(bike + 0xD0), delta.f);
        *(s32 *)(bike + 0x248) = 1;
    }
    if (*(s32 *)(bike + 0x148) >= 8) {
        *(float *)(bike + 0xD8) = *(float *)(bike + 0xE8) + 0.00333333341f;
    } else if (height > 0.3f) {
        float extra;
        if (((int)ref_L04_00400EE0_00 == 0x28 || g_current_map_index == 4) && bike[0xA5] != 0 && *(s32 *)(bike + 0x120) == -1 && *(s32 *)(bike + 0x124) >= 476) {
            blend = *(float *)(bike + 0x13C) * 9.99999905f;
            if (blend > 1.0f) blend = 1.0f;
            else if (blend < 0.0f) blend = 0.0f;
            extra = blend * 3.0f + 1.5f;
        } else {
            extra = 0.0f;
        }
        blend = ((height - 0.2f) + 0.1f) * 3.33333325f;
        if (blend > 1.0f) blend = 1.0f;
        if (blend < 0.0f) blend = 0.0f;
        *(float *)(bike + 0xD8) = *(float *)(bike + 0xE8) - (extra + 12.0f) * blend * 0.000277777785f;
    } else {
        blend = ((0.2f - height) + 0.1f) * 5.0f;
        if (blend > 1.0f) blend = 1.0f;
        if (blend < 0.0f) blend = 0.0f;
        blend *= 0.23f;
        *(float *)(bike + 0xD8) = *(float *)(bike + 0xE8) + blend * 0.00333333341f;
    }
    if (height > 0.44f) {
        bike[0xA5] = 1;
        *(u16 *)(bike + 0xA6) = *(u16 *)(bike + 0xA6) + 1;
    } else {
        if (bike[0xA5] != 0 && *(s16 *)(bike + 0xA6) >= 13 && *(float *)(bike + 0x154) < 0.0f) {
            if (GetCollHitMaterial() == 0) {
                if (*(s16 *)(bike + 0xA6) >= 46) {
                    float ground_z = ground - 0.25f;
                    matrix[0].q = *(Quad *)object->position;
                    matrix[0].f[2] = ground_z;
                    part_spawn_impact_smoke_and_sparks(&matrix[0], 10, 1, ground_z, *(float *)(bike + 0x138) + *(float *)(bike + 0x13C));
                }
            } else {
                if (*(s16 *)(bike + 0xA6) >= 46) {
                    FastVecScale(hit.f, (float *)(bike + 0xE0), 0.5f);
                    add_vectors(matrix[0].f, hit.f, object->position);
                    burst_velocity.q = *(Quad *)(bike + 0xE0);
                    hit.f[2] = object->position[2];
                    burst_velocity.f[2] = 0.0166666675f;
                    FastVecScale(burst_velocity.f, burst_velocity.f, 0.85f);
                    part_l04_spawn_burst(&hit, &burst_velocity, 8, 1);
                }
                if (bike[0xA4] == 0 && GetCollHitMaterial() != 5) {
                    float sink;
                    if (*(float *)(bike + 0x154) > -0.05f) *(float *)(bike + 0x154) = -0.05f;
                    sink = *(float *)(bike + 0x154);
                    blend = 1.0f - (sink + 0.35f) * 2.85714293f;
                    if (blend > 1.0f) blend = 1.0f;
                    if (blend < 0.0f) blend = 0.0f;
                    *(s32 *)(bike + 0x148) = (int)(blend * 5.0f) + 15;
                    if (blend < 0.5f) blend = 0.5f;
                    bike[0xA4] = 1;
                    *(float *)(bike + 0x14C) = blend * 0.06f;
                    *(float *)(bike + 0xE8) = sink * -0.3f;
                }
            }
        }
        bike[0xA5] = 0;
        *(u16 *)(bike + 0xA6) = 0;
    }
    {
        blend = object->rot[0];
        if (bike[0xA4] != 0) {
            object->rot[1] = object->rot[1] + *(float *)(bike + 0x14C);
            fast_dec_word_timer(bike + 0x148);
            if (*(s32 *)(bike + 0x148) == 0) bike[0xA4] = 0;
        } else if (bike[0xA5] == 0) {
            vec_scale_to_length(up_target.f, g_scratch_direction_quad, 1.0f);
            mat_aim_with_spring(object->rot_rows, object->rot, bike + 0x12C, &up_target, 0.03f, 0.3f, 0.0f);
        } else {
            vec_build_spherical_offset(up_target.f, 1.0f, FastAddRotations(object->rot[2], 3.14159274f), 0.87266469f);
            mat_aim_with_spring(object->rot_rows, object->rot, bike + 0x12C, &up_target, 0.03f, 0.3f, 0.0f);
        }
        object->rot[0] = blend;
    }
    {
        float wobble;
        *(float *)(bike + 0x150) = FastAddRotations(*(float *)(bike + 0x150), 0.15f);
        wobble = FastCos(*(float *)(bike + 0x150)) * 0.004f;
        object->rot[1] = object->rot[1] + FastSin(*(float *)(bike + 0x150)) * 0.004f;
        object->rot[0] = object->rot[0] + wobble;
    }
    *(Quad *)(bike + 0xE0) = *(Quad *)(bike + 0xD0);
    *(float *)(bike + 0x154) = *(float *)(bike + 0xE8);
    crash_result = ResolveVehicleMovementCollisions(object, object->position, bike + 0xD0, bike + 0xE0, &hit, &crash_velocity, &up_target, bike + 0x144, 0, &flag,
                               speed, limit, *(float *)(bike + 0x134), *(float *)(bike + 0x94), *(float *)(bike + 0x90));
    if (crash_result != 0 && *(s32 *)(bike + 0x244) != 0) FastVecScale((float *)(bike + 0xD0), (float *)(bike + 0xD0), 0.85f);
    if (flag != 0)
        *(s32 *)(bike + 0x1AC) = *(s32 *)(bike + 0x1AC) + 1;
    else
        *(s32 *)(bike + 0x1AC) = 0;
    if (object->position[2] < *(float *)(bike + 0x98) || racer_is_in_jump_window(*(s32 *)(bike + 0x120), *(s32 *)(bike + 0x124), object->position[2])) crash_result = 2;
    if (moby_get_hit(object, -1, 0)) {
        crash_result = 2;
        crash_velocity.q = *(Quad *)(bike + 0xD0);
    }
    object->hit_slot = MOBY_NO_HIT;
    if (*(s32 *)(bike + 0x1AC) >= 2 && *(s32 *)(bike + 0x1C0) > 0 && *(s32 *)(bike + 0x178) > 0 && *(s32 *)(bike + 0x1BC) >= 4) crash_result = 2;
    if ((u32)((*(u8 **)(bike + 0x164))[0xBC] - 5) < 2) {
        FastVecSub(delta.f, object->position, start.f);
        delta.i[2] = 0;
        if (FastVecDot(&delta, &delta) < 0.01f) {
            if (++*(s32 *)(bike + 0x24C) >= 26) crash_result = 2;
        } else {
            *(s32 *)(bike + 0x24C) = 0;
        }
    }
    /* Result 1 is a bump: turn toward the hit point and play the matching reaction. Result 2 is
       a crash: the bike breaks into debris and explodes. */
    switch (crash_result) {
    case 1: {
        float hit_angle = FastAddRotations(fast_arc_tan(hit.f[0] - object->position[0], hit.f[1] - object->position[1]), 3.14159274f);
        math_approach_with_velocity(&object->rot[2], hit_angle, (float *)(bike + 0x130), 0.011f, 0.3f, 6.0f, 0);
        if (*(u8 **)(bike + 0x8C) != 0) {
            int hit_side;
            hit_angle = fast_subtract_rotations(object->rot[2], fast_arc_tan(hit.f[0] - object->position[0], hit.f[1] - object->position[1]));
            if (hit_angle > 0.52359885f && hit_angle < 2.61799407f) hit_side = 2;
            else if (hit_angle < -0.52359885f && hit_angle > -2.61799407f) hit_side = 1;
            else if (math_fabs(hit_angle) < 0.52359885f) hit_side = 4;
            else hit_side = 3;
            if (*(s16 *)(bike + 0x17E) != 0 && *(s16 *)(bike + 0x17C) == hit_side) {
                *(s16 *)(bike + 0x17E) = 30;
            } else {
                *(s16 *)(bike + 0x17E) = 30;
                *(s16 *)(bike + 0x17C) = hit_side;
                anim_start_blended(*(u8 **)(bike + 0x8C), hit_side, 3, 3);
            }
        }
        if (hit.f[2] > 0.0f) {
            hit.f[2] = object->position[2] + 0.05f;
            part_l04_spawn_burst(&hit, bike + 0xD0, 4, 0);
        }
        break;
    }
    case 2: {
        FastVecAdd(matrix[0].f, object->position, (float *)(bike + 0xD0));
        object->state_time = 0;
        object->state = 3;
        *(s32 *)(bike + 0x244) = 0;
        if (*(s32 *)(bike + 0x1C0) > 0) hoverbike_select_route_point(object, bike, 1);
        object->flags &= ~MOBY_IS_TARGET;
        object->collision = 0;
        FastVecScale(crash_velocity.f, crash_velocity.f, math_random_float_range(0.7f, 1.0f));
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB3D, &matrix[0], object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.1f, g_effect_default_params);
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB3E, &matrix[0], object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.1f, g_effect_default_params);
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB3F, &matrix[0], object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.0f, g_effect_default_params);
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB40, &matrix[0], object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.1f, g_effect_default_params);
        vec_build_spherical_offset(matrix[1].f, 0.0833333358f, math_random_angle(), math_random_float_range(0.785398245f, 1.57079649f));
        add_vectors(matrix[2].f, matrix[1].f, crash_velocity.f);
        debris_spawn(object, 0xB40, &matrix[0], object->rot, 0, 0, 0.0f, &matrix[1], g_effect_default_params, 0.1f, g_effect_default_params);
        object->flags = (object->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xFBFF;
        SpawnExplosion(&matrix[0], 0, 4, 4, 4, 8, 4, 0, 0.42f, 20.0f, 1, 0, 0, 0);
        if (*(u8 **)(bike + 0x8C) != 0) *(u16 *)(*(u8 **)(bike + 0x8C) + 0x34) |= 0x41;
        break;
    }
    }
}

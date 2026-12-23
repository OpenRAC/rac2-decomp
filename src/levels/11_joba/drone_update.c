#include "names.h"
/* func_L11_00453358: the Joba drone's state machine (patrol path, chase, grab, release, fall).
 * Own -G8 unit: the level gate D_L11_001A8FF4 and D_L11_001B1D40 are $gp-relative, and its jump
 * table and float pool need a .rodata of their own.
 * The four spilled pointers (self+0x10, self+0xC0, self+0xF0, pv+0x1B0) are gcse reaching
 * registers; their stack slots follow gcse's hash-bucket order, which depends on the insn count
 * at gcse. The anim() and turn() helpers are inlined; written as helpers they give retail's count
 * (539 buckets) without changing any instruction.
 * Case 9's `height = 0.0f;` is the same construct as case 9 of the matched twin
 * func_L02_0040BE08: it keeps case 9's tail apart from case 13's in jump2's cross-jumping.
 */
#include "common.h"

typedef int TI128 __attribute__((mode(TI)));
typedef struct { TI128 q; } Vec;
typedef union { u8 b[0x2600]; s16 h[0x1300]; s32 i[0x980]; f32 f[0x980]; u8 *ptr[0x980]; TI128 q[0x260]; } Hero;

extern char g_hero_state[];
extern s32 g_hero_l11_input_blocked __attribute__((sda));
extern f32 g_drone_target_angle_a __attribute__((sda));
extern f32 g_drone_target_angle_b;
extern f32 g_drone_target_angle_c;
extern u8 *g_path_l11_table[];

extern int CollLine(void *, void *, int, void *, void *);
extern s32 coll_test_point(void *, s32, void *, float);
extern float math_fabs(float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern float vec_distance_xy(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern float mat_fast_helper_a(float, float);
extern void euler_rotation_basis(void *, void *);
extern float FastAddRotations(float, float);
extern void func_002A677C(void *);
extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern int math_random_int_below(int);
extern float math_random_float_range(float, float);
extern void vec_random_direction(void *, float, float);
extern int coll_sweep_from_object(void *, void *, int, float, float, float, int, int, int);
extern int coll_test_hit_at_bone(void *, int, int, float, float, float, int, int, int);
extern float math_move_angle_toward_target(float, float, float);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern void mat_get_euler_angles(void *, void *);
extern int flag_set_first_pending(u8 *);
extern int flag_set_second_pending(u8 *);
extern void moby_rotate_about_point(void *, void *, float, float, float);
extern int moby_turn_toward_target_and_step(void *, void *, float);
extern void moby_set_controller_speed_limits(u8 *, float, float, float, float);
extern char *part_spawn_ground_effect(void *, float, float, int, unsigned int, int, int, void *, float, int);
extern int moby_l01_turn_toward_target(void *, void *);
extern int moby_aim_at_target_offset(void *, void *);
extern int hero_set_control_motion_and_step(void *, void *);
extern u8 *arena_get_center_point(u8 *);
extern int arena_is_point_in_polygon(u8 *, void *);
extern void func_L11_00441A38(u8 *, int, int);
extern void drone_launcher_update_state(u8 *);
extern void drone_update_timer(u8 *);
extern void drone_reset_to_idle(u8 *);

/* Start animation a (blend b) unless it is already playing. */
static __inline__ void anim(u8 *self, int a, int b)
{
    if (self[0x43] != a)
        anim_start_blended(self, a, 0, b);
}

/* Movement tuning with the shared turn limits. */
static __inline__ void turn(u8 *self, float rate, float speed)
{
    moby_set_controller_speed_limits(self, rate, speed, 0.001163553f, 0.10471977f);
}

/* Per-frame update of the Joba drone (moby class 3575): it patrols its path, chases, grabs and releases the player, and falls when hit. */
void drone_update(u8 *moby)
{
    f32 target_position[4];
    f32 work_point[4];
    f32 work_vector[4];
    f32 from_center[4];
    f32 basis[4][4];
    u8 *pvars;
    u8 *center;
    f32 target_distance;
    f32 goal_height;

    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 1)
        return;
    if (*(s16 *)(pvars + 0x1FC) != 0 && g_hero_l11_input_blocked == 0 && moby[0x20] != 0xE && moby[0x20] != 0xD)
        return;
    drone_launcher_update_state(moby);
    if (*(u8 **)(pvars + 0x1C4) != 0) {
        *(TI128 *)target_position = *(TI128 *)(*(u8 **)(pvars + 0x1C4) + 0x10);
        mat_fast_helper_a(*(f32 *)(*(u8 **)(pvars + 0x1C4) + 0x10) - *(f32 *)(moby + 0x10),
                      *(f32 *)(*(u8 **)(pvars + 0x1C4) + 0x14) - *(f32 *)(moby + 0x14));
    } else {
        *(Vec *)target_position = *(Vec *)(g_hero_state + 0x80);
        mat_fast_helper_a(((Hero *)g_hero_state)->f[0x80 / 4] - *(f32 *)(moby + 0x10),
                      ((Hero *)g_hero_state)->f[0x84 / 4] - *(f32 *)(moby + 0x14));
    }
    target_distance = fast_vec_dist((moby + 0x10), target_position);
    if (moby[0x20] == 1)
        return;
    if (*(s16 *)(pvars + 0x1FC) != 0 && g_hero_l11_input_blocked == 0)
        return;
    center = 0;
    if (*(s32 *)(moby + 0xB8) != 0)
        center = arena_get_center_point(*(u8 **)(moby + 0xB8));

    switch (moby[0x20]) {
    case 3: {
        if (flag_set_first_pending(moby) != 0) {
            turn(moby, 0.027777778f, 1.6666667f);
            moby[0xBC] = 0;
            *(u16 *)(moby + 0x96) = 0;
        }
        if (moby[0xBC] == 0 && *(u16 *)(moby + 0x96) > *(s16 *)(pvars + 0x1EE)) {
            moby[0xBC] = 1;
            break;
        }
        if (moby[0xBC] == 1) {
            if (arena_is_point_in_polygon(*(u8 **)(moby + 0xB8), (moby + 0x10)) != 0)
                moby_set_state(moby, 7, 3);
            moby_l01_turn_toward_target(moby, arena_get_center_point(*(u8 **)(moby + 0xB8)));
        }
        break;
    }
    case 4:
        if (flag_set_first_pending(moby) != 0)
            *(u16 *)(moby + 0x96) = 0;
        if (*(u16 *)(moby + 0x96) < 0x1A)
            break;
        anim(moby, 0, 5);
        moby_set_state(moby, 8, 3);
        break;
    case 7: {
        u8 *path;
        u8 *p;
        s32 i;
        s32 best;
        f32 d;
        f32 lim;

        if (*(s16 *)(pvars + 0x1FC) != 0)
            path = g_path_l11_table[*(s32 *)(pvars + 0x1E0)];
        else
            path = g_path_l11_table[*(s32 *)(pvars + 0x1C0)];
        if (flag_set_first_pending(moby) != 0) {
            p = path + 0x10;
            best = 0;
            turn(moby, 0.027777778f, 3.3333335f);
            *(f32 *)(pvars + 0x1C8) = math_random_float_range(1.0f, 3.0f);
            d = fast_vec_dist((moby + 0x10), p);
            for (i = 0; i < *(s32 *)path - 1; i++, p += 0x10) {
                f32 e = fast_vec_dist((moby + 0x10), p);
                if (e < d) {
                    d = e;
                    best = i;
                }
            }
            *(s32 *)(pvars + 0x1D4) = best;
            *(s16 *)(pvars + 0x1E8) = math_random_int_below(2);
        } else {
            qcopy(work_point, path + 0x10 + (*(s32 *)(pvars + 0x1D4) << 4));
            if (*(s16 *)(pvars + 0x1FC) != 0) {
                FastVecSub(from_center, work_point, center);
                from_center[2] = 0.0f;
                vec_scale_to_length(from_center, from_center, 15.0f - *(f32 *)(pvars + 0x1C8));
                work_point[0] = *(f32 *)(center + 0) + from_center[0];
                work_point[1] = *(f32 *)(center + 4) + from_center[1];
            } else {
                work_point[2] = *(f32 *)(pvars + 0x1C8) + *(f32 *)(center + 8);
            }
            FastVecSub(work_vector, work_point, (moby + 0x10));
            lim = 2.0f;
            vec_scale_to_length(work_vector, work_vector, *(f32 *)(pvars + 0x1D8));
            FastVecAdd((moby + 0x10), (moby + 0x10), work_vector);
            if (*(s16 *)(pvars + 0x1FC) != 0)
                lim = 4.0f;
            if (*(s16 *)(pvars + 0x1E8) != 0) {
                if (fast_vec_dist((moby + 0x10), work_point) < lim)
                    *(s32 *)(pvars + 0x1D4) -= 1;
                if (*(s32 *)(pvars + 0x1D4) < 0)
                    *(s32 *)(pvars + 0x1D4) = *(s32 *)path - 1;
            } else {
                if (fast_vec_dist((moby + 0x10), work_point) < lim)
                    *(s32 *)(pvars + 0x1D4) += 1;
                if (*(s32 *)(pvars + 0x1D4) >= *(s32 *)path)
                    *(s32 *)(pvars + 0x1D4) = 0;
            }
            if (*(s32 *)(pvars + 0x1D4) >= *(s32 *)path - 6 && *(f32 *)(pvars + 0x1D8) >= 0.10000001f)
                *(f32 *)(pvars + 0x1D8) = *(f32 *)(pvars + 0x1D8) - 0.0025f;
            func_002A677C(moby);
            if (*(s16 *)(pvars + 0x1FC) != 0) {
                moby_aim_at_target_offset(moby, work_point);
            } else {
                moby_turn_toward_target_and_step(moby, work_point, *(f32 *)(pvars + 0x1D0));
                math_step_value_toward_target(moby + 0x18, pvars + 0x108, *(f32 *)(pvars + 0x1C8), 0.00055555557f, 0.00055555557f,
                              0.16666667f);
            }
        }
        if (*(s16 *)(pvars + 0x1EC) != 0)
            moby_set_state(moby, 8, 3);
        break;
    }
    case 8: {
        s32 flag;
        if (flag_set_first_pending(moby) != 0)
            turn(moby, 0.011111111f, 1.3333334f);
        flag = 0;
        if (*(s16 *)(pvars + 0x1FC) != 0) {
            if (4.0f < target_distance) {
                FastVecSub(work_point, target_position, (moby + 0x10));
                vec_scale_to_length(work_point, work_point, 10.0f);
                FastVecAdd(work_point, work_point, (moby + 0x10));
                moby_aim_at_target_offset(moby, work_point);
            } else {
                moby_aim_at_target_offset(moby, target_position);
            }
            flag = target_distance < 4.0f;
        } else {
            goal_height = *(f32 *)(center + 8) + 0.5f;
            math_step_value_toward_target(moby + 0x18, pvars + 0x108, goal_height, 0.0055555557f, 0.027777778f, 0.16666667f);
            moby_turn_toward_target_and_step(moby, target_position, *(f32 *)(pvars + 0x1D0));
            if (math_fabs(*(f32 *)(moby + 0x18) - goal_height) < 0.1f &&
                vec_distance_xy((moby + 0x10), &((Hero *)g_hero_state)->q[0x80 / 16]) < 2.0f)
                flag = 1;
        }
        if (flag) {
            *(u16 *)(moby + 0x96) = 0;
            moby_set_state(moby, 10, -1);
        }
        coll_sweep_from_object(moby, (moby + 0x10), 1, 0.3f, (f32)pvars[0x34], 1.0f, 0, 1, 0);
        break;
    }
    case 9:
        if (flag_set_first_pending(moby) != 0)
            anim(moby, 2, 3);
        if (moby[0x60] & 2) {
            anim(moby, 3, 5);
            moby_set_state(moby, 11, -1);
        }
        goal_height = 0.0f;
        break;
    case 11: {
        s32 k;
        f32 lim;
        if (flag_set_second_pending(moby) != 0) {
            turn(moby, 0.0022222223f, 0.06666667f);
            *(u16 *)(moby + 0x96) = 0;
        }
        *(f32 *)(moby + 0x48) = 1.75f;
        for (k = 0; k < 4; k++)
            coll_test_hit_at_bone(moby, k, 1, 0.5f, (f32)pvars[0x34], 1.0f, 0, 1, 0);
        lim = 1.8f;
        if (lim <= fast_vec_dist((moby + 0x10), &((Hero *)g_hero_state)->q[0x80 / 16])) {
            qcopy(work_point, target_position);
        } else if (fast_vec_dist((moby + 0x10), &((Hero *)g_hero_state)->q[0x80 / 16]) < lim) {
            FastVecSub(work_point, (moby + 0x10), target_position);
            vec_scale_to_length(work_point, work_point, 2.0f);
            FastVecAdd(work_point, work_point, (moby + 0x10));
        } else {
            qcopy(work_point, (moby + 0x10));
        }
        if (*(s16 *)(pvars + 0x1FC) != 0) {
            moby_aim_at_target_offset(moby, work_point);
        } else {
            math_step_value_toward_target(moby + 0x18, pvars + 0x108, *(f32 *)(center + 8) + 0.5f, 0.0055555557f, 0.027777778f,
                          0.16666667f);
            moby_l01_turn_toward_target(moby, work_point);
        }
        if (((Hero *)g_hero_state)->ptr[0x249C / 4] == moby) {
            moby_set_state(moby, 12, -1);
            anim(moby, 4, 5);
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        if (fast_vec_dist((moby + 0x10), &((Hero *)g_hero_state)->q[0x80 / 16]) > 4.0f && *(u16 *)(moby + 0x96) >= 0x79) {
            anim(moby, 5, 15);
            moby_set_state(moby, 4, -1);
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        break;
    }
    case 12:
        if (!(moby[0x60] & 2))
            break;
        anim(moby, 0, 15);
        moby_set_state(moby, 8, -1);
        break;
    case 10:
        if (*(u16 *)(moby + 0x96) >= 0xF) {
            moby_set_state(moby, 9, -1);
            anim(moby, 2, 2);
            *(f32 *)(moby + 0x48) = 1.0f;
        }
        qcopy(work_point, (moby + 0x10));
        if (target_distance < 1.0f)
            coll_sweep_from_object(moby, work_point, 1, 0.3f, (f32)pvars[0x34], 1.0f, 0, 1, 0);
        break;
    case 13:
        qcopy_nc(work_point, (moby + 0x10));
        *(f32 *)(pvars + 0x108) = *(f32 *)(pvars + 0x108) - *(f32 *)(pvars + 0x8C);
        FastVecAdd((moby + 0x10), (moby + 0x10), pvars + 0x100);
        if (CollLine(work_point, (moby + 0x10), 0, moby, 0) == 0 && coll_test_point((moby + 0x10), 4, moby, 0.3f) == 0 &&
            math_random_int_below(0x1E) != 0)
            break;
        coll_sweep_from_object(moby, (moby + 0x10), 0x10000, 0.5f, (f32)pvars[0x34], 1.0f, 0, 1, 0);
        if (*(f32 *)(pvars + 0x20) > 0.0f) {
            moby_set_state(moby, 8, 3);
            anim(moby, 0, 5);
        } else if (*(s16 *)(pvars + 0x1FC) != 0 && math_random_int_below(2) == 0) {
            moby_set_state(moby, 14, -1);
        } else {
            func_L11_00441A38(moby, 0, 1);
            drone_reset_to_idle(moby);
        }
        break;
    case 14: {
        s32 j;
        u8 *t;
        f32 *spin_rates;
        if (flag_set_first_pending(moby) != 0) {
            t = arena_get_center_point(*(u8 **)(moby + 0xB8));
            FastVecSub(pvars + 0x100, t, (moby + 0x10));
            *(f32 *)(pvars + 0x108) = 0.0f;
            vec_scale_to_length(pvars + 0x100, pvars + 0x100, math_random_float_range(3.0f, 5.0f) * 0.016666668f);
            *(s16 *)(pvars + 0x1FC) = 0;
            for (j = 0; j < 3; j++) {
                spin_rates = (f32 *)(pvars + 0x1B0);
                spin_rates[j] = math_random_float_range(240.0f, 720.0f) * 0.00029088825f;
                qcopy(basis[j], moby + 0xC0 + j * 0x10);
            }
            mat_get_euler_angles(basis, moby + 0xF0);
            *(u16 *)(moby + 0x34) &= 0xEFFF;
        }
        *(f32 *)(pvars + 0x108) = *(f32 *)(pvars + 0x108) - *(f32 *)(pvars + 0x8C);
        hero_set_control_motion_and_step(moby, pvars + 0x100);
        FastVecScale(pvars + 0x1B0, pvars + 0x1B0, 0.98f);
        *(TI128 *)work_vector = 0;
        work_vector[2] = *(f32 *)(pvars + 0x30);
        *(TI128 *)work_point = *(TI128 *)work_vector;
        moby_rotate_about_point(moby, work_point, *(f32 *)(pvars + 0x1B0), *(f32 *)(pvars + 0x1B4), *(f32 *)(pvars + 0x1B8));
        euler_rotation_basis(moby + 0xC0, moby + 0xF0);
        t = arena_get_center_point(*(u8 **)(moby + 0xB8));
        if (*(f32 *)(moby + 0x18) < *(f32 *)(t + 8) + 5.0f || math_random_int_below(0x1C2) == 0 ||
            *(u16 *)(moby + 0x96) >= 0x12D) {
            func_L11_00441A38(moby, 0, -1);
            drone_reset_to_idle(moby);
        }
        break;
    }
    }

    /* While the flag at pvars + 0x1FC is set, the drone is held 14.3 units from the arena center
       at its current height. */
    if (*(s16 *)(pvars + 0x1FC) != 0 && moby[0x95] != 4) {
        f32 z = *(f32 *)(moby + 0x18);
        FastVecSub(work_point, (moby + 0x10), center);
        work_point[2] = 0.0f;
        vec_scale_to_length(work_point, work_point, 14.3f);
        FastVecAdd((moby + 0x10), work_point, center);
        *(f32 *)(moby + 0x18) = z;
    }
    if (moby[0x20] != 0xE) {
        *(f32 *)(pvars + 0x1B0) = math_move_angle_toward_target(*(f32 *)(pvars + 0x1B0), g_drone_target_angle_a * 0.00029088825f, 0.0625f);
        *(f32 *)(pvars + 0x1B4) = math_move_angle_toward_target(*(f32 *)(pvars + 0x1B4), g_drone_target_angle_b * 0.00029088825f, 0.0625f);
        *(f32 *)(pvars + 0x1B8) = math_move_angle_toward_target(*(f32 *)(pvars + 0x1B8), g_drone_target_angle_c * 0.00029088825f, 0.0625f);
        *(f32 *)(moby + 0xF0) = FastAddRotations(*(f32 *)(moby + 0xF0), *(f32 *)(pvars + 0x1B0));
        *(f32 *)(moby + 0xF4) = FastAddRotations(*(f32 *)(moby + 0xF4), *(f32 *)(pvars + 0x1B4));
        *(f32 *)(moby + 0xF8) = FastAddRotations(*(f32 *)(moby + 0xF8), *(f32 *)(pvars + 0x1B8));
    }
    if (center != 0 && *(s16 *)(pvars + 0x1FC) == 0 && *(f32 *)(moby + 0x18) <= *(f32 *)(center + 8) + 0.4f) {
        if (moby[0x31] == 0) {
            *(f32 *)(pvars + 0x108) = 0.016666668f;
            *(f32 *)(moby + 0x18) = *(f32 *)(center + 8) + 0.3f;
        } else if (coll_test_point((moby + 0x10), 6, 0, 0.3f) != 0) {
            f32 s;
            s32 n;
            *(f32 *)(pvars + 0x108) = 0.016666668f;
            *(f32 *)(moby + 0x18) = *(f32 *)(center + 8) + 0.3f;
            work_point[0] = *(f32 *)(moby + 0x10) + math_random_float_range(-0.01f, 0.01f);
            work_point[1] = *(f32 *)(moby + 0x14) + math_random_float_range(-0.01f, 0.01f);
            work_point[2] = *(f32 *)(moby + 0x18) - 0.3f;
            s = math_random_float_range(0.3f, 0.8f);
            n = math_random_int_below(2);
            if (n == 0)
                n--;
            vec_random_direction(work_vector, 0.0008333334f, 0.050000004f);
            work_vector[2] = math_random_float_range(1.0f, 5.0f) * 0.016666668f;
            part_spawn_ground_effect(work_point, s * 0.1f, s, 0x3C, 0x7F007F7F, 0, n, work_vector, 0.002f, 0);
        }
    }
    coll_sweep_from_object(moby, (moby + 0x10), 0x4000000, 0.8f, 5.0f, 1.0f, 0, 1, 0);
    drone_update_timer(moby);
}

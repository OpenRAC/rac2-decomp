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
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct JobaDroneVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 pad_26[0x8];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 pad_34[0x1C];
    /* 0x50 */ s16 unk_50;
    /* 0x52 */ s16 unk_52;
    /* 0x54 */ u8 pad_54[0x38];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x70];
    /* 0x100 */ f32 motion[4];
    /* 0x110 */ u8 pad_110[0x50];
    /* 0x160 */ s32 unk_160;
    /* 0x164 */ u8 pad_164[0x4C];
    /* 0x1B0 */ f32 unk_1B0[4];
    /* 0x1C0 */ s32 unk_1C0;
    /* 0x1C4 */ void *unk_1C4;
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ f32 unk_1D0;
    /* 0x1D4 */ s32 unk_1D4;
    /* 0x1D8 */ f32 unk_1D8;
    /* 0x1DC */ s32 slot;
    /* 0x1E0 */ s32 unk_1E0;
    /* 0x1E4 */ u32 unk_1E4;
    /* 0x1E8 */ s16 unk_1E8;
    /* 0x1EA */ s16 unk_1EA;
    /* 0x1EC */ s16 unk_1EC;
    /* 0x1EE */ s16 delay;
    /* 0x1F0 */ s32 unk_1F0;
    /* 0x1F4 */ s32 unk_1F4;
    /* 0x1F8 */ s32 unk_1F8;
    /* 0x1FC */ s16 mode;
    /* 0x1FE */ s16 unk_1FE;
    /* 0x200 */ u8 pad_200[0xDC];
    /* 0x2DC */ f32 sway;
    /* 0x2E0 */ f32 sway_step;
    /* 0x2E4 */ u8 pad_2E4[0xA];
    /* 0x2EE */ s16 unk_2EE;
} JobaDroneVars;

typedef struct { VecQuad q; } Vec;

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
extern float fast_arc_tan(float, float);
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
static __inline__ void anim(Moby *self, int a, int b)
{
    if (self->next_seq != a)
        anim_start_blended(self, a, 0, b);
}

/* Movement tuning with the shared turn limits. */
static __inline__ void turn(u8 *self, float rate, float speed)
{
    moby_set_controller_speed_limits(self, rate, speed, 0.001163553f, 0.10471977f);
}

/* Per-frame update of the Joba drone (moby class 3575): it patrols its path, chases, grabs and releases the player, and falls when hit. */
void drone_update(Moby *moby)
{
    f32 target_position[4];
    f32 work_point[4];
    f32 work_vector[4];
    f32 from_center[4];
    f32 basis[4][4];
    JobaDroneVars *pvars;
    u8 *center;
    f32 target_distance;
    f32 goal_height;

    pvars = moby->pvars;
    if (moby->state == 1)
        return;
    if (pvars->mode != 0 && g_hero_l11_input_blocked == 0 && moby->state != 0xE && moby->state != 0xD)
        return;
    drone_launcher_update_state(moby);
    if (pvars->unk_1C4 != 0) {
        *(VecQuad *)target_position = *(VecQuad *)(((u8 *)pvars->unk_1C4) + 0x10);
        fast_arc_tan(*(f32 *)(((u8 *)pvars->unk_1C4) + 0x10) - moby->position[0],
                      *(f32 *)(((u8 *)pvars->unk_1C4) + 0x14) - moby->position[1]);
    } else {
        *(Vec *)target_position = *(Vec *)&g_hero.motion;
        fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                      g_hero.motion.pos[1] - moby->position[1]);
    }
    target_distance = fast_vec_dist(moby->position, target_position);
    if (moby->state == 1)
        return;
    if (pvars->mode != 0 && g_hero_l11_input_blocked == 0)
        return;
    center = 0;
    if ((s32)moby->parent != 0)
        center = arena_get_center_point(moby->parent);

    switch (moby->state) {
    case 3: {
        if (flag_set_first_pending(moby) != 0) {
            turn(moby, 0.027777778f, 1.6666667f);
            moby->command = 0;
            moby->state_time = 0;
        }
        if (moby->command == 0 && moby->state_time > pvars->delay) {
            moby->command = 1;
            break;
        }
        if (moby->command == 1) {
            if (arena_is_point_in_polygon(moby->parent, moby->position) != 0)
                moby_set_state(moby, 7, 3);
            moby_l01_turn_toward_target(moby, arena_get_center_point(moby->parent));
        }
        break;
    }
    case 4:
        if (flag_set_first_pending(moby) != 0)
            moby->state_time = 0;
        if (moby->state_time < 0x1A)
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

        if (pvars->mode != 0)
            path = g_path_l11_table[pvars->unk_1E0];
        else
            path = g_path_l11_table[pvars->unk_1C0];
        if (flag_set_first_pending(moby) != 0) {
            p = path + 0x10;
            best = 0;
            turn(moby, 0.027777778f, 3.3333335f);
            pvars->unk_1C8 = math_random_float_range(1.0f, 3.0f);
            d = fast_vec_dist(moby->position, p);
            for (i = 0; i < *(s32 *)path - 1; i++, p += 0x10) {
                f32 e = fast_vec_dist(moby->position, p);
                if (e < d) {
                    d = e;
                    best = i;
                }
            }
            pvars->unk_1D4 = best;
            pvars->unk_1E8 = math_random_int_below(2);
        } else {
            qcopy(work_point, path + 0x10 + (pvars->unk_1D4 << 4));
            if (pvars->mode != 0) {
                FastVecSub(from_center, work_point, center);
                from_center[2] = 0.0f;
                vec_scale_to_length(from_center, from_center, 15.0f - pvars->unk_1C8);
                work_point[0] = *(f32 *)(center + 0) + from_center[0];
                work_point[1] = *(f32 *)(center + 4) + from_center[1];
            } else {
                work_point[2] = pvars->unk_1C8 + *(f32 *)(center + 8);
            }
            FastVecSub(work_vector, work_point, moby->position);
            lim = 2.0f;
            vec_scale_to_length(work_vector, work_vector, pvars->unk_1D8);
            FastVecAdd(moby->position, moby->position, work_vector);
            if (pvars->mode != 0)
                lim = 4.0f;
            if (pvars->unk_1E8 != 0) {
                if (fast_vec_dist(moby->position, work_point) < lim)
                    pvars->unk_1D4 -= 1;
                if (pvars->unk_1D4 < 0)
                    pvars->unk_1D4 = *(s32 *)path - 1;
            } else {
                if (fast_vec_dist(moby->position, work_point) < lim)
                    pvars->unk_1D4 += 1;
                if (pvars->unk_1D4 >= *(s32 *)path)
                    pvars->unk_1D4 = 0;
            }
            if (pvars->unk_1D4 >= *(s32 *)path - 6 && pvars->unk_1D8 >= 0.10000001f)
                pvars->unk_1D8 = pvars->unk_1D8 - 0.0025f;
            func_002A677C(moby);
            if (pvars->mode != 0) {
                moby_aim_at_target_offset(moby, work_point);
            } else {
                moby_turn_toward_target_and_step(moby, work_point, pvars->unk_1D0);
                math_step_value_toward_target(&moby->position[2], &pvars->motion[2], pvars->unk_1C8, 0.00055555557f, 0.00055555557f,
                              0.16666667f);
            }
        }
        if (pvars->unk_1EC != 0)
            moby_set_state(moby, 8, 3);
        break;
    }
    case 8: {
        s32 flag;
        if (flag_set_first_pending(moby) != 0)
            turn(moby, 0.011111111f, 1.3333334f);
        flag = 0;
        if (pvars->mode != 0) {
            if (4.0f < target_distance) {
                FastVecSub(work_point, target_position, moby->position);
                vec_scale_to_length(work_point, work_point, 10.0f);
                FastVecAdd(work_point, work_point, moby->position);
                moby_aim_at_target_offset(moby, work_point);
            } else {
                moby_aim_at_target_offset(moby, target_position);
            }
            flag = target_distance < 4.0f;
        } else {
            goal_height = *(f32 *)(center + 8) + 0.5f;
            math_step_value_toward_target(&moby->position[2], &pvars->motion[2], goal_height, 0.0055555557f, 0.027777778f, 0.16666667f);
            moby_turn_toward_target_and_step(moby, target_position, pvars->unk_1D0);
            if (math_fabs(moby->position[2] - goal_height) < 0.1f &&
                vec_distance_xy(moby->position, g_hero.motion.pos) < 2.0f)
                flag = 1;
        }
        if (flag) {
            moby->state_time = 0;
            moby_set_state(moby, 10, -1);
        }
        coll_sweep_from_object(moby, moby->position, 1, 0.3f, (f32)((u8 *)pvars)[0x34], 1.0f, 0, 1, 0);
        break;
    }
    case 9:
        if (flag_set_first_pending(moby) != 0)
            anim(moby, 2, 3);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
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
            moby->state_time = 0;
        }
        moby->anim_speed = 1.75f;
        for (k = 0; k < 4; k++)
            coll_test_hit_at_bone(moby, k, 1, 0.5f, (f32)((u8 *)pvars)[0x34], 1.0f, 0, 1, 0);
        lim = 1.8f;
        if (lim <= fast_vec_dist(moby->position, g_hero.motion.pos)) {
            qcopy(work_point, target_position);
        } else if (fast_vec_dist(moby->position, g_hero.motion.pos) < lim) {
            FastVecSub(work_point, moby->position, target_position);
            vec_scale_to_length(work_point, work_point, 2.0f);
            FastVecAdd(work_point, work_point, moby->position);
        } else {
            qcopy(work_point, moby->position);
        }
        if (pvars->mode != 0) {
            moby_aim_at_target_offset(moby, work_point);
        } else {
            math_step_value_toward_target(&moby->position[2], &pvars->motion[2], *(f32 *)(center + 8) + 0.5f, 0.0055555557f, 0.027777778f,
                          0.16666667f);
            moby_l01_turn_toward_target(moby, work_point);
        }
        if (g_hero.damage_source_moby == moby) {
            moby_set_state(moby, 12, -1);
            anim(moby, 4, 5);
            moby->anim_speed = 1.0f;
        }
        if (fast_vec_dist(moby->position, g_hero.motion.pos) > 4.0f && moby->state_time >= 0x79) {
            anim(moby, 5, 15);
            moby_set_state(moby, 4, -1);
            moby->anim_speed = 1.0f;
        }
        break;
    }
    case 12:
        if (!(moby->anim_flags & MOBY_ANIM_ENDED))
            break;
        anim(moby, 0, 15);
        moby_set_state(moby, 8, -1);
        break;
    case 10:
        if (moby->state_time >= 0xF) {
            moby_set_state(moby, 9, -1);
            anim(moby, 2, 2);
            moby->anim_speed = 1.0f;
        }
        qcopy(work_point, moby->position);
        if (target_distance < 1.0f)
            coll_sweep_from_object(moby, work_point, 1, 0.3f, (f32)((u8 *)pvars)[0x34], 1.0f, 0, 1, 0);
        break;
    case 13:
        qcopy_nc(work_point, moby->position);
        pvars->motion[2] = pvars->motion[2] - pvars->unk_8C;
        FastVecAdd(moby->position, moby->position, pvars->motion);
        if (CollLine(work_point, moby->position, 0, moby, 0) == 0 && coll_test_point(moby->position, 4, moby, 0.3f) == 0 &&
            math_random_int_below(0x1E) != 0)
            break;
        coll_sweep_from_object(moby, moby->position, 0x10000, 0.5f, (f32)((u8 *)pvars)[0x34], 1.0f, 0, 1, 0);
        if (pvars->unk_20 > 0.0f) {
            moby_set_state(moby, 8, 3);
            anim(moby, 0, 5);
        } else if (pvars->mode != 0 && math_random_int_below(2) == 0) {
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
            t = arena_get_center_point(moby->parent);
            FastVecSub(pvars->motion, t, moby->position);
            pvars->motion[2] = 0.0f;
            vec_scale_to_length(pvars->motion, pvars->motion, math_random_float_range(3.0f, 5.0f) * 0.016666668f);
            pvars->mode = 0;
            for (j = 0; j < 3; j++) {
                spin_rates = pvars->unk_1B0;
                spin_rates[j] = math_random_float_range(240.0f, 720.0f) * 0.00029088825f;
                qcopy(basis[j], (u8 *)moby + 0xC0 + j * 0x10);
            }
            mat_get_euler_angles(basis, moby->rot);
            moby->flags &= ~MOBY_IS_TARGET;
        }
        pvars->motion[2] = pvars->motion[2] - pvars->unk_8C;
        hero_set_control_motion_and_step(moby, pvars->motion);
        FastVecScale(pvars->unk_1B0, pvars->unk_1B0, 0.98f);
        *(VecQuad *)work_vector = 0;
        work_vector[2] = pvars->unk_30;
        *(VecQuad *)work_point = *(VecQuad *)work_vector;
        moby_rotate_about_point(moby, work_point, pvars->unk_1B0[0], pvars->unk_1B0[1], pvars->unk_1B0[2]);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        t = arena_get_center_point(moby->parent);
        if (moby->position[2] < *(f32 *)(t + 8) + 5.0f || math_random_int_below(0x1C2) == 0 ||
            moby->state_time >= 0x12D) {
            func_L11_00441A38(moby, 0, -1);
            drone_reset_to_idle(moby);
        }
        break;
    }
    }

    /* While the flag at pvars + 0x1FC is set, the drone is held 14.3 units from the arena center
       at its current height. */
    if (pvars->mode != 0 && moby->behavior != 4) {
        f32 z = moby->position[2];
        FastVecSub(work_point, moby->position, center);
        work_point[2] = 0.0f;
        vec_scale_to_length(work_point, work_point, 14.3f);
        FastVecAdd(moby->position, work_point, center);
        moby->position[2] = z;
    }
    if (moby->state != 0xE) {
        *(f32 *)((u8 *)pvars + 0x1B0) = math_move_angle_toward_target(pvars->unk_1B0[0], g_drone_target_angle_a * 0.00029088825f, 0.0625f);
        *(f32 *)((u8 *)pvars + 0x1B4) = math_move_angle_toward_target(pvars->unk_1B0[1], g_drone_target_angle_b * 0.00029088825f, 0.0625f);
        pvars->unk_1B0[2] = math_move_angle_toward_target(pvars->unk_1B0[2], g_drone_target_angle_c * 0.00029088825f, 0.0625f);
        moby->rot[0] = FastAddRotations(moby->rot[0], pvars->unk_1B0[0]);
        moby->rot[1] = FastAddRotations(moby->rot[1], pvars->unk_1B0[1]);
        moby->rot[2] = FastAddRotations(moby->rot[2], pvars->unk_1B0[2]);
    }
    if (center != 0 && pvars->mode == 0 && moby->position[2] <= *(f32 *)(center + 8) + 0.4f) {
        if (moby->in_view == 0) {
            pvars->motion[2] = 0.016666668f;
            moby->position[2] = *(f32 *)(center + 8) + 0.3f;
        } else if (coll_test_point(moby->position, 6, 0, 0.3f) != 0) {
            f32 s;
            s32 n;
            pvars->motion[2] = 0.016666668f;
            moby->position[2] = *(f32 *)(center + 8) + 0.3f;
            work_point[0] = moby->position[0] + math_random_float_range(-0.01f, 0.01f);
            work_point[1] = moby->position[1] + math_random_float_range(-0.01f, 0.01f);
            work_point[2] = moby->position[2] - 0.3f;
            s = math_random_float_range(0.3f, 0.8f);
            n = math_random_int_below(2);
            if (n == 0)
                n--;
            vec_random_direction(work_vector, 0.0008333334f, 0.050000004f);
            work_vector[2] = math_random_float_range(1.0f, 5.0f) * 0.016666668f;
            part_spawn_ground_effect(work_point, s * 0.1f, s, 0x3C, 0x7F007F7F, 0, n, work_vector, 0.002f, 0);
        }
    }
    coll_sweep_from_object(moby, moby->position, 0x4000000, 0.8f, 5.0f, 1.0f, 0, 1, 0);
    drone_update_timer(moby);
}

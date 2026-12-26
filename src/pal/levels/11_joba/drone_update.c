#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/render.h"
/* drone_update_pal, the PAL copy of drone_update: the same C, where rename drone_launcher_update_state becomes drone_launcher_update_state_pal; rename moby_l01_turn_toward_target becomes moby_l01_turn_toward_target_pal; rename anim_start_blended becomes anim_start_blended_pal; rename moby_aim_at_target_offset becomes moby_aim_at_target_offset_pal; rename moby_turn_toward_target_and_step becomes moby_turn_toward_target_and_step_pal; rename-macro moby_set_anim_type_three becomes moby_set_anim_type_three_pal; rename drone_reset_to_idle becomes drone_reset_to_idle_pal; rename func_L11_00441A38 becomes moby_set_anim_type_three_pal. */
/* drone_update_pal: the Joba drone's state machine (patrol path, chase, grab, release, fall).
 * Own -G8 unit: the level gate g_hero_l11_input_blocked and g_drone_target_angle_a are $gp-relative, and its jump
 * table and float pool need a .rodata of their own.
 * The four spilled pointers (self+0x10, self+0xC0, self+0xF0, pv+0x1B0) are gcse reaching
 * registers; their stack slots follow gcse's hash-bucket order, which depends on the insn count
 * at gcse. The anim() and turn() helpers are inlined; written as helpers they give retail's count
 * (539 buckets) without changing any instruction.
 * Case 9's `height = 0.0f;` is the same construct as case 9 of the matched twin
 * blade_ball_update: it keeps case 9's tail apart from case 13's in jump2's cross-jumping.
 */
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

extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_sweep_from_object(void *, void *, int, float, float, float, int, int, int);
extern int coll_test_hit_at_bone(void *, int, int, float, float, float, int, int, int);
extern int moby_turn_toward_target_and_step_pal(void *, void *, float);
extern char *part_spawn_ground_effect(void *, float, float, int, unsigned int, int, int, void *, float, int);
extern int moby_l01_turn_toward_target_pal(void *, void *);
extern void moby_aim_at_target_offset_pal(void *, void *);
extern u8 *arena_get_center_point(u8 *);
extern int arena_is_point_in_polygon(u8 *, void *);
extern void moby_set_anim_type_three_pal(u8 *, int, int);
extern void drone_launcher_update_state_pal(u8 *);
extern void drone_update_timer(u8 *);
extern void drone_reset_to_idle_pal(u8 *);

/* Start animation a (blend b) unless it is already playing. */
static __inline__ void anim(Moby *self, int a, int b)
{
    if (self->next_seq != a)
        anim_start_blended_pal(self, a, 0, b);
}

/* Movement tuning with the shared turn limits. */
static __inline__ void turn(u8 *self, float rate, float speed)
{
    moby_set_controller_speed_limits(self, rate, speed, PAL_ACCEL(DEG_PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(360))));
}

/* Per-frame update of the Joba drone (moby class 3575): it patrols its path, chases, grabs and releases the player, and falls when hit. */
void drone_update_pal(Moby *self)
{
    f32 target_pos[4];
    f32 goal[4];
    f32 step[4];
    f32 offset[4];
    f32 basis[4][4];
    JobaDroneVars *vars;
    u8 *center;
    f32 target_dist;
    f32 height;

    vars = self->pvars;
    if (self->state == 1)
        return;
    if (vars->mode != 0 && g_hero_l11_input_blocked == 0 && self->state != 0xE && self->state != 0xD)
        return;
    drone_launcher_update_state_pal(self);
    if (vars->unk_1C4 != 0) {
        *(VecQuad *)target_pos = *(VecQuad *)(((u8 *)vars->unk_1C4) + 0x10);
        fast_arc_tan(*(f32 *)(((u8 *)vars->unk_1C4) + 0x10) - self->position[0],
                      *(f32 *)(((u8 *)vars->unk_1C4) + 0x14) - self->position[1]);
    } else {
        *(Vec *)target_pos = *(Vec *)&g_hero.motion;
        fast_arc_tan(g_hero.motion.pos[0] - self->position[0],
                      g_hero.motion.pos[1] - self->position[1]);
    }
    target_dist = fast_vec_dist(self->position, target_pos);
    if (self->state == 1)
        return;
    if (vars->mode != 0 && g_hero_l11_input_blocked == 0)
        return;
    center = 0;
    if ((s32)self->parent != 0)
        center = arena_get_center_point(self->parent);

    switch (self->state) {
    case 3: {
        if (flag_set_first_pending(self) != 0) {
            turn(self, PAL_ACCEL(PER_SEC_SQ(100)), PAL_SPEED(PER_SEC(100)));
            self->command = 0;
            self->state_time = 0;
        }
        if (self->command == 0 && self->state_time > vars->delay) {
            self->command = 1;
            break;
        }
        if (self->command == 1) {
            if (arena_is_point_in_polygon(self->parent, self->position) != 0)
                moby_set_state(self, 7, 3);
            moby_l01_turn_toward_target_pal(self, arena_get_center_point(self->parent));
        }
        break;
    }
    case 4:
        if (flag_set_first_pending(self) != 0)
            self->state_time = 0;
        if (self->state_time < 0x16)
            break;
        anim(self, 0, 4);
        moby_set_state(self, 8, 3);
        break;
    case 7: {
        u8 *path;
        u8 *point;
        s32 i;
        s32 best;
        f32 best_dist;
        f32 reach;

        if (vars->mode != 0)
            path = g_path_l11_table[vars->unk_1E0];
        else
            path = g_path_l11_table[vars->unk_1C0];
        if (flag_set_first_pending(self) != 0) {
            point = path + 0x10;
            best = 0;
            turn(self, PAL_ACCEL(PER_SEC_SQ(100)), PAL_SPEED(PER_SEC(200)));
            vars->unk_1C8 = math_random_float_range(1.0f, 3.0f);
            best_dist = fast_vec_dist(self->position, point);
            for (i = 0; i < *(s32 *)path - 1; i++, point += 0x10) {
                f32 next_dist = fast_vec_dist(self->position, point);
                if (next_dist < best_dist) {
                    best_dist = next_dist;
                    best = i;
                }
            }
            vars->unk_1D4 = best;
            vars->unk_1E8 = math_random_int_below(2);
        } else {
            qcopy(goal, path + 0x10 + (vars->unk_1D4 << 4));
            if (vars->mode != 0) {
                FastVecSub(offset, goal, center);
                offset[2] = 0.0f;
                vec_scale_to_length(offset, offset, 15.0f - vars->unk_1C8);
                goal[0] = *(f32 *)center + offset[0];
                goal[1] = *(f32 *)(center + 4) + offset[1];
            } else {
                goal[2] = vars->unk_1C8 + *(f32 *)(center + 8);
            }
            FastVecSub(step, goal, self->position);
            reach = 2.0f;
            vec_scale_to_length(step, step, vars->unk_1D8);
            FastVecAdd(self->position, self->position, step);
            if (vars->mode != 0)
                reach = 4.0f;
            if (vars->unk_1E8 != 0) {
                if (fast_vec_dist(self->position, goal) < reach)
                    vars->unk_1D4 -= 1;
                if (vars->unk_1D4 < 0)
                    vars->unk_1D4 = *(s32 *)path - 1;
            } else {
                if (fast_vec_dist(self->position, goal) < reach)
                    vars->unk_1D4 += 1;
                if (vars->unk_1D4 >= *(s32 *)path)
                    vars->unk_1D4 = 0;
            }
            if (vars->unk_1D4 >= *(s32 *)path - 6 && vars->unk_1D8 >= PAL_SPEED(0.1f))
                vars->unk_1D8 = vars->unk_1D8 - PAL_ACCEL(0.0025f);
            light_moby_from_zones(self);
            if (vars->mode != 0) {
                moby_aim_at_target_offset_pal(self, goal);
            } else {
                moby_turn_toward_target_and_step_pal(self, goal, vars->unk_1D0);
                math_step_value_toward_target(&self->position[2], &vars->motion[2], vars->unk_1C8, PAL_ACCEL(PER_SEC_SQ(2)), PAL_ACCEL(PER_SEC_SQ(2)),
                              PAL_SPEED(PER_SEC(10)));
            }
        }
        if (vars->unk_1EC != 0)
            moby_set_state(self, 8, 3);
        break;
    }
    case 8: {
        s32 reached;
        if (flag_set_first_pending(self) != 0)
            turn(self, 0.016f, PAL_SPEED(PER_SEC(80)));
        reached = 0;
        if (vars->mode != 0) {
            if (4.0f < target_dist) {
                FastVecSub(goal, target_pos, self->position);
                vec_scale_to_length(goal, goal, 10.0f);
                FastVecAdd(goal, goal, self->position);
                moby_aim_at_target_offset_pal(self, goal);
            } else {
                moby_aim_at_target_offset_pal(self, target_pos);
            }
            reached = target_dist < 4.0f;
        } else {
            height = *(f32 *)(center + 8) + 0.5f;
            math_step_value_toward_target(&self->position[2], &vars->motion[2], height, 0.008f, PAL_ACCEL(PER_SEC_SQ(100)), PAL_SPEED(PER_SEC(10)));
            moby_turn_toward_target_and_step_pal(self, target_pos, vars->unk_1D0);
            if (math_fabs(self->position[2] - height) < 0.1f &&
                vec_distance_xy(self->position, g_hero.motion.pos) < 2.0f)
                reached = 1;
        }
        if (reached) {
            self->state_time = 0;
            moby_set_state(self, 10, -1);
        }
        coll_sweep_from_object(self, self->position, 1, 0.3f, (f32)((u8 *)vars)[0x34], 1.0f, 0, 1, 0);
        break;
    }
    case 9:
        if (flag_set_first_pending(self) != 0)
            anim(self, 2, 2);
        if (self->anim_flags & 2) {
            anim(self, 3, 4);
            moby_set_state(self, 11, -1);
        }
        height = 0.0f;
        break;
    case 11: {
        s32 i;
        f32 reach;
        if (flag_set_second_pending(self) != 0) {
            turn(self, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)));
            self->state_time = 0;
        }
        self->anim_speed = 1.75f;
        for (i = 0; i < 4; i++)
            coll_test_hit_at_bone(self, i, 1, 0.5f, (f32)((u8 *)vars)[0x34], 1.0f, 0, 1, 0);
        reach = 1.8f;
        if (reach <= fast_vec_dist(self->position, g_hero.motion.pos)) {
            qcopy(goal, target_pos);
        } else if (fast_vec_dist(self->position, g_hero.motion.pos) < reach) {
            FastVecSub(goal, self->position, target_pos);
            vec_scale_to_length(goal, goal, 2.0f);
            FastVecAdd(goal, goal, self->position);
        } else {
            qcopy(goal, self->position);
        }
        if (vars->mode != 0) {
            moby_aim_at_target_offset_pal(self, goal);
        } else {
            math_step_value_toward_target(&self->position[2], &vars->motion[2], *(f32 *)(center + 8) + 0.5f, 0.008f, PAL_ACCEL(PER_SEC_SQ(100)),
                          PAL_SPEED(PER_SEC(10)));
            moby_l01_turn_toward_target_pal(self, goal);
        }
        if (g_hero.damage_source_moby == self) {
            moby_set_state(self, 12, -1);
            anim(self, 4, 4);
            self->anim_speed = 1.0f;
        }
        if (fast_vec_dist(self->position, g_hero.motion.pos) > 4.0f && self->state_time >= 0x65) {
            anim(self, 5, 12);
            moby_set_state(self, 4, -1);
            self->anim_speed = 1.0f;
        }
        break;
    }
    case 12:
        if (!(self->anim_flags & 2))
            break;
        anim(self, 0, 12);
        moby_set_state(self, 8, -1);
        break;
    case 10:
        if (self->state_time >= 0xc) {
            moby_set_state(self, 9, -1);
            anim(self, 2, 2);
            self->anim_speed = 1.0f;
        }
        qcopy(goal, self->position);
        if (target_dist < 1.0f)
            coll_sweep_from_object(self, goal, 1, 0.3f, (f32)((u8 *)vars)[0x34], 1.0f, 0, 1, 0);
        break;
    case 13:
        qcopy_nc(goal, self->position);
        vars->motion[2] = vars->motion[2] - vars->unk_8C;
        FastVecAdd(self->position, self->position, vars->motion);
        if (CollLine(goal, self->position, 0, self, 0) == 0 && coll_test_point(self->position, 4, self, 0.3f) == 0 &&
            math_random_int_below(0x1E) != 0)
            break;
        coll_sweep_from_object(self, self->position, 0x10000, 0.5f, (f32)((u8 *)vars)[0x34], 1.0f, 0, 1, 0);
        if (vars->unk_20 > 0.0f) {
            moby_set_state(self, 8, 3);
            anim(self, 0, 4);
        } else if (vars->mode != 0 && math_random_int_below(2) == 0) {
            moby_set_state(self, 14, -1);
        } else {
            moby_set_anim_type_three_pal(self, 0, 1);
            drone_reset_to_idle_pal(self);
        }
        break;
    case 14: {
        s32 j;
        u8 *ring_center;
        f32 *rot;
        if (flag_set_first_pending(self) != 0) {
            ring_center = arena_get_center_point(self->parent);
            FastVecSub(vars->motion, ring_center, self->position);
            vars->motion[2] = 0.0f;
            vec_scale_to_length(vars->motion, vars->motion, math_random_float_range(3.0f, 5.0f) * PAL_SPEED(PER_SEC(1)));
            vars->mode = 0;
            for (j = 0; j < 3; j++) {
                rot = vars->unk_1B0;
                rot[j] = math_random_float_range(240.0f, 720.0f) * PAL_SPEED(DEG_PER_SEC(1));
                qcopy(basis[j], (u8 *)self + 0xC0 + j * 0x10);
            }
            mat_get_euler_angles(basis, self->rot);
            self->flags &= 0xEFFF;
        }
        vars->motion[2] = vars->motion[2] - vars->unk_8C;
        hero_set_control_motion_and_step(self, vars->motion);
        FastVecScale(vars->unk_1B0, vars->unk_1B0, 0.98f);
        *(VecQuad *)step = 0;
        step[2] = vars->unk_30;
        vec_copy(goal, step);
        moby_rotate_about_point(self, goal, vars->unk_1B0[0], vars->unk_1B0[1], vars->unk_1B0[2]);
        euler_rotation_basis(self->rot_rows, self->rot);
        ring_center = arena_get_center_point(self->parent);
        if (self->position[2] < *(f32 *)(ring_center + 8) + 5.0f || math_random_int_below(0x1C2) == 0 ||
            self->state_time >= 0x12D) {
            moby_set_anim_type_three_pal(self, 0, -1);
            drone_reset_to_idle_pal(self);
        }
        break;
    }
    }

    if (vars->mode != 0 && self->behavior != 4) {
        f32 saved_z = self->position[2];
        FastVecSub(goal, self->position, center);
        goal[2] = 0.0f;
        vec_scale_to_length(goal, goal, 14.3f);
        FastVecAdd(self->position, goal, center);
        self->position[2] = saved_z;
    }
    if (self->state != 0xE) {
        *(f32 *)((u8 *)vars + 0x1B0) = math_move_angle_toward_target(vars->unk_1B0[0], g_drone_target_angle_a * 0.0003490659f, 0.0625f);
        *(f32 *)((u8 *)vars + 0x1B4) = math_move_angle_toward_target(vars->unk_1B0[1], g_drone_target_angle_b * 0.0003490659f, 0.0625f);
        vars->unk_1B0[2] = math_move_angle_toward_target(vars->unk_1B0[2], g_drone_target_angle_c * PAL_SPEED(DEG_PER_SEC(1)), 0.0625f);
        self->rot[0] = FastAddRotations(self->rot[0], vars->unk_1B0[0]);
        self->rot[1] = FastAddRotations(self->rot[1], vars->unk_1B0[1]);
        self->rot[2] = FastAddRotations(self->rot[2], vars->unk_1B0[2]);
    }
    if (center != 0 && vars->mode == 0 && self->position[2] <= *(f32 *)(center + 8) + 0.4f) {
        if (self->in_view == 0) {
            vars->motion[2] = PAL_SPEED(PER_SEC(1));
            self->position[2] = *(f32 *)(center + 8) + 0.3f;
        } else if (coll_test_point(self->position, 6, 0, 0.3f) != 0) {
            f32 spark_size;
            s32 spark_dir;
            vars->motion[2] = PAL_SPEED(PER_SEC(1));
            self->position[2] = *(f32 *)(center + 8) + 0.3f;
            goal[0] = self->position[0] + math_random_float_range(-0.01f, 0.01f);
            goal[1] = self->position[1] + math_random_float_range(-0.01f, 0.01f);
            goal[2] = self->position[2] - 0.3f;
            spark_size = math_random_float_range(0.3f, 0.8f);
            spark_dir = math_random_int_below(2);
            if (spark_dir == 0)
                spark_dir--;
            vec_random_direction(step, 0.001f, 0.060000002f);
            step[2] = math_random_float_range(1.0f, 5.0f) * PAL_SPEED(PER_SEC(1));
            part_spawn_ground_effect(goal, spark_size * 0.1f, spark_size, 0x32, 0x7F007F7F, 0, spark_dir, step, PAL_ACCEL(0.002f), 0);
        }
    }
    coll_sweep_from_object(self, self->position, 0x4000000, 0.8f, 5.0f, 1.0f, 0, 1, 0);
    drone_update_timer(self);
}

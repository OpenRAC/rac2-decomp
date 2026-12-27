#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/render.h"
/* drone_update_pal, the PAL copy of drone_update: the same C, where rename drone_launcher_update_state becomes drone_launcher_update_state_pal; rename moby_turn_toward_target_l01 becomes moby_turn_toward_target_l01_pal; rename anim_start_blended becomes anim_start_blended_pal; rename moby_aim_at_target_offset becomes moby_aim_at_target_offset_pal; rename moby_turn_toward_target_and_step becomes moby_turn_toward_target_and_step_pal; rename-macro moby_set_anim_type_three becomes moby_set_anim_type_three_pal; rename drone_reset_to_idle becomes drone_reset_to_idle_pal; rename func_L11_00441A38 becomes moby_set_anim_type_three_pal. */
/* drone_update_pal: the Joba drone's state machine (patrol path, chase, grab, release, fall).
 * Own -G8 unit: the level gate g_hollow_world_l11 and g_drone_target_angle_a are $gp-relative, and its jump
 * table and float pool need a .rodata of their own.
 * The four spilled pointers (self+0x10, self+0xC0, self+0xF0, pv+0x1B0) are gcse reaching
 * registers; their stack slots follow gcse's hash-bucket order, which depends on the insn count
 * at gcse. The anim() and turn() helpers are inlined; written as helpers they give retail's count
 * (539 buckets) without changing any instruction.
 * Case 9's `height = 0.0f;` is the same construct as case 9 of the matched twin
 * blade_ball_update: it keeps case 9's tail apart from case 13's in jump2's cross-jumping.
 */
#include "structs/moby.h"
#include "pvars/joba_drone.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pal_frames.h"


typedef struct { VecQuad q; } Vec;

extern s32 g_hollow_world_l11 __attribute__((sda));
extern f32 g_drone_target_angle_a __attribute__((sda));
extern f32 g_drone_target_angle_b;
extern f32 g_drone_target_angle_c;
extern LevelPath *g_paths_l11[];

extern void anim_start_blended_pal(void *, int, int, int);
extern int coll_sweep_from_object(void *, void *, int, float, float, float, int, int, int);
extern int coll_test_hit_at_bone(void *, int, int, float, float, float, int, int, int);
extern int moby_turn_toward_target_and_step_pal(void *, void *, float);
extern char *part_spawn_ground_effect(void *, float, float, int, unsigned int, int, int, void *, float, int);
extern int moby_turn_toward_target_l01_pal(void *, void *);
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
void drone_update_pal(Moby *moby)
{
    f32 target_position[4];
    f32 work_point[4];
    f32 work_vector[4];
    f32 from_center[4];
    f32 basis[4][4];
    JobaDroneVars *vars;
    u8 *center;
    f32 target_distance;
    f32 goal_height;

    vars = moby->pvars;
    if (moby->state == 1)
        return;
    if (vars->mode != 0 && g_hollow_world_l11 == 0 && moby->state != 0xE && moby->state != 0xD)
        return;
    drone_launcher_update_state_pal(moby);
    if (vars->target != 0) {
        vec_copy(target_position, vars->target->position);
        fast_arc_tan(vars->target->position[0] - moby->position[0],
                      vars->target->position[1] - moby->position[1]);
    } else {
        *(Vec *)target_position = *(Vec *)&g_hero.motion;
        fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                      g_hero.motion.pos[1] - moby->position[1]);
    }
    target_distance = fast_vec_dist(moby->position, target_position);
    if (moby->state == 1)
        return;
    if (vars->mode != 0 && g_hollow_world_l11 == 0)
        return;
    center = 0;
    if ((s32)moby->parent != 0)
        center = arena_get_center_point(moby->parent);

    switch (moby->state) {
    case 3: {
        if (moby_enters_state(moby) != 0) {
            turn(moby, PAL_ACCEL(PER_SEC_SQ(100)), PAL_SPEED(PER_SEC(100)));
            moby->command = 0;
            moby->state_time = 0;
        }
        if (moby->command == 0 && moby->state_time > vars->delay) {
            moby->command = 1;
            break;
        }
        if (moby->command == 1) {
            if (arena_is_point_in_polygon(moby->parent, moby->position) != 0)
                moby_set_state(moby, 7, 3);
            moby_turn_toward_target_l01_pal(moby, arena_get_center_point(moby->parent));
        }
        break;
    }
    case 4:
        if (moby_enters_state(moby) != 0)
            moby->state_time = 0;
        if (moby->state_time < 0x16)
            break;
        anim(moby, 0, 4);
        moby_set_state(moby, 8, 3);
        break;
    case 7: {
        LevelPath *path;
        u8 *p;
        s32 i;
        s32 best;
        f32 d;
        f32 lim;

        if (vars->mode != 0)
            path = g_paths_l11[vars->second_path];
        else
            path = g_paths_l11[vars->path];
        if (moby_enters_state(moby) != 0) {
            p = path->points;
            best = 0;
            turn(moby, PAL_ACCEL(PER_SEC_SQ(100)), PAL_SPEED(PER_SEC(200)));
            vars->fly_height = math_random_float_range(1.0f, 3.0f);
            d = fast_vec_dist(moby->position, p);
            for (i = 0; i < path->count - 1; i++, p += 0x10) {
                f32 e = fast_vec_dist(moby->position, p);
                if (e < d) {
                    d = e;
                    best = i;
                }
            }
            vars->point_index = best;
            vars->goes_backwards = math_random_int_below(2);
        } else {
            qcopy(work_point, &path->points[vars->point_index]);
            if (vars->mode != 0) {
                FastVecSub(from_center, work_point, center);
                from_center[2] = 0.0f;
                vec_scale_to_length(from_center, from_center, 15.0f - vars->fly_height);
                work_point[0] = *(f32 *)center + from_center[0];
                work_point[1] = *(f32 *)(center + 4) + from_center[1];
            } else {
                work_point[2] = vars->fly_height + *(f32 *)(center + 8);
            }
            FastVecSub(work_vector, work_point, moby->position);
            lim = 2.0f;
            vec_scale_to_length(work_vector, work_vector, vars->speed);
            FastVecAdd(moby->position, moby->position, work_vector);
            if (vars->mode != 0)
                lim = 4.0f;
            if (vars->goes_backwards != 0) {
                if (fast_vec_dist(moby->position, work_point) < lim)
                    vars->point_index -= 1;
                if (vars->point_index < 0)
                    vars->point_index = path->count - 1;
            } else {
                if (fast_vec_dist(moby->position, work_point) < lim)
                    vars->point_index += 1;
                if (vars->point_index >= path->count)
                    vars->point_index = 0;
            }
            if (vars->point_index >= path->count - 6 && vars->speed >= PAL_SPEED(0.1f))
                vars->speed = vars->speed - PAL_ACCEL(0.0025f);
            light_moby_from_zones(moby);
            if (vars->mode != 0) {
                moby_aim_at_target_offset_pal(moby, work_point);
            } else {
                moby_turn_toward_target_and_step_pal(moby, work_point, vars->turn_speed);
                math_step_value_toward_target(&moby->position[2], &vars->move.velocity[2], vars->fly_height, PAL_ACCEL(PER_SEC_SQ(2)), PAL_ACCEL(PER_SEC_SQ(2)),
                              PAL_SPEED(PER_SEC(10)));
            }
        }
        if (vars->has_aimed != 0)
            moby_set_state(moby, 8, 3);
        break;
    }
    case 8: {
        s32 flag;
        if (moby_enters_state(moby) != 0)
            turn(moby, PAL_ACCEL(PER_SEC_SQ(40)), PAL_SPEED(PER_SEC(80)));
        flag = 0;
        if (vars->mode != 0) {
            if (4.0f < target_distance) {
                FastVecSub(work_point, target_position, moby->position);
                vec_scale_to_length(work_point, work_point, 10.0f);
                FastVecAdd(work_point, work_point, moby->position);
                moby_aim_at_target_offset_pal(moby, work_point);
            } else {
                moby_aim_at_target_offset_pal(moby, target_position);
            }
            flag = target_distance < 4.0f;
        } else {
            goal_height = *(f32 *)(center + 8) + 0.5f;
            math_step_value_toward_target(&moby->position[2], &vars->move.velocity[2], goal_height, 0.008f, PAL_ACCEL(PER_SEC_SQ(100)), PAL_SPEED(PER_SEC(10)));
            moby_turn_toward_target_and_step_pal(moby, target_position, vars->turn_speed);
            if (math_fabs(moby->position[2] - goal_height) < 0.1f &&
                vec_distance_xy(moby->position, g_hero.motion.pos) < 2.0f)
                flag = 1;
        }
        if (flag) {
            moby->state_time = 0;
            moby_set_state(moby, 10, -1);
        }
        coll_sweep_from_object(moby, moby->position, 1, 0.3f, (f32)((u8 *)vars)[0x34], 1.0f, 0, 1, 0);
        break;
    }
    case 9:
        if (moby_enters_state(moby) != 0)
            anim(moby, 2, 2);
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            anim(moby, 3, 4);
            moby_set_state(moby, 11, -1);
        }
        goal_height = 0.0f;
        break;
    case 11: {
        s32 i;
        f32 lim;
        if (moby_enters_behavior(moby) != 0) {
            turn(moby, PAL_ACCEL(PER_SEC_SQ(8)), PAL_SPEED(PER_SEC(4)));
            moby->state_time = 0;
        }
        moby->anim_speed = 1.75f;
        for (i = 0; i < 4; i++)
            coll_test_hit_at_bone(moby, i, 1, 0.5f, (f32)((u8 *)vars)[0x34], 1.0f, 0, 1, 0);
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
        if (vars->mode != 0) {
            moby_aim_at_target_offset_pal(moby, work_point);
        } else {
            math_step_value_toward_target(&moby->position[2], &vars->move.velocity[2], *(f32 *)(center + 8) + 0.5f, 0.008f, PAL_ACCEL(PER_SEC_SQ(100)),
                          PAL_SPEED(PER_SEC(10)));
            moby_turn_toward_target_l01_pal(moby, work_point);
        }
        if (g_hero.damage_source_moby == moby) {
            moby_set_state(moby, 12, -1);
            anim(moby, 4, 4);
            moby->anim_speed = 1.0f;
        }
        if (fast_vec_dist(moby->position, g_hero.motion.pos) > 4.0f && moby->state_time >= 0x65) {
            anim(moby, 5, 12);
            moby_set_state(moby, 4, -1);
            moby->anim_speed = 1.0f;
        }
        break;
    }
    case 12:
        if (!(moby->anim_flags & MOBY_ANIM_ENDED))
            break;
        anim(moby, 0, PAL_FRAMES(15));
        moby_set_state(moby, 8, -1);
        break;
    case 10:
        if (moby->state_time >= 0xc) {
            moby_set_state(moby, 9, -1);
            anim(moby, 2, 2);
            moby->anim_speed = 1.0f;
        }
        qcopy(work_point, moby->position);
        if (target_distance < 1.0f)
            coll_sweep_from_object(moby, work_point, 1, 0.3f, (f32)((u8 *)vars)[0x34], 1.0f, 0, 1, 0);
        break;
    case 13:
        qcopy_nc(work_point, moby->position);
        vars->move.velocity[2] = vars->move.velocity[2] - vars->move.gravity;
        FastVecAdd(moby->position, moby->position, vars->move.velocity);
        if (CollLine(work_point, moby->position, 0, moby, 0) == 0 && coll_test_point(moby->position, 4, moby, 0.3f) == 0 &&
            math_random_int_below(0x1E) != 0)
            break;
        coll_sweep_from_object(moby, moby->position, 0x10000, 0.5f, (f32)((u8 *)vars)[0x34], 1.0f, 0, 1, 0);
        if (vars->info.health > 0.0f) {
            moby_set_state(moby, 8, 3);
            anim(moby, 0, 4);
        } else if (vars->mode != 0 && math_random_int_below(2) == 0) {
            moby_set_state(moby, 14, -1);
        } else {
            moby_set_anim_type_three_pal(moby, 0, 1);
            drone_reset_to_idle_pal(moby);
        }
        break;
    case 14: {
        s32 j;
        u8 *t;
        f32 *spin_rates;
        if (moby_enters_state(moby) != 0) {
            t = arena_get_center_point(moby->parent);
            FastVecSub(vars->move.velocity, t, moby->position);
            vars->move.velocity[2] = 0.0f;
            vec_scale_to_length(vars->move.velocity, vars->move.velocity, math_random_float_range(3.0f, 5.0f) * PAL_SPEED(PER_SEC(1)));
            vars->mode = 0;
            for (j = 0; j < 3; j++) {
                spin_rates = vars->spin;
                spin_rates[j] = math_random_float_range(240.0f, 720.0f) * PAL_SPEED(DEG_PER_SEC(1));
                qcopy(basis[j], (u8 *)moby + 0xC0 + j * 0x10);
            }
            mat_get_euler_angles(basis, moby->rot);
            moby->flags &= ~MOBY_IS_TARGET;
        }
        vars->move.velocity[2] = vars->move.velocity[2] - vars->move.gravity;
        hero_set_control_motion_and_step(moby, vars->move.velocity);
        FastVecScale(vars->spin, vars->spin, 0.98f);
        *(VecQuad *)work_vector = 0;
        work_vector[2] = vars->info.aim_height;
        vec_copy(work_point, work_vector);
        moby_rotate_about_point(moby, work_point, vars->spin[0], vars->spin[1], vars->spin[2]);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        t = arena_get_center_point(moby->parent);
        if (moby->position[2] < *(f32 *)(t + 8) + 5.0f || math_random_int_below(0x1C2) == 0 ||
            moby->state_time >= 0x12D) {
            moby_set_anim_type_three_pal(moby, 0, -1);
            drone_reset_to_idle_pal(moby);
        }
        break;
    }
    }

    if (vars->mode != 0 && moby->behavior != 4) {
        f32 z = moby->position[2];
        FastVecSub(work_point, moby->position, center);
        work_point[2] = 0.0f;
        vec_scale_to_length(work_point, work_point, 14.3f);
        FastVecAdd(moby->position, work_point, center);
        moby->position[2] = z;
    }
    if (moby->state != 0xE) {
        *(f32 *)((u8 *)vars + 0x1B0) = math_move_angle_toward_target(vars->spin[0], g_drone_target_angle_a * 0.0003490659f, 0.0625f);
        *(f32 *)((u8 *)vars + 0x1B4) = math_move_angle_toward_target(vars->spin[1], g_drone_target_angle_b * 0.0003490659f, 0.0625f);
        vars->spin[2] = math_move_angle_toward_target(vars->spin[2], g_drone_target_angle_c * PAL_SPEED(DEG_PER_SEC(1)), 0.0625f);
        moby->rot[0] = FastAddRotations(moby->rot[0], vars->spin[0]);
        moby->rot[1] = FastAddRotations(moby->rot[1], vars->spin[1]);
        moby->rot[2] = FastAddRotations(moby->rot[2], vars->spin[2]);
    }
    if (center != 0 && vars->mode == 0 && moby->position[2] <= *(f32 *)(center + 8) + 0.4f) {
        if (moby->in_view == 0) {
            vars->move.velocity[2] = PAL_SPEED(PER_SEC(1));
            moby->position[2] = *(f32 *)(center + 8) + 0.3f;
        } else if (coll_test_point(moby->position, 6, 0, 0.3f) != 0) {
            f32 s;
            s32 n;
            vars->move.velocity[2] = PAL_SPEED(PER_SEC(1));
            moby->position[2] = *(f32 *)(center + 8) + 0.3f;
            work_point[0] = moby->position[0] + math_random_float_range(-0.01f, 0.01f);
            work_point[1] = moby->position[1] + math_random_float_range(-0.01f, 0.01f);
            work_point[2] = moby->position[2] - 0.3f;
            s = math_random_float_range(0.3f, 0.8f);
            n = math_random_int_below(2);
            if (n == 0)
                n--;
            vec_random_direction(work_vector, 0.001f, 0.060000002f);
            work_vector[2] = math_random_float_range(1.0f, 5.0f) * PAL_SPEED(PER_SEC(1));
            part_spawn_ground_effect(work_point, s * 0.1f, s, 0x32, 0x7F007F7F, 0, n, work_vector, PAL_ACCEL(0.002f), 0);
        }
    }
    coll_sweep_from_object(moby, moby->position, 0x4000000, 0.8f, 5.0f, 1.0f, 0, 1, 0);
    drone_update_timer(moby);
}

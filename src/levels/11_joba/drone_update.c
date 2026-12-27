#include "common.h"
#include "structs/path.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/animation.h"
#include "game/hero.h"
#include "game/render.h"
/* drone_update: the Joba drone's state machine (patrol path, chase, grab, release, fall).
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


typedef struct { VecQuad q; } Vec;

extern s32 g_hollow_world_l11 __attribute__((sda));
extern f32 g_drone_target_angle_a __attribute__((sda));
extern f32 g_drone_target_angle_b;
extern f32 g_drone_target_angle_c;
extern LevelPath *g_paths_l11[];

extern int coll_sweep_from_object(void *, void *, float, int, float, float, int, int, int);
extern int coll_test_hit_at_bone(void *, int, float, float, int, float, int, int, int);
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);
extern u8 *arena_get_center_point(u8 *);
extern int arena_is_point_in_polygon(u8 *, void *);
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
    moby_set_controller_speed_limits(self, rate, speed, DEG_PER_SEC(4), PER_SEC(DEG(360)));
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
    f32 *center;
    f32 target_distance;
    f32 goal_height;

    pvars = moby->pvars;
    if (moby->state == 1)
        return;
    if (pvars->mode != 0 && g_hollow_world_l11 == 0 && moby->state != 0xE && moby->state != 0xD)
        return;
    drone_launcher_update_state(moby);
    if (pvars->target != 0) {
        vec_copy(target_position, pvars->target->position);
        fast_arc_tan(pvars->target->position[0] - moby->position[0],
                      pvars->target->position[1] - moby->position[1]);
    } else {
        *(Vec *)target_position = *(Vec *)&g_hero.motion;
        fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                      g_hero.motion.pos[1] - moby->position[1]);
    }
    target_distance = fast_vec_dist(moby->position, target_position);
    if (moby->state == 1)
        return;
    if (pvars->mode != 0 && g_hollow_world_l11 == 0)
        return;
    center = 0;
    if ((s32)moby->parent != 0)
        center = arena_get_center_point(moby->parent);

    switch (moby->state) {
    case 3: {
        if (moby_enters_state(moby) != 0) {
            turn(moby, PER_SEC_SQ(100), PER_SEC(100));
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
            moby_turn_toward_target_l01(moby, arena_get_center_point(moby->parent));
        }
        break;
    }
    case 4:
        if (moby_enters_state(moby) != 0)
            moby->state_time = 0;
        if (moby->state_time < 0x1A)
            break;
        anim(moby, 0, 5);
        moby_set_state(moby, 8, 3);
        break;
    case 7: {
        LevelPath *path;
        u8 *p;
        s32 i;
        s32 best;
        f32 d;
        f32 lim;

        if (pvars->mode != 0)
            path = g_paths_l11[pvars->second_path];
        else
            path = g_paths_l11[pvars->path];
        if (moby_enters_state(moby) != 0) {
            p = path->points;
            best = 0;
            turn(moby, PER_SEC_SQ(100), PER_SEC(200));
            pvars->fly_height = math_random_float_range(1.0f, 3.0f);
            d = fast_vec_dist(moby->position, p);
            for (i = 0; i < path->count - 1; i++, p += 0x10) {
                f32 e = fast_vec_dist(moby->position, p);
                if (e < d) {
                    d = e;
                    best = i;
                }
            }
            pvars->point_index = best;
            pvars->goes_backwards = math_random_int_below(2);
        } else {
            qcopy(work_point, &path->points[pvars->point_index]);
            if (pvars->mode != 0) {
                FastVecSub(from_center, work_point, center);
                from_center[2] = 0.0f;
                vec_scale_to_length(from_center, from_center, 15.0f - pvars->fly_height);
                work_point[0] = center[0] + from_center[0];
                work_point[1] = center[1] + from_center[1];
            } else {
                work_point[2] = pvars->fly_height + center[2];
            }
            FastVecSub(work_vector, work_point, moby->position);
            lim = 2.0f;
            vec_scale_to_length(work_vector, work_vector, pvars->speed);
            FastVecAdd(moby->position, moby->position, work_vector);
            if (pvars->mode != 0)
                lim = 4.0f;
            if (pvars->goes_backwards != 0) {
                if (fast_vec_dist(moby->position, work_point) < lim)
                    pvars->point_index -= 1;
                if (pvars->point_index < 0)
                    pvars->point_index = path->count - 1;
            } else {
                if (fast_vec_dist(moby->position, work_point) < lim)
                    pvars->point_index += 1;
                if (pvars->point_index >= path->count)
                    pvars->point_index = 0;
            }
            if (pvars->point_index >= path->count - 6 && pvars->speed >= PER_SEC(6))
                pvars->speed = pvars->speed - 0.0025f;
            light_moby_from_zones(moby);
            if (pvars->mode != 0) {
                moby_aim_at_target_offset(moby, work_point);
            } else {
                moby_turn_toward_target_and_step(moby, work_point, pvars->turn_speed);
                math_step_value_toward_target(&moby->position[2], &pvars->move.velocity[2], pvars->fly_height, PER_SEC_SQ(2), PER_SEC_SQ(2),
                              PER_SEC(10));
            }
        }
        if (pvars->has_aimed != 0)
            moby_set_state(moby, 8, 3);
        break;
    }
    case 8: {
        s32 flag;
        if (moby_enters_state(moby) != 0)
            turn(moby, PER_SEC_SQ(40), PER_SEC(80));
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
            goal_height = center[2] + 0.5f;
            math_step_value_toward_target(&moby->position[2], &pvars->move.velocity[2], goal_height, PER_SEC_SQ(20), PER_SEC_SQ(100), PER_SEC(10));
            moby_turn_toward_target_and_step(moby, target_position, pvars->turn_speed);
            if (math_fabs(moby->position[2] - goal_height) < 0.1f &&
                vec_distance_xy(moby->position, g_hero.motion.pos) < 2.0f)
                flag = 1;
        }
        if (flag) {
            moby->state_time = 0;
            moby_set_state(moby, 10, -1);
        }
        coll_sweep_from_object(moby, moby->position, 0.3f, 1, (f32)((u8 *)pvars)[0x34], 1.0f, 0, 1, 0);
        break;
    }
    case 9:
        if (moby_enters_state(moby) != 0)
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
        if (moby_enters_behavior(moby) != 0) {
            turn(moby, PER_SEC_SQ(8), PER_SEC(4));
            moby->state_time = 0;
        }
        moby->anim_speed = 1.75f;
        for (k = 0; k < 4; k++)
            coll_test_hit_at_bone(moby, k, 0.5f, (f32)((u8 *)pvars)[0x34], 1, 1.0f, 0, 1, 0);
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
            math_step_value_toward_target(&moby->position[2], &pvars->move.velocity[2], center[2] + 0.5f, PER_SEC_SQ(20), PER_SEC_SQ(100),
                          PER_SEC(10));
            moby_turn_toward_target_l01(moby, work_point);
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
            coll_sweep_from_object(moby, work_point, 0.3f, 1, (f32)((u8 *)pvars)[0x34], 1.0f, 0, 1, 0);
        break;
    case 13:
        qcopy_nc(work_point, moby->position);
        pvars->move.velocity[2] = pvars->move.velocity[2] - pvars->move.gravity;
        FastVecAdd(moby->position, moby->position, pvars->move.velocity);
        if (CollLine(work_point, moby->position, 0, moby, 0) == 0 && coll_test_point(moby->position, 4, moby, 0.3f) == 0 &&
            math_random_int_below(0x1E) != 0)
            break;
        coll_sweep_from_object(moby, moby->position, 0.5f, 0x10000, (f32)((u8 *)pvars)[0x34], 1.0f, 0, 1, 0);
        if (pvars->info.health > 0.0f) {
            moby_set_state(moby, 8, 3);
            anim(moby, 0, 5);
        } else if (pvars->mode != 0 && math_random_int_below(2) == 0) {
            moby_set_state(moby, 14, -1);
        } else {
            moby_set_anim_type_three(moby, 0, 1);
            drone_reset_to_idle(moby);
        }
        break;
    case 14: {
        s32 j;
        u8 *t;
        f32 *spin_rates;
        if (moby_enters_state(moby) != 0) {
            t = arena_get_center_point(moby->parent);
            FastVecSub(pvars->move.velocity, t, moby->position);
            pvars->move.velocity[2] = 0.0f;
            vec_scale_to_length(pvars->move.velocity, pvars->move.velocity, math_random_float_range(3.0f, 5.0f) * PER_SEC(1));
            pvars->mode = 0;
            for (j = 0; j < 3; j++) {
                spin_rates = pvars->spin;
                spin_rates[j] = math_random_float_range(240.0f, 720.0f) * DEG_PER_SEC(1);
                qcopy(basis[j], (u8 *)moby + 0xC0 + j * 0x10);
            }
            mat_get_euler_angles(basis, moby->rot);
            moby->flags &= ~MOBY_IS_TARGET;
        }
        pvars->move.velocity[2] = pvars->move.velocity[2] - pvars->move.gravity;
        hero_set_control_motion_and_step(moby, pvars->move.velocity);
        FastVecScale(pvars->spin, pvars->spin, 0.98f);
        *(VecQuad *)work_vector = 0;
        work_vector[2] = pvars->info.aim_height;
        vec_copy(work_point, work_vector);
        moby_rotate_about_point(moby, work_point, pvars->spin[0], pvars->spin[1], pvars->spin[2]);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        t = arena_get_center_point(moby->parent);
        if (moby->position[2] < *(f32 *)(t + 8) + 5.0f || math_random_int_below(0x1C2) == 0 ||
            moby->state_time >= 0x12D) {
            moby_set_anim_type_three(moby, 0, -1);
            drone_reset_to_idle(moby);
        }
        break;
    }
    }

    /* While pvars->mode is set, the drone is held 14.3 units from the arena center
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
        *(f32 *)((u8 *)pvars + 0x1B0) = math_move_angle_toward_target(pvars->spin[0], g_drone_target_angle_a * 0.00029088825f, 0.0625f);
        *(f32 *)((u8 *)pvars + 0x1B4) = math_move_angle_toward_target(pvars->spin[1], g_drone_target_angle_b * 0.00029088825f, 0.0625f);
        pvars->spin[2] = math_move_angle_toward_target(pvars->spin[2], g_drone_target_angle_c * DEG_PER_SEC(1), 0.0625f);
        moby->rot[0] = FastAddRotations(moby->rot[0], pvars->spin[0]);
        moby->rot[1] = FastAddRotations(moby->rot[1], pvars->spin[1]);
        moby->rot[2] = FastAddRotations(moby->rot[2], pvars->spin[2]);
    }
    if (center != 0 && pvars->mode == 0 && moby->position[2] <= center[2] + 0.4f) {
        if (moby->in_view == 0) {
            pvars->move.velocity[2] = PER_SEC(1);
            moby->position[2] = center[2] + 0.3f;
        } else if (coll_test_point(moby->position, 6, 0, 0.3f) != 0) {
            f32 s;
            s32 n;
            pvars->move.velocity[2] = PER_SEC(1);
            moby->position[2] = center[2] + 0.3f;
            work_point[0] = moby->position[0] + math_random_float_range(-0.01f, 0.01f);
            work_point[1] = moby->position[1] + math_random_float_range(-0.01f, 0.01f);
            work_point[2] = moby->position[2] - 0.3f;
            s = math_random_float_range(0.3f, 0.8f);
            n = math_random_int_below(2);
            if (n == 0)
                n--;
            vec_random_direction(work_vector, 0.0008333334f, PER_SEC(3));
            work_vector[2] = math_random_float_range(1.0f, 5.0f) * PER_SEC(1);
            part_spawn_ground_effect(work_point, 0x3C, s * 0.1f, s, 0x7F007F7F, 0, n, work_vector, 0.002f, 0);
        }
    }
    coll_sweep_from_object(moby, moby->position, 0.8f, 0x4000000, 5.0f, 1.0f, 0, 1, 0);
    drone_update_timer(moby);
}

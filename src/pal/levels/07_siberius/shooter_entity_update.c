#include "common.h"
#include "structs/cuboid.h"
#include "structs/vector.h"
#include "structs/level_chunks.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/math.h"
#include "game/gameplay.h"
/* shooter_entity_update_pal, the PAL copy of shooter_entity_update: the same C, where the three
   math_random_int_range timers take the 50 Hz scale, the tests 300, 31 and 121 become 250, 26 and 101,
   the animation arguments 20 and 15 become 17 and 12, the literals 0.33333334f, 0.1f and
   0.0055555557f become 0.40000004f, 0.120000005f and 0.008f, and nine callees take their PAL
   names. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_shooter_entity.h"

/* Unknown-size SDA declarations retain the absolute macro address forms. */
extern int g_level_frame_count_l07[] __attribute__((sda));
extern LevelChunks g_level_chunks_l07 NOT_SDA;
extern float g_shooter_cam_distance __attribute__((sda)), g_shooter_cam_height __attribute__((sda));

extern Cuboid *g_cuboids_l07[] __attribute__((sda));
extern Vec4 g_zero_vector_l07 __attribute__((sda));

extern void shooter_entity_base_update_b_pal(void *);
extern void entity_spawn_death_effects_b_pal(void *);
extern void entity_tick_timers_ride_platform(void *);
extern void anim_start_blended_pal(void *, int, int, int);
extern void *part_spawn_spinning_effect_moby_pal(void *, void *, void *, int, void *, float);
extern int hero_adjust_jump_speed_to_target_pal(void *, float, float, float);
extern int moby_move_to_target_temp_limits_pal(void *, void *, int, float, float, float);
extern int moby_turn_toward_target_l01_pal(void *, void *);
extern int math_is_value_within_step_pal(void *, float);

/* Update the phase and behavior state, then run the common update pass. */
void shooter_entity_update_pal(Moby *object)
{
    SiberiusShooterEntityVars *vars = object->pvars;
    Moby *targetObject;
    float origin[4] __attribute__((aligned(16)));
    float targetPosition[4] __attribute__((aligned(16)));
    float direction[4] __attribute__((aligned(16)));
    float unitDirection[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float angle;
    int hitFlags;

    if (g_level_frame_count_l07[0] >= 2 && g_level_chunks_l07.current != vars->needed_cutscene) return;
    shooter_entity_base_update_b_pal(object);
    switch (object->behavior) {
    case SIBERIUS_SHOOTER_IS_CALM:
        if (vars->mood == 1) moby_set_state(object, SIBERIUS_SHOOTER_SIDESTEPS, SIBERIUS_SHOOTER_FIGHTS);
        else if (vars->was_hit) {
            moby_set_state(object, SIBERIUS_SHOOTER_STANDS_ALERT, SIBERIUS_SHOOTER_IS_ALERT);
            vars->was_hit = 0;
            if (vars->call_delay < 250) vars->call_delay = PAL_FRAMES(math_random_int_range(480, 600));
        }
        break;
    case SIBERIUS_SHOOTER_IS_ALERT:
        if (vars->mood == 1) moby_set_state(object, SIBERIUS_SHOOTER_SIDESTEPS, SIBERIUS_SHOOTER_FIGHTS);
        else if (vars->call_delay == 0) moby_set_state(object, SIBERIUS_SHOOTER_STANDS, SIBERIUS_SHOOTER_IS_CALM);
        break;
    case SIBERIUS_SHOOTER_FIGHTS:
        follow_camera_set_distance(0, g_shooter_cam_distance, 0.003f);
        follow_camera_set_height(g_shooter_cam_height, 0.003f);
        if (vars->mood != 1) {
            moby_set_state(object, SIBERIUS_SHOOTER_STANDS_ALERT, SIBERIUS_SHOOTER_IS_ALERT);
            vars->call_delay = PAL_FRAMES(math_random_int_range(580, 600));
        }
        break;
    case SIBERIUS_SHOOTER_WAS_HIT:
        hitFlags = moby_dispatch_action_by_kind(object, &vars->reaction.fade.timer);
        if (hitFlags & 1) {
            entity_spawn_death_effects_b_pal(object);
            DeleteMoby(object);
            return;
        }
        if (hitFlags & 2) {
            if (vars->mood == 1) moby_set_state(object, SIBERIUS_SHOOTER_SIDESTEPS, SIBERIUS_SHOOTER_FIGHTS);
            else {
                moby_set_state(object, SIBERIUS_SHOOTER_STANDS_ALERT, SIBERIUS_SHOOTER_IS_ALERT);
                vars->call_delay = PAL_FRAMES(math_random_int_range(580, 600));
            }
        }
    }
    switch (object->state) {
    case SIBERIUS_SHOOTER_STANDS:
        if (flag_set_first_pending(object) && object->next_seq != 2) anim_start_blended_pal(object, 2, 0, 17);
        break;
    case SIBERIUS_SHOOTER_STANDS_ALERT:
        if (flag_set_first_pending(object) && object->next_seq != 5) anim_start_blended_pal(object, 5, 0, 17);
        break;
    case SIBERIUS_SHOOTER_SHOOTS:
        if (flag_set_first_pending(object) && object->next_seq != 20) anim_start_blended_pal(object, 20, 0, 17);
        if (math_is_value_within_step_pal(object, 17.0f)) {
            moby_transform_joint_to_world(object, 4, origin);
            targetObject = (void *)vars->aim.moby;
            if (targetObject == g_hero.moby) {
                qcopy(targetPosition, g_hero.motion.near_ground_point);
                if (vars->platform) {
                    moby_transform_point_by_attachment(object, vars->platform, targetPosition, axis);
                    FastVecAdd(targetPosition, targetPosition, axis);
                }
            } else if (targetObject) {
                qcopy(targetPosition, targetObject->position);
                targetPosition[2] += targetObject->bsphere[3] * 0.0009765625f;
            } else qcopy(targetPosition, vars->aim.position);
            FastVecSub(unitDirection, targetPosition, origin);
            vec_scale_to_length(unitDirection, unitDirection, 1.0f);
            angle = FastVecDot(object->rot_rows, unitDirection);
            if (angle < FastCos(0.34906587f)) {
                FastVecSub(delta, targetPosition, origin);
                qcopy(direction, object->rot_rows);
                FastVecCross(axis, object->rot_rows, delta);
                math_apply_axis_rotation_to_quat(direction, direction, axis, -0.34906587f);
            } else FastVecSub(direction, targetPosition, origin);
            vec_scale_to_length(direction, direction, PAL_SPEED(PER_SEC(20)));
            part_spawn_spinning_effect_moby_pal(object, direction, origin, 0, vars->platform, (float)vars->info.damage);
        } else if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (math_random_int_below(2) ||
                FastDiffRots(object->rot[2],
                    fast_arc_tan(g_hero.motion.pos[0] - object->position[0],
                                  g_hero.motion.pos[1] - object->position[1])) > 0.34906587f)
                moby_set_state(object, SIBERIUS_SHOOTER_SIDESTEPS, -1);
            else moby_set_state(object, SIBERIUS_SHOOTER_PAUSES, -1);
        }
        break;
    case SIBERIUS_SHOOTER_PAUSES:
        if (flag_set_first_pending(object) && object->next_seq != 14) anim_start_blended_pal(object, 14, 0, 17);
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, SIBERIUS_SHOOTER_SHOOTS, -1);
        break;
    case SIBERIUS_SHOOTER_SIDESTEPS:
        if (flag_set_first_pending(object)) {
            if (object->next_seq != 7) anim_start_blended_pal(object, 7, 0, 12);
            angle = fast_arc_tan(g_hero.motion.pos[0] - object->position[0],
                                  g_hero.motion.pos[1] - object->position[1]);
            vars->idle_heading = FastAddRotations(angle, math_random_signed_float_range(45.0f, 100.0f) * DEG(1));
        }
        moby_move_to_target_temp_limits_pal(object, &g_zero_vector_l07, vars->move.flags | 0x10,
                         vars->idle_heading, -1.0f, -1.0f);
        moby_start_effect_from_entry(object,
            fast_arc_tan(vars->aim.position[0] - object->position[0],
                          vars->aim.position[1] - object->position[1]));
        if (vars->move.blocked_frames >= 26 || object->state_time >= 101) moby_set_state(object, SIBERIUS_SHOOTER_SHOOTS, -1);
        break;
    case SIBERIUS_SHOOTER_WAITS_FOR_GROUP:
        if (!moby_count_group_not_in_state(vars->watched_group, -1) ||
            vars->info.health < (float)vars->info.max_health)
            moby_set_state(object, SIBERIUS_SHOOTER_GETS_UP, -1);
        break;
    case SIBERIUS_SHOOTER_GETS_UP:
        if (flag_set_first_pending(object) && object->next_seq != 1) anim_start_blended_pal(object, 1, 0, 2);
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            if (vars->cuboid_index == -1 || vars->mount_index == -1) moby_set_state(object, SIBERIUS_SHOOTER_SHOOTS, SIBERIUS_SHOOTER_FIGHTS);
            else moby_set_state(object, SIBERIUS_SHOOTER_RUNS_TO_MOUNT, -1);
        }
        break;
    case SIBERIUS_SHOOTER_RUNS_TO_MOUNT:
        if (flag_set_first_pending(object) && object->next_seq != 10) anim_start_blended_pal(object, 10, 0, 2);
        follow_camera_set_distance(0, g_shooter_cam_distance, 0.003f);
        follow_camera_set_height(g_shooter_cam_height, 0.003f);
        FastVecSub(origin, object->position, g_cuboids_l07[0][vars->cuboid_index].position);
        matrix_mul_vec3(origin, origin, g_cuboids_l07[0][vars->cuboid_index].inverse[0]);
        origin[0] = 0.5f;
        matrix_mul_vec3(origin, origin, &g_cuboids_l07[0][vars->cuboid_index]);
        FastVecAdd(origin, origin, g_cuboids_l07[0][vars->cuboid_index].position);
        moby_turn_toward_target_l01_pal(object, origin);
        if (IsPointInCuboid(object->position, vars->cuboid_index)) {
            FastVecSub(targetPosition, object->position, g_cuboids_l07[0][vars->cuboid_index].position);
            matrix_mul_vec3(targetPosition, targetPosition, g_cuboids_l07[0][vars->cuboid_index].inverse[0]);
            targetPosition[0] = math_random_float_range(0.0f, 1.0f);
            matrix_mul_vec3(targetPosition, targetPosition, &g_cuboids_l07[0][vars->mount_index]);
            FastVecAdd(targetPosition, targetPosition, g_cuboids_l07[0][vars->mount_index].position);
            moby_aim_move_record_at_target(object, targetPosition, 0.120000005f, 0.008f);
            moby_set_state(object, SIBERIUS_SHOOTER_JUMPS, -1);
        }
        break;
    case SIBERIUS_SHOOTER_JUMPS:
        if (flag_set_first_pending(object) && object->next_seq != 4) anim_start_blended_pal(object, 4, 0, 2);
        hero_adjust_jump_speed_to_target_pal(object, 1.0f, 8.0f, 12.5f);
        follow_camera_set_distance(0, g_shooter_cam_distance, 0.003f);
        follow_camera_set_height(g_shooter_cam_height, 0.003f);
        vars->reaction.min_height = object->position[2]-3.0f;
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            angle = FastDiffRots(object->rot[2],
                fast_arc_tan(vars->aim.position[0] - object->position[0],
                              vars->aim.position[1] - object->position[1]));
            if (angle < 0.17453294f) moby_set_state(object, SIBERIUS_SHOOTER_SHOOTS, SIBERIUS_SHOOTER_FIGHTS);
            else moby_set_state(object, SIBERIUS_SHOOTER_SIDESTEPS, SIBERIUS_SHOOTER_FIGHTS);
        }
        break;
    }
    entity_tick_timers_ride_platform(object);
}

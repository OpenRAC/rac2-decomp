#include "common.h"
#include "structs/moby.h"
#include "pvars/brawler_legs.h"
#include "structs/camera_view.h"

/* func_L02_003D9728: state handler of a Maktar walker: ten-state switch, footstep and
 * impact camera shakes (D_L02_001BA3C0), beam pursuit. */
extern int g_moby_l02_pool;
extern int g_brawler_target_position __attribute__((sda));
extern CameraShake g_camera_l02_state;
extern float vec_distance_xy(void *, void *);
extern float fast_arc_tan(float, float);
extern float moby_get_anim_value(char *);
extern void moby_set_controller_speed_limits(char *, float, float, float, float);
extern int moby_step_at_own_position_factor(char *, float);
extern float vec_step_toward_target_limited(void *, void *, float);
extern int arena_get_state_word(void *);
extern float *arena_get_camera_point(void *);
extern int coll_point_inside_record_volume(void *, void *);
extern int moby_l01_turn_toward_target(char *, void *);
extern void euler_rotation_basis(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int moby_start_effect_from_entry(char *, float);
extern float FastNormalizeAngle(float);
extern void turret_spawn_beam_hits(char *);
extern float ApproachValue(float *, float, float);

/* Makes the walker move and shake the camera with its footsteps and impacts, based on its current walking mode. */
void walker_boss_update_movement_shake(Moby *moby) {
    float jointBefore[4];
    float jointAfter[4];
    float moveDelta[4];
    BrawlerLegsVars *vars = moby->pvars;
    float *targetPos = vars->target_position;
    float distance = vec_distance_xy(moby->position, targetPos);
    float heading = fast_arc_tan(targetPos[0] - moby->position[0], targetPos[1] - moby->position[1]);
    float animFrame = moby_get_anim_value(moby);
    char *legsMoby = (char *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + g_moby_l02_pool);
    int savedValue = *(int *)(legsMoby + 0x98);
    unsigned int walkMode;
    float pursuitSpeed;
    *(int *)(legsMoby + 0x98) = 0;
    moby_set_controller_speed_limits(moby, 0.0016666667f, 0.05166667f, 0.003490659f, 0.10471977f);
    walkMode = moby->seq;
    switch (walkMode) {
    case 0:
    if (moby->state != 4)
        moby_step_at_own_position_factor(moby, moby->rot[2]);
    else
        vec_step_toward_target_limited(moby->position, &g_brawler_target_position, 0.16666667f);
    break;
    case 1:
    if (coll_point_inside_record_volume(moby->position, arena_get_state_word(moby->parent)))
        moby_l01_turn_toward_target(moby, targetPos);
    else
        moby_l01_turn_toward_target(moby, arena_get_camera_point(moby->parent));
    if ((animFrame > 0.0f && animFrame < 2.0f) || (animFrame > 15.0f && animFrame < 17.0f) ||
        (animFrame > 30.0f && animFrame < 32.0f) || (animFrame > 45.0f && animFrame < 47.0f)) {
        g_camera_l02_state.shake = 0.05f;
        g_camera_l02_state.shake_duration = 15;
        g_camera_l02_state.shake_timer = 0;
    }
    break;
    case 2:
    if (animFrame > 12.0f && animFrame < 25.0f) {
        moby_transform_joint_to_world(moby, 4, jointBefore);
        moby_step_at_own_position_factor(moby, heading);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        moby_transform_joint_to_world(moby, 4, jointAfter);
        FastVecSub(moveDelta, jointBefore, jointAfter);
        FastVecAdd(moby->position, moby->position, moveDelta);
    } else if (animFrame > 42.0f && animFrame < 55.0f) {
        moby_transform_joint_to_world(moby, 8, jointBefore);
        moby_step_at_own_position_factor(moby, heading);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        moby_transform_joint_to_world(moby, 8, jointAfter);
        FastVecSub(moveDelta, jointBefore, jointAfter);
        FastVecAdd(moby->position, moby->position, moveDelta);
    }
    if ((animFrame > 0.0f && animFrame < 2.0f) || (animFrame > 29.0f && animFrame < 31.0f)) {
        g_camera_l02_state.shake = 0.1f;
        g_camera_l02_state.shake_duration = 15;
        g_camera_l02_state.shake_timer = 0;
    }
    break;
    case 3:
        if (animFrame < 23.0f)
            break;
    case 4:
    moby_start_effect_from_entry(moby, fast_arc_tan(vars->move.velocity[0], vars->move.velocity[1]));
    vars->move.velocity[2] -= vars->move.gravity;
    FastVecAdd(moby->position, moby->position, vars->move.velocity);
    break;
    case 5:
    if (animFrame > 3.0f && animFrame < 5.0f) {
        g_camera_l02_state.shake = 0.4f;
        g_camera_l02_state.shake_duration = 25;
        g_camera_l02_state.shake_timer = 0;
    }
    break;
    case 6:
    if (animFrame > 20.0f && animFrame < 22.0f) {
        g_camera_l02_state.shake = 0.2f;
        g_camera_l02_state.shake_duration = 25;
        g_camera_l02_state.shake_timer = 0;
    }
    break;
    case 7:
    if ((unsigned int)(moby->state - 10) >= 2) {
        moby->rot[2] += ((vars->info.health / (float)vars->info.max_health) * -90.0f + 160.0f) * 0.00029088825f;
        moby->rot[2] = FastNormalizeAngle(moby->rot[2]);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        turret_spawn_beam_hits(moby);
        if (distance > 12.0f && moby->state != 10) {
            if (coll_point_inside_record_volume(moby->position, arena_get_state_word(moby->parent))) {
                pursuitSpeed = ((vars->info.health / (float)vars->info.max_health) * -2.2f + 3.0f) * 0.016666668f;
                ApproachValue(moby->position, targetPos[0], pursuitSpeed);
                ApproachValue(&moby->position[1], targetPos[1], pursuitSpeed);
            } else {
                ApproachValue(moby->position, arena_get_camera_point(((void *)moby->parent))[0], 0.33333334f);
                ApproachValue(&moby->position[1], arena_get_camera_point(((void *)moby->parent))[1], 0.33333334f);
            }
        }
    }
    break;
    case 8:
    if (animFrame > 30.0f && animFrame < 32.0f) {
        g_camera_l02_state.shake = 0.2f;
        g_camera_l02_state.shake_duration = 25;
        g_camera_l02_state.shake_timer = 0;
    }
    case 9:
        break;
    }
    if (moby->position[2] < arena_get_camera_point(((void *)moby->parent))[2])
        moby->position[2] = arena_get_camera_point(((void *)moby->parent))[2];
    *(int *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + g_moby_l02_pool + 0x98) = savedValue;
}

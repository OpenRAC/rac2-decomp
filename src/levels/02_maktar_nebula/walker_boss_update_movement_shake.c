#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/brawler_legs.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "structs/camera.h"

/* walker_boss_update_movement_shake: state handler of a Maktar walker: ten-state switch, footstep and
 * impact camera shakes (g_camera_l02_state), beam pursuit. */
extern int g_moby_l02_pool;
extern int g_brawler_target_position __attribute__((sda));
extern CameraSystem g_camera_l02_state;
extern int arena_get_state_word(void *);
extern float *arena_get_camera_point(void *);
extern void turret_spawn_beam_hits(char *);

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
    BrawlerLegsVars *legsMoby = (char *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + g_moby_l02_pool);
    int savedValue = legsMoby->move.body_turns[0];
    unsigned int walkMode;
    float pursuitSpeed;
    legsMoby->move.body_turns[0] = 0;
    moby_set_controller_speed_limits(moby, PER_SEC_SQ(6), PER_SEC(3.1f), DEG(0.2f), PER_SEC(DEG(360)));
    walkMode = moby->seq;
    switch (walkMode) {
    case 0:
    if (moby->state != 4)
        moby_step_at_own_position_factor(moby, moby->rot[2]);
    else
        vec_step_toward_target_limited(moby->position, &g_brawler_target_position, PER_SEC(10));
    break;
    case 1:
    if (coll_point_inside_record_volume(moby->position, arena_get_state_word(moby->parent)))
        moby_l01_turn_toward_target(moby, targetPos);
    else
        moby_l01_turn_toward_target(moby, arena_get_camera_point(moby->parent));
    if ((animFrame > 0.0f && animFrame < 2.0f) || (animFrame > 15.0f && animFrame < 17.0f) ||
        (animFrame > 30.0f && animFrame < 32.0f) || (animFrame > 45.0f && animFrame < 47.0f)) {
        g_camera_l02_state.shake[0].amplitude = 0.05f;
        g_camera_l02_state.shake[0].frames = 15;
        g_camera_l02_state.shake[0].frames_max = 0;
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
        g_camera_l02_state.shake[0].amplitude = 0.1f;
        g_camera_l02_state.shake[0].frames = 15;
        g_camera_l02_state.shake[0].frames_max = 0;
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
        g_camera_l02_state.shake[0].amplitude = 0.4f;
        g_camera_l02_state.shake[0].frames = 25;
        g_camera_l02_state.shake[0].frames_max = 0;
    }
    break;
    case 6:
    if (animFrame > 20.0f && animFrame < 22.0f) {
        g_camera_l02_state.shake[0].amplitude = 0.2f;
        g_camera_l02_state.shake[0].frames = 25;
        g_camera_l02_state.shake[0].frames_max = 0;
    }
    break;
    case 7:
    if ((unsigned int)(moby->state - 10) >= 2) {
        moby->rot[2] += ((vars->info.health / (float)vars->info.max_health) * -90.0f + 160.0f) * DEG_PER_SEC(1);
        moby->rot[2] = FastNormalizeAngle(moby->rot[2]);
        euler_rotation_basis(moby->rot_rows, moby->rot);
        turret_spawn_beam_hits(moby);
        if (distance > 12.0f && moby->state != 10) {
            if (coll_point_inside_record_volume(moby->position, arena_get_state_word(moby->parent))) {
                pursuitSpeed = ((vars->info.health / (float)vars->info.max_health) * -2.2f + 3.0f) * PER_SEC(1);
                ApproachValue(moby->position, targetPos[0], pursuitSpeed);
                ApproachValue(&moby->position[1], targetPos[1], pursuitSpeed);
            } else {
                ApproachValue(moby->position, arena_get_camera_point(((void *)moby->parent))[0], PER_SEC(20));
                ApproachValue(&moby->position[1], arena_get_camera_point(((void *)moby->parent))[1], PER_SEC(20));
            }
        }
    }
    break;
    case 8:
    if (animFrame > 30.0f && animFrame < 32.0f) {
        g_camera_l02_state.shake[0].amplitude = 0.2f;
        g_camera_l02_state.shake[0].frames = 25;
        g_camera_l02_state.shake[0].frames_max = 0;
    }
    case 9:
        break;
    }
    if (moby->position[2] < arena_get_camera_point(((void *)moby->parent))[2])
        moby->position[2] = arena_get_camera_point(((void *)moby->parent))[2];
    *(int *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + g_moby_l02_pool + 0x98) = savedValue;
}

#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/math.h"

extern char g_cam_aim_up_axis[];

/* Turns the camera smoothly to look at the hero's position, then rebuilds the camera's other two direction vectors. */
void cam_aim_at_hero(Camera *camera) {
    TargetCameraState *vars = camera->state_buf;
    float *view_turn = &vars->view_turn;
    TargetCameraFollow *follow = &vars->follow;
    float aim_point[4] __attribute__((aligned(16)));
    float aim_dir[4] __attribute__((aligned(16)));
    float turn_axis[4] __attribute__((aligned(16)));
    float scale, aim_angle;

    qcopy(aim_point, g_hero.motion.pos);
    aim_point[2] += follow->look_height;
    FastVecSub(aim_dir, aim_point, camera->pos);
    vec_scale_to_length(aim_dir, aim_dir, 1.0f);
    aim_angle = (PI / 2) - FastArcSin(FastVecDot(aim_dir, camera));
    if (g_hero.state.current == HERO_STATE_GRAPPLE_PULL) {
        *view_turn = *view_turn + 0.017f;
        if (1.0f < *view_turn)
            *view_turn = 1.0f;
        scale = aim_angle * *view_turn;
    } else {
        scale = math_step_spring_damper_stored(view_turn, 0.0f, aim_angle, 0.02f, 0.175f, 0.0f);
    }
    FastVecCross(turn_axis, aim_dir, camera->type_data);
    math_apply_axis_rotation_to_quat(camera, camera->type_data, turn_axis, scale);
    vec_scale_to_length(camera->type_data, camera, 1.0f);
    qcopy(camera, camera->type_data);
    FastVecCross(camera->basis[1], camera, g_cam_aim_up_axis);
    vec_scale_to_length(camera->basis[1], camera->basis[1], 1.0f);
    FastVecCross(camera->basis[2], camera->basis[1], camera);
}

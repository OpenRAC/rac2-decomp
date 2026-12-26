#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/hero.h"

extern char g_camera_move_state[];
extern Hero g_camera_player;
extern float g_cam_ease_speed_a_min __attribute__((sda)), g_cam_ease_speed_b_min __attribute__((sda));
extern float g_cam_ease_speed_a_max __attribute__((sda)), g_cam_ease_speed_b_max __attribute__((sda));
extern float FastVecDot(void *, void *);
extern float math_fabs(float);
extern void follow_camera_set_distance(int, float, float);
/* Picks the follow camera's easing speeds, slowing the movement when the hero is facing toward the camera. */
void cam_follow_get_ease_speeds(char *obj, float *out1, float *out2)
{
    FollowCameraState *base = *(char **)(obj + 112);
    FollowCameraControl *state = &base->control;
    FollowCameraOrbit *movement = &base->orbit;
    CameraFollow *camera = g_camera_move_state;
    float blend, target, value;
    if (!state->no_pull_back && ((state->pull_back_frames && camera->side_dist==0.0f &&
         FastVecDot(((char *)g_camera_player.moby)+192,obj)<=-0.3f) ||
        (math_fabs(camera->side_dist)>0.0001f &&
         FastVecDot(camera->hero_delta_side,obj)<=-0.3f))) {
        state->pull_back_frames=120;
        blend=camera->side_dist*14.285699844360352f;
        if (blend>1.0f) blend=1.0f;
        target = g_camera_player.vehicle_mode==1 ? 4.0f : state->pull_back_goal;
        value=movement->rest_distance+(target-movement->rest_distance)*blend;
        if (value>state->pull_back) state->pull_back=value;
        follow_camera_set_distance(0,state->pull_back,0.003000000026077032f);
        *out1=g_cam_ease_speed_a_min+(g_cam_ease_speed_a_max-g_cam_ease_speed_a_min)*blend;
        *out2=g_cam_ease_speed_b_min+(g_cam_ease_speed_b_max-g_cam_ease_speed_b_min)*blend;
    } else {
        if (state->pull_back_frames) {
            state->pull_back_frames=0;
            state->pull_back=movement->rest_distance;
        }
        if (g_camera_player.state.current==132) {
            *out1=0.04f;
            *out2=0.2f;
        } else {
            *out1=g_cam_ease_speed_a_min;
            *out2=g_cam_ease_speed_b_min;
        }
    }
}

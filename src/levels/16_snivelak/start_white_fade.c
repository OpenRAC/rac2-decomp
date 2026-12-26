#include "common.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l16_state;

/* Starts the shared transition once, storing how fast it should step. */
void start_white_fade_l16(s32 mode, f32 first_duration, f32 second_duration) {
    if (g_camera_l16_state.follow.white_fade_goal == 0.0f) {
        g_camera_l16_state.follow.white_fade_hold = mode;
        g_camera_l16_state.follow.white_fade_goal = 1.0f;
        g_camera_l16_state.follow.white_fade_rate = 1.0f / first_duration;
        g_camera_l16_state.follow.white_fade_back_rate = 1.0f / second_duration;
    }
}

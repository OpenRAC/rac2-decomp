#include "common.h"
#include "structs/camera.h"
extern CameraSystem g_camera;
/* Starts a timer that runs for the given time, unless one is already running. */
void timer_start_countdown(int new_mode, float duration) {
    CameraSystem *state = &g_camera;
    if (state->follow.black_fade_goal == 0.0f) {
        state->follow.black_fade_hold = new_mode;
        state->follow.black_fade_goal = 1.0f;
        state->follow.black_fade_rate = 1.0f / duration;
    }
}

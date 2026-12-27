#include "common.h"
typedef struct { char pad0[0x268]; float rate; float progress; int mode; } TimerCountdownState;
extern TimerCountdownState g_camera;
/* Starts a timer that runs for the given time, unless one is already running. */
void timer_start_countdown(int new_mode, float duration) {
    TimerCountdownState *state = &g_camera;
    if (state->progress == 0.0f) {
        state->mode = new_mode;
        state->progress = 1.0f;
        state->rate = 1.0f / duration;
    }
}

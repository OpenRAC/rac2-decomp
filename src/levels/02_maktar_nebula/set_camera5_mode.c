#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"

extern char g_camera_script_state[];


extern int cam_compute_direction_angles(void *, void *, void *);

/* The levels' short form of the camera mode change func_00335438 (src/game/animation/set_camera5_pose.c):
   mode 3 restarts the transition from D_00189EA0, modes 2 and 3 set its duration. */
void SetCamera5Mode(int mode, int duration)
{
    char *g = g_camera_script_state;
    Camera *camera = *(char **)(g + 0x190);
    PoseCameraState *state = camera->state_buf;
    PoseCameraMove *transition = &state->move;

    camera->mode = mode;
    switch (mode) {
    case 3:
        qcopy(state->move.center, g_hero.motion.pos);
        cam_compute_direction_angles(state->move.polar, g + 0x140, g_hero.motion.pos);
        /* fall through */
    case 2:
        transition->frames = duration;
        state->move.frames_left = duration;
        break;
    }
}

#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"

extern CameraSystem g_camera_l00;

extern CameraDef *g_camera_defs_l00;

/* Tries to claim the camera request slot. A new request wins if the current owner has a lower priority; returns -1 if the camera is not in the normal mode. */
int cam_claim_request_slot(Camera *request)
{
    Camera *camera = g_camera_l00.current;
    FollowCameraState *state;
    Camera *current;

    if (camera->id != 0) {
        return -1;
    }
    state = camera->state_buf;
    current = state->control.volume;
    if (current == 0) {
        state->control.volume = (s32)request;
        return 1;
    }
    if (current == request) {
        return 1;
    }
    if (g_camera_defs_l00[current->def_index].info->priority <
        g_camera_defs_l00[request->def_index].info->priority) {
        state->control.volume = (s32)request;
        return 1;
    }
    return 0;
}

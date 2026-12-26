#include "common.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "structs/camera.h"

/* The 128-bit integer mode is what reaches retail's lq/sq copies. */

extern Camera *g_camera_state_ptr;

#define CAMERA_ID_POSE 5     /* held at a pose by scripts (PoseCameraState) */

/* Copies the caller's position into the current object's position slot. */
/* rac1-decomp src/overlays/shared/camera_modes_and_scripts.c: set_camera_rotation() */
void cam_set_state_rotation(char *rotation) {
    Camera *current = g_camera_state_ptr;
    Camera *camera;
    if (current->id != CAMERA_ID_POSE)
        camera = (Camera *)cam_find_record(CAMERA_ID_POSE);
    else
        camera = current;
    qcopy(&((PoseCameraState *)camera->state_buf)->goal.rot, rotation);
}

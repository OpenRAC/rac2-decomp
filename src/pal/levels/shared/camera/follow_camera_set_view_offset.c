#include "common.h"
#include "pal_units.h"

#include "structs/moby.h"
#include "structs/camera.h"
extern CameraSystem g_camera_l00;

/* Stores one float and two scaled by an arcsecond-sized constant into the block at +32. */
void follow_camera_set_view_offset_pal(float distance, float low, float high)
{
    Camera *camera = (char *)g_camera_l00.current;

    if (camera->id == 0) {
        FollowCameraState *state = camera->state_buf;
        FollowCameraView *block = &state->view;

        block->side_offset = distance;
        block->yaw_limit = low * PAL_ACCEL(DEG_PER_SEC_SQ(1));
        block->pitch_limit = high * PAL_ACCEL(DEG_PER_SEC_SQ(1));
    }
}

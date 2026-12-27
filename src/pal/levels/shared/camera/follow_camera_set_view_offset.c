#include "common.h"
#include "pal_units.h"

#include "structs/moby.h"
#include "structs/camera.h"
extern CameraSystem g_camera_l00;

/* Stores one float and two scaled by an arcsecond-sized constant into the block at +32. */
void follow_camera_set_view_offset_pal(float value, float low, float high)
{
    Camera *camera = (char *)g_camera_l00.current;

    if (camera->id == 0) {
        FollowCameraState *vars = camera->state_buf;
        FollowCameraView *limits = &vars->view;

        limits->side_offset = value;
        limits->yaw_limit = low * PAL_ACCEL(DEG_PER_SEC_SQ(1));
        limits->pitch_limit = high * PAL_ACCEL(DEG_PER_SEC_SQ(1));
    }
}

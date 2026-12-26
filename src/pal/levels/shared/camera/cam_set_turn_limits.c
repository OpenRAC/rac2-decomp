#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
extern char *g_follow_camera_object;
extern char *g_follow_camera_object;

/* Stores one float and two scaled by an arcsecond-sized constant into the block at +32. */
void follow_camera_set_view_offset_pal(float value, float low, float high)
{
    Camera *camera = g_follow_camera_object;

    if (camera->id == 0) {
        FollowCameraState *vars = camera->state_buf;
        FollowCameraView *limits = &vars->view;

        limits->side_offset = value;
        limits->yaw_limit = low * 6.981318e-06f;
        limits->pitch_limit = high * 6.981318e-06f;
    }
}


#include "common.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "structs/camera.h"

/* The 128-bit integer mode is what reaches retail's lq/sq copies. */

extern Camera *g_camera_state_ptr;

/* Copies the caller's position into the current object's position slot. */
void cam_set_state_rotation(VecQuad *position)
{
    Camera *obj = g_camera_state_ptr;
    Camera *target = (obj->id == 5) ? obj : cam_find_record(5);
    VecQuad *dst = (VecQuad *)(target->state_buf + 0x90);

    *dst = *position;
}

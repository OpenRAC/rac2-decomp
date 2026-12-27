#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/camera.h"
#include "game/animation.h"
/* Copies the object's quad at +0x10 into v and runs it through FastVecAdd with t
   (vec_scale_to_length of +0xE0 and the $gp float) and FastVecSub with +0xC0, copies +0xF0
   into w, then passes v and w to SetCamera5Pose, or to object_copy_vector_to_selected and cam_set_state_rotation
   when the +0x86 short of g_camera_state_ptr_l01's object is 5. */
#include "structs/vector.h"

extern f32 g_vehicle_beam_offset_length __attribute__((sda));
extern CameraSystem g_camera_l01 __attribute__((nosda));

/* Works out a point in front of the object and a second point, then draws a line or beam between them. */
void gfx_draw_vehicle_beam(Moby *object)
{
    VecQuad start[1];
    VecQuad end[1];
    VecQuad offset[1];

    qcopy(start, object->position);
    vec_scale_to_length(offset, object->rot_rows[2], g_vehicle_beam_offset_length);
    FastVecAdd(start, start, offset);
    FastVecSub(start, start, object->rot_rows);
    qcopy(end, object->rot);
    if (*(s16 *)((u8 *)g_camera_l01.current + 0x86) != 5) {
        SetCamera5Pose(start, end, 0, 0, 0);
    } else {
        object_copy_vector_to_selected(start);
        cam_set_state_rotation(end);
    }
}

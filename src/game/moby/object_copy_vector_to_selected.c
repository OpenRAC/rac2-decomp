#include "common.h"
#include "game/moby.h"
#include "structs/vector.h"
#include "structs/camera.h"

/* Copy the input vector to the selected object's output area. The real shared
 * transfer helper keeps the return-address restore after the memory operation.
 */

typedef struct {
    unsigned char pad_35370[0x70];
    void *f70_35370;
    unsigned char pad2_35370[0x12];
    short f86_35370;
} ObjectCopyVectorObject;

extern ObjectCopyVectorObject *g_active_camera_pointer;

/* Three floats with 4-byte alignment. */
#define CAMERA_ID_POSE 5     /* held at a pose by scripts (PoseCameraState) */

/* Copies a vector into the data of the selected object. */
/* rac1-decomp src/overlays/shared/camera_modes_and_scripts.c: set_camera_position() */
void object_copy_vector_to_selected(void *position)
{
    Camera *current = g_active_camera_pointer;
    Camera *camera;
    if (current->id != CAMERA_ID_POSE)
        camera = (Camera *)cam_find_record(CAMERA_ID_POSE);
    else
        camera = current;
    qcopy(&((PoseCameraState *)camera->state_buf)->goal.pos, position);
}

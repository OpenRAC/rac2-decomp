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
} Obj_35370;

extern Obj_35370 *ref_L00_00335370_00;

/* Three floats with 4-byte alignment. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} CameraVec3;
#define CAMERA_ID_POSE 5     /* held at a pose by scripts (PoseCameraState) */

/* Copies a vector into the data of the selected object. */
/* rac1-decomp src/overlays/shared/camera_modes_and_scripts.c: set_camera_position() */
void object_copy_vector_to_selected(void *position)
{
    Camera *current = ref_L00_00335370_00;
    Camera *camera;
    if (current->id != CAMERA_ID_POSE)
        camera = (Camera *)cam_find_record(CAMERA_ID_POSE);
    else
        camera = current;
    qcopy(&((PoseCameraState *)camera->state_buf)->goal.pos, position);
}

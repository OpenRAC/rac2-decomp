#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"

extern VecQuad hero_copy_vector_to_out(int, VecQuad *);
/* Adds a stored or transformed vector, returning whether the mode accepts it. */
/* Offsets a point by the camera's stored offset (or its current position) depending on the mode. Returns 0 for the plain modes and 1 otherwise. */
int cam_offset_point_by_vector(Camera *self, void *src, void *dst, int mode)
{
    VecQuad local;
    int ret = 1;
    FollowCameraTarget *vector = ((char *)self->state_buf) + 0x60;
    switch (mode) {
    case 3:
    case 4:
    case 5:
        FastVecAdd(dst, src, vector);
        ret = 0;
        break;
    case 6:
    case 7:
        FastVecAdd(dst, src, vector);
        ret = 0;
        break;
    case 1:
        hero_copy_vector_to_out((int)self, &local);
        FastVecAdd(dst, src, &local);
        break;
    case 2:
    default:
        FastVecAdd(dst, src, vector);
        break;
    }
    return ret;
}

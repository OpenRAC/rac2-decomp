#include "common.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/vector.h"

extern void *D_L00_002A2E30[7];
extern VecQuad hero_copy_vector_to_out(int, VecQuad *);
extern void FastVecAdd(void *, void *, void *);
/* Adds a stored or transformed vector, returning whether the mode accepts it. */
/* Offsets a point by the camera's stored offset (or its current position) depending on the mode. Returns 0 for the plain modes and 1 otherwise. */
int cam_offset_point_by_vector(Camera *self, void *src, void *dst, int mode)
{
    /* Only the level's existing dispatch table is read at runtime. */
    static void *arms[7] = {&&transformed, &&direct, &&zero, &&zero, &&zero, &&zero, &&zero};
    VecQuad local;
    int ret = 1;
    FollowCameraTarget *vector = ((char *)self->state_buf) + 0x60;
    if ((unsigned int)(mode - 1) >= 7) goto direct;
    goto *D_L00_002A2E30[mode - 1];
zero:
    FastVecAdd(dst, src, vector);
    ret = 0;
    goto done;
transformed:
    hero_copy_vector_to_out((int)self, &local);
    FastVecAdd(dst, src, &local);
    goto done;
direct:
    FastVecAdd(dst, src, vector);
done:
    return ret;
}

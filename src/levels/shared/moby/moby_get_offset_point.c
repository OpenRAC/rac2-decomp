#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"


extern float g_moby_offset_x __attribute__((sda));

/* Same body as moby_transform_offset_to_world, with this function's own callees. */
extern float g_moby_point_offset_x __attribute__((sda));
/* Finds a point at a fixed offset from the object, turned by the object's rotation. */
void moby_get_offset_point(Moby *moby, char *outPos)
{
    float worldOffset[4];
    float localOffset[4];
    VecQuad zeroVec = 0;

    *(VecQuad *)localOffset = zeroVec;
    localOffset[0] = g_moby_point_offset_x;
    localOffset[3] = 1.0f;
    *(VecQuad *)worldOffset = *(VecQuad *)localOffset;
    matrix_mul_vec3(worldOffset, worldOffset, moby->rot_rows);
    FastVecAdd(outPos, worldOffset, moby->position);
}

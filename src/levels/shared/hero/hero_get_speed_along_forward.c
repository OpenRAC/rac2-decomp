#include "names.h"
/* func_L00_002B5590 (92 bytes, 27 levels): copies a vector next to a zero one, has
   func_L00_002D3798 fill the zero one, and combines the two with func_00282DB0. The
   zero store is qzero_nc: retail builds the second slot's address again after it. */
#include "common.h"
#include "structs/vector.h"

extern void cam_offset_point_by_side_direction(VecQuad *, VecQuad *, float);
extern float FastVecDot(VecQuad *, VecQuad *);

/* Compares a vector with the hero forward direction and returns how much it points that way. */
float hero_get_speed_along_forward(VecQuad *vec)
{
    VecQuad buf[2];
    VecQuad *copy;
    VecQuad *result;

    copy = buf;
    buf[0] = *vec;
    qzero_nc(&buf[1]);
    result = &buf[1];
    cam_offset_point_by_side_direction(result, result, 1.0f);
    return FastVecDot(copy, result);
}

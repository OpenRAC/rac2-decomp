#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Copies the position and orientation (three direction vectors) from one object to another. */
void moby_copy_transform(Moby *source, Moby *dest) {
    VecQuad *src_vec;
    VecQuad *dst_vec;
    int i;
    *(VecQuad *)dest->position = *(VecQuad *)source->position;
    src_vec = (VecQuad *)(source->rot_rows);
    dst_vec = (VecQuad *)(dest->rot_rows);
    for (i = 0; i < 3; i++)
        *dst_vec++ = *src_vec++;
}

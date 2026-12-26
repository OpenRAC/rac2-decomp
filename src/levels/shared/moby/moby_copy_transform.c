#include "common.h"
#include "structs/vector.h"

/* Copies the position and orientation (three direction vectors) from one object to another. */
void moby_copy_transform(u8 *source, u8 *dest) {
    VecQuad *src_vec;
    VecQuad *dst_vec;
    int i;
    *(VecQuad *)(dest + 0x10) = *(VecQuad *)(source + 0x10);
    src_vec = (VecQuad *)(source + 0xC0);
    dst_vec = (VecQuad *)(dest + 0xC0);
    for (i = 0; i < 3; i++)
        *dst_vec++ = *src_vec++;
}

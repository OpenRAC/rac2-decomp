#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"


/* Copies the position and facing of a joint of one object onto another, flipping axes as asked. */
void moby_copy_joint_transform_to_object(Moby *source, Moby *dest, int jointIndex, int flipMask) {
    VecQuad jointMatrix[4];

    moby_transform_joint_point(source, jointIndex, (char *)jointMatrix);
    *(VecQuad *)dest->position = jointMatrix[3];
    if (flipMask & 1) {
        FastVecScale((char *)jointMatrix, (char *)jointMatrix, -1.0f);
    }
    if (flipMask & 2) {
        FastVecScale((char *)&jointMatrix[1], (char *)&jointMatrix[1], -1.0f);
    }
    if (flipMask & 4) {
        FastVecScale((char *)&jointMatrix[2], (char *)&jointMatrix[2], -1.0f);
    }
    MobyAnimAdvance(dest);
    if ((dest->flags & 4) == 0) {
        refresh_moby_spatial_bounds(dest);
    }
    copy_matrix3x4(dest->rot_rows, (char *)jointMatrix);
    mat_normalize_columns(dest->rot_rows);
    refresh_moby_spatial_bounds_from_basis(dest);
    if (source->flags & MOBY_HIDDEN) {
        dest->flags |= 0x41;
    } else {
        dest->flags &= 0xFFBE;
    }
    dest->flags |= 6;
}

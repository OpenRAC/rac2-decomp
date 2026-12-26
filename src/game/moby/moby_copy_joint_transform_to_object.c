#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern void moby_transform_joint_point(char *, int, char *);
extern void FastVecScale(char *, char *, float);
extern void func_002A05A8(char *);
extern void func_002A0F48(char *);
extern void copy_matrix3x4(char *, char *);
extern void mat_normalize_columns(char *);
extern void func_002A10E8(char *);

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
    func_002A05A8(dest);
    if ((dest->flags & 4) == 0) {
        func_002A0F48(dest);
    }
    copy_matrix3x4(dest->rot_rows, (char *)jointMatrix);
    mat_normalize_columns(dest->rot_rows);
    func_002A10E8(dest);
    if (source->flags & MOBY_HIDDEN) {
        dest->flags |= 0x41;
    } else {
        dest->flags &= 0xFFBE;
    }
    dest->flags |= 6;
}

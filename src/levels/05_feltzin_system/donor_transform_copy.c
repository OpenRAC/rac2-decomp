#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DonorTransformVars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ void *unk_50;
    /* 0x54 */ s32 unk_54;
} DonorTransformVars;

extern void FastVecScale(char *dst, char *src, float value);

/* Copies the donor record into the object: the header quadword, then the two transform rows that its mode selects, then the last row. */
void donor_transform_copy(Moby *object)
{
    DonorTransformVars *sub = object->pvars;
    char *src = sub->unk_50;

    qcopy(object->position, src + 0x10);
    switch (sub->unk_54) {
    case 0:
        qcopy(object->rot_rows, src + 0xC0);
        qcopy(object->rot_rows[1], src + 0xD0);
        break;
    case 1:
        qcopy(object->rot_rows, src + 0xC0);
        FastVecScale(object->rot_rows[1], src + 0xD0, -1.0f);
        break;
    default:
        return;
    }
    qcopy(object->rot_rows[2], src + 0xE0);
}

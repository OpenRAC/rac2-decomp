#include "common.h"
#include "pvars/homing_helper.h"
#include "structs/moby.h"

extern void FastVecScale(char *dst, char *src, float value);

/* Copies the donor record into the object: the header quadword, then the two transform rows that its mode selects, then the last row. */
void donor_transform_copy(Moby *object)
{
    HomingHelperVars *sub = object->pvars;
    char *src = sub->target_slot;

    qcopy(object->position, src + 0x10);
    switch (sub->mode) {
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

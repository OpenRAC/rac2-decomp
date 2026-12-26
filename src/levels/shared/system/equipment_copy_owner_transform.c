#include "names.h"
#include "structs/moby.h"
/* Copies the quad at +0x10 and the three quads at +0xC0 of a into b with the approved
   qcopy helper, then, when the word at +4 of b's state is set, hands b's +0xD0 vector (as
   both arguments) and -1.0f to func_00282D30. */
#include "common.h"
#include "structs/vector.h"


extern void FastVecScale(char *, char *, float);

/* Copies the owner's position and turn onto a part object, and flips one axis if the part is the mirrored one. */
void equipment_copy_owner_transform(char *owner, Moby *part)
{
    char *part_vars = part->pvars;
    int i;

    qcopy(part->position, owner + 0x10);
    for (i = 0; i < 3; i++)
        qcopy((char *)part + 0xC0 + i * 16, owner + 0xC0 + i * 16);
    if (*(int *)(part_vars + 4) != 0)
        FastVecScale(part->rot_rows[1], part->rot_rows[1], -1.0f);
}

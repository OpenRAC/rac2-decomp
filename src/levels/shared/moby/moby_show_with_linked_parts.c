#include "names.h"
/* Clears the visible flag of an object and of its three linked parts, and copies each
   present part's 64-bit word at 0x38 back into the object. */
#include "common.h"
#include "structs/moby.h"

/* Unhides a moby and the up to three linked parts listed at pvars+0x14, and copies each present
   part's 64-bit word at 0x38 to the moby. */
void moby_show_with_linked_parts(Moby *moby)
{
    int i;
    char **part_slot;
    char *moby_class;

    moby_class = moby->pclass;
    moby->collision = *(unsigned int *)(moby_class + 0x10);
    moby->flags &= ~MOBY_HIDDEN;
    part_slot = (char **)(((char *)moby->pvars) + 0x14);
    moby->in_view = 1;
    for (i = 0; i < 3; i++) {
        if (*part_slot != 0) {
            *(unsigned short *)(*part_slot + 0x34) &= 0xFFFE;
            *(unsigned char *)(*part_slot + 0x31) = 1;
            *(unsigned short *)(*part_slot + 0x34) &= 0xFF7F;
            *(long long *)&moby->light = *(long long *)(*part_slot + 0x38);
        }
        part_slot++;
    }
}

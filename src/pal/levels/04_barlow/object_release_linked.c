#include "common.h"
#include "structs/moby.h"

extern void anim_start_blended(void *, int, int, int);

/* Releases the object linked to this one: plays its release animation and clears the link (PAL). */
void object_release_linked_pal(Moby *moby)
{
    char *state = moby->pvars;

    if (*(char **)(state + 0x2AC) != 0) {
        anim_start_blended(*(char **)(state + 0x2AC), 9, 0, 2);
        *(int *)(*(char **)(*(char **)(state + 0x2AC) + 0x68) + 0x27C) = 0;
        *(char **)(state + 0x2AC) = 0;
    }
}


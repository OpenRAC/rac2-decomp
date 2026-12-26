#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct BarlowObjectReleaseVars {
    /* 0x00 */ u8 pad_00[0x2AC];
    /* 0x2AC */ void *unk_2AC;
} BarlowObjectReleaseVars;

extern void anim_start_blended(void *, int, int, int);

/* Releases the object linked to this one: plays its release animation and clears the link (PAL). */
void object_release_linked_pal(Moby *moby)
{
    BarlowObjectReleaseVars *state = moby->pvars;

    if (state->unk_2AC != 0) {
        anim_start_blended(state->unk_2AC, 9, 0, 2);
        *(int *)(*(char **)(((char *)state->unk_2AC) + 0x68) + 0x27C) = 0;
        state->unk_2AC = 0;
    }
}


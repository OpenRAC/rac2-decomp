#include "names.h"
/* Initializes the movement state, full position and sixteen-byte zeroed vector. */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct YeedilMobyStartVars {
    /* 0x00 */ u8 pad_00[0xA4];
    /* 0xA4 */ void *path;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
} YeedilMobyStartVars;

typedef int TI128 __attribute__((mode(TI)));

extern float g_path_movement_seconds __attribute__((sda));

extern void moby_set_state(char *, int, int);

/* Starts the object moving along a path from a given start position. */
void moby_start_path_movement(Moby *moby, char *path, char *start_pos)
{
    YeedilMobyStartVars *state = moby->pvars;

    state->unk_A8 = (s32)(g_path_movement_seconds * 60.0f);
    state->path = path;
    state->unk_AC = 0;
    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    moby->collision = moby->pclass->collision;
    qcopy(moby->position, start_pos);
    moby->position[2] = moby->position[2] + 0.5f;
    qzero(((char *)state + 0x50));
    moby_set_state(moby, 2, -1);
}

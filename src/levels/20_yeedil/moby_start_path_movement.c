#include "names.h"
/* Initializes the movement state, full position and sixteen-byte zeroed vector. */
#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

extern float g_path_movement_seconds __attribute__((sda));

extern void moby_set_state(char *, int, int);

/* Starts the object moving along a path from a given start position. */
void moby_start_path_movement(Moby *moby, char *path, char *start_pos)
{
    char *state = moby->pvars;

    *(s32 *)(state + 0xA8) = (s32)(g_path_movement_seconds * 60.0f);
    *(char **)(state + 0xA4) = path;
    *(s32 *)(state + 0xAC) = 0;
    moby->flags = (moby->flags & 0xFFBE) | 0x1000;
    moby->collision = *(s32 *)(moby->pclass + 0x10);
    qcopy(moby->position, start_pos);
    moby->position[2] = moby->position[2] + 0.5f;
    qzero((state + 0x50));
    moby_set_state(moby, 2, -1);
}

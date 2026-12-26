#include "common.h"
#include "structs/moby.h"

extern void FastVecSub(void *out, void *first, void *second);
extern void mat_combine_and_store(void *out, void *position, void *rotation, void *direction);

/* Keeps a trail effect attached to the object by feeding it how far the object moved since last frame. */
void trail_follow_update(Moby *moby)
{
    u8 *vars = moby->pvars;
    float movement[4] __attribute__((aligned(16)));
    if (moby->state == 0) {
        qcopy(vars + 0x90, moby->position);
        *(s32 *)(vars + 0x8C) |= 1;
        *(u16 *)(vars + 0x3E) = 15;
        *(u8 **)(vars + 8) = vars + 0x50;
        *(u8 **)vars = vars + 0x20;
        moby->state = 1;
        moby->flags |= MOBY_HAS_BLOCKS;
    }
    FastVecSub(movement, moby->position, vars + 0x90);
    mat_combine_and_store(vars + 0x50, movement, moby->rot, moby->rot);
    qcopy(vars + 0x90, moby->position);
}

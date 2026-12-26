#include "common.h"
#include "pvars/trail2318.h"
#include "structs/moby.h"

extern void FastVecSub(void *out, void *first, void *second);
extern void mat_combine_and_store(void *out, void *position, void *rotation, void *direction);

/* Keeps a trail effect attached to the object by feeding it how far the object moved since last frame. */
void trail_follow_update(Moby *moby)
{
    Trail2318Vars *vars = moby->pvars;
    float movement[4] __attribute__((aligned(16)));
    if (moby->state == 0) {
        qcopy(vars->unk_90, moby->position);
        vars->unk_8C |= 1;
        vars->info.unk_1E = 15;
        vars->blocks.unk_08 = (u8 *)vars + 0x50;
        vars->blocks.info = ((u8 *)&vars->info.health);
        moby->state = 1;
        moby->flags |= MOBY_HAS_BLOCKS;
    }
    FastVecSub(movement, moby->position, vars->unk_90);
    mat_combine_and_store((u8 *)vars + 0x50, movement, moby->rot, moby->rot);
    qcopy(vars->unk_90, moby->position);
}

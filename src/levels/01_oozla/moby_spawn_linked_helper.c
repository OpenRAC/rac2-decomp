#include "common.h"
#include "structs/moby.h"


extern void func_002A0F48(void *);

/* Spawns a helper object linked to a parent object and puts it at the given position. Returns the new object, or nothing if it could not be made. */
void *moby_spawn_linked_helper(Moby *parent, void *position, u32 param, f32 size_scale, f32 extra_value) {
    Moby *spawned = (u8 *)CreateMoby(0x660 /* moby class 1632 */);
    u8 *vars;

    if (spawned != 0) {
        spawned->update_dist = parent->update_dist;
        vars = spawned->pvars;
        spawned->draw_dist = (u16)parent->draw_dist;
        spawned->in_view = 1;
        spawned->state = 0;
        *(u32 *)(vars + 0x50) = (u32)parent;
        spawned->scale = *(f32 *)((u32)((u8 *)spawned->pclass) + 0x24) * size_scale;
        qcopy(spawned->position, position);
        if (parent != 0) {
            *(u32 *)(vars + 0x54) = parent->oclass;
        }
        *(f32 *)(vars + 0x58) = extra_value;
        *(u32 *)(vars + 0x5C) = param;
        func_002A0F48(spawned);
    }
    return spawned;
}

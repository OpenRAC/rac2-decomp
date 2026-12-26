#include "common.h"
#include "pvars/relay_helper.h"
#include "structs/moby.h"


extern void func_002A0F48(void *);

/* Spawns a helper object linked to a parent object and puts it at the given position. Returns the new object, or nothing if it could not be made. */
void *moby_spawn_linked_helper(Moby *parent, void *position, u32 param, f32 size_scale, f32 extra_value) {
    Moby *spawned = (u8 *)CreateMoby(0x660 /* moby class 1632 */);
    RelayHelperVars *vars;

    if (spawned != 0) {
        spawned->update_dist = parent->update_dist;
        vars = spawned->pvars;
        spawned->draw_dist = (u16)parent->draw_dist;
        spawned->in_view = 1;
        spawned->state = 0;
        vars->parent = (u32)parent;
        spawned->scale = *(f32 *)((u32)((u8 *)spawned->pclass) + 0x24) * size_scale;
        qcopy(spawned->position, position);
        if (parent != 0) {
            vars->unk_54 = parent->oclass;
        }
        vars->unk_58 = extra_value;
        vars->joint_index = param;
        func_002A0F48(spawned);
    }
    return spawned;
}

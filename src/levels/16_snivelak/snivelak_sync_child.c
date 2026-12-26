#include "common.h"
#include "pvars/snivelak_aiming_and_debris.h"
#include "structs/moby.h"

extern void moby_init_child_from_parent(void *, void *);
extern void anim_start_blended(void *, s32, s32, s32);

/* Creates the attached record on demand, or updates both full aligned vectors
 * and propagates the owner's enable bit with the inverse state byte. */
/* Creates the attached child object on demand and keeps it on the owner's position. */
void snivelak_sync_child(Moby *owner)
{
    SnivelakAimingAndDebrisVars *state = owner->pvars;
    Moby *child = state->created;
    if (child == 0) {
        u8 *created = CreateMoby(0xECB);
        state->created = created;
        if (created == 0)
            return;
        moby_init_child_from_parent(created, owner);
        *(u16 *)(((u8 *)state->created) + 0x32) = (u16)owner->draw_dist;
        anim_start_blended(state->created, 1, 0, 0);
        return;
    }
    qcopy(child->position, owner->position);
    qcopy(child->rot, owner->rot);
    if (owner->flags & MOBY_HIDDEN) {
        child->flags |= MOBY_HIDDEN;
        (((u8 *)state->created))[0x31] = 0;
    } else {
        child->flags &= ~MOBY_HIDDEN;
        (((u8 *)state->created))[0x31] = 1;
    }
}

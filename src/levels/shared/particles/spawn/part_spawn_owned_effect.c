/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "structs/moby.h"

/* Moby.pvars of the class that is spawned here. */
typedef struct {
    Moby *owner;
} OwnedEffectVars;

#define OWNED_EFFECT_CLASS 2465

extern void func_002A0F48(Moby *moby);

/* Spawns the effect moby of an owner at a position, turned and seen from as far away as the owner. It returns the
   moby, or 0 when there is no room. */
Moby *part_spawn_owned_effect(Moby *owner, void *position)
{
    Moby *moby = CreateMoby(OWNED_EFFECT_CLASS);

    if (moby != 0) {
        moby->update_dist = owner->update_dist;
        moby->draw_dist = owner->draw_dist;
        moby->in_view = 1;
        moby->state = 0;
        ((OwnedEffectVars *)moby->pvars)->owner = owner;
        qcopy(moby->position, position);
        qcopy(moby->rot, owner->rot);
        func_002A0F48(moby);
    }
    return moby;
}

#include "common.h"
#include "structs/moby.h"
/* effect_update_in_state_one in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections). */

extern void part_spawn_glow_in_front(char *);

/* Runs the effect update when the object is in state 1. */
void effect_update_in_state_one(Moby *object)
{
    if (object->state == 1)
        part_spawn_glow_in_front(object);
}

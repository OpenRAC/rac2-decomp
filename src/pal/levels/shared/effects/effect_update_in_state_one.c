#include "common.h"
#include "structs/moby.h"
#include "game/particles.h"

/* Runs the effect update when the object is in state 1. */
void effect_update_in_state_one_pal(Moby *object)
{
    if (object->state == 1)
        part_spawn_glow_in_front(object);
}

#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* Switches a moby on the first time it runs. */
void moby_activate_once_pal(Moby *moby)
{
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
}


#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* Switches a moby on the first time it runs. */
void moby_activate_once_2_pal(Moby *moby)
{
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
}


/* Switches a moby on the first time it runs. */
void moby_activate_once_3_pal(Moby *moby)
{
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
}


/* Switches a moby on the first time it runs. */
void moby_activate_once_4_pal(Moby *moby)
{
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
}


/* Switches a moby on the first time it runs. */
void moby_activate_once_5_pal(Moby *moby)
{
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
}


/* Switches a moby on the first time it runs. */
void moby_activate_once_6_pal(Moby *moby)
{
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
}


/* Switches a moby on the first time it runs. */
void moby_activate_once_7_pal(Moby *moby)
{
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
}


#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"


/* Hides the object on its first update and stops its animation. */
void moby_hide_on_start(Moby *moby) {
    if (moby->state == 0) {
        u16 new_flags = moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM);
        moby->flags = new_flags;
        moby_set_state(moby, 1, -1);
    }
}

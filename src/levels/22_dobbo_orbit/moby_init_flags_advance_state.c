#include "common.h"
#include "structs/moby.h"

extern void moby_set_state(void *object, int state, int arg2);

/* Sets two flag bits on the object when it first appears, then moves it to state 1. */
void moby_init_flags_advance_state(Moby *moby) {
    if (moby->state == 0) {
        u16 new_flags = moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM);
        moby->flags = new_flags;
        moby_set_state(moby, 1, -1);
    }
}

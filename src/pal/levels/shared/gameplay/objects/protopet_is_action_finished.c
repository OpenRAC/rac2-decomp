#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* Tells if the object has run out of time or steps. */
int protopet_is_action_finished_pal(Moby *object) {
    int finished;
    void *state;

    finished = 0;
    state = object->pvars;
    if (((unsigned short) (object->state_time) >= 0xC9U) || ((*(short *)((unsigned char *)state + 0x294)) >= (*(short *)((unsigned char *)state + 0x2A4)))) {
        finished = 1;
    }
    return finished;
}


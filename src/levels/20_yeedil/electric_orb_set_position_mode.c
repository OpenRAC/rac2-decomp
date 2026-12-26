#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

/* Places the electric orb at a position and sets its mode. */
void electric_orb_set_position_mode(Moby *moby, char *position, int mode) {
    char *dst = moby->position;
    char *state;

    *(TI128 *)dst = *(TI128 *)position;
    state = moby->pvars;
    *(int *)(state + 0xC) = mode;
    *(int *)state = 5;
}

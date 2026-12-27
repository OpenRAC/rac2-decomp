#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"

/* Places the electric orb at a position and sets its mode. */
void electric_orb_set_position_mode_pal(Moby *moby, char *position, int mode) {
    char *dst = moby->position;
    char *state;

    vec_copy(dst, position);
    state = moby->pvars;
    *(int *)(state + 0xC) = mode;
    *(int *)state = 4;
}

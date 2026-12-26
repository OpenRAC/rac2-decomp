#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

/* Copies a saved point from the object state and moves it down by one unit. */
void moby_copy_saved_point_below(Moby *moby, char *out) {
    char *vars = moby->pvars;

    *(TI128 *)out = *(TI128 *)vars;
    *(float *)(out + 8) = *(float *)(out + 8) - 1.0f;
}

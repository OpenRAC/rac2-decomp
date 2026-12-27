#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* Copies a saved point from the object state and moves it down by one unit. */
void moby_copy_saved_point_below(Moby *moby, float *out) {
    char *vars = moby->pvars;

    vec_copy(out, vars);
    out[2] = out[2] - 1.0f;
}

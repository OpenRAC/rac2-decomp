#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* Copies a saved point from the object state and moves it down by one unit. */
void moby_copy_saved_point_below(Moby *moby, char *out) {
    char *vars = moby->pvars;

    *(VecQuad *)out = *(VecQuad *)vars;
    *(float *)(out + 8) = *(float *)(out + 8) - 1.0f;
}

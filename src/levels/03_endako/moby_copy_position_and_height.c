#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));

/* Copies the moby's position and a stored height value into a 3-float output. */
void moby_copy_position_and_height(Moby *moby, char *out) {
    char *vars = moby->pvars;

    *(TI128 *)out = *(TI128 *)moby->position;
    *(float *)(out + 8) = *(float *)(vars + 0xF8);
}

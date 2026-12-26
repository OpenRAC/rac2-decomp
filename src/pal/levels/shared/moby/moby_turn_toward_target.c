#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

extern int moby_step_controller_pal(char *a0, char *a1, float f12);

/* Turns a moby toward a target point by the angle between them and returns the helper result (PAL). */
int moby_l01_turn_toward_target_pal(Moby *moby, char *target) {
    float angle = fast_arc_tan(*(float *)(target + 0) - moby->position[0],
                            *(float *)(target + 4) - moby->position[1]);
    return moby_step_controller_pal(moby, target, angle);
}

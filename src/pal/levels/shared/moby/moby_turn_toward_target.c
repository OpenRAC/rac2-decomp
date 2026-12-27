#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

extern int moby_step_controller_pal(char *a0, char *a1, float f12);

/* Turns a moby toward a target point by the angle between them and returns the helper result (PAL). */
int moby_turn_toward_target_l01_pal(Moby *moby, Moby *target) {
    float angle = fast_arc_tan(*(float *)target - moby->position[0],
                            target->bsphere[1] - moby->position[1]);
    return moby_step_controller_pal(moby, target, angle);
}

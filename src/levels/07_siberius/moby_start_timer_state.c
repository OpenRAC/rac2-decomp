#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"


/* Starts a timer on the object: stores how fast it counts down for the given length, then switches the object to state 1. */
void moby_start_timer_state(Moby *moby, int length, int param)
{
    int *vars = moby->pvars;
    float length_float;

    vars[0] = 0;
    length_float = IntToFloat(length);
    vars[2] = param;
    *(float *)((char *)vars + 4) = 1.0f / length_float;
    moby_set_state(moby, 1, -1);
}

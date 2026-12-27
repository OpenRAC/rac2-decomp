#include "common.h"
#include "pal_frames.h"

/* gold_bolt_glow_init_pal, the PAL copy of gold_bolt_glow_init: the same data, where each timer goes through the
 * 50 Hz scale, so it counts up. */

#include "pvars/gold_bolt4688.h"
#include "structs/moby.h"
#include "vector_math.h"

/* Sets up the glow ring phases, speeds, timers and sizes of a gold bolt (PAL copy). */
void gold_bolt_glow_init_pal(Moby *moby) {
    GoldBolt4688Vars *vars = moby->pvars;
    f32 *value_ptr = (f32 *)vars->phases;
    s32 *slot;
    s32 count;

    for (count = 3; count >= 0; count--, value_ptr++) {
        *value_ptr = (f32)math_random_int_below(0xFF);
    }

    slot = (s32 *)vars->timers;
    vars->ring_speeds[0] = -1.0f;
    vars->ring_speeds[1] = -2.25f;
    vars->ring_speeds[2] = 1.25f;
    vars->ring_speeds[3] = 2.5f;

    for (count = 0; count < 4; count++) {
        slot[count] = PAL_FRAMES(count * 0x40 + 0x3F);
    }

    vars->ring_sizes[0] = 2.5f;
    vars->ring_sizes[1] = 3.0f;
    vars->ring_sizes[3] = 2.5f;
    vars->ring_sizes[2] = 3.0f;
}

#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
/* chainblade_should_land_pal, the PAL copy of chainblade_should_land: the same C, where scale 0x384 - *(short *)(state + 0x32A). */
#include "pvars/chainblade.h"
#include "structs/moby.h"

extern float g_chainblade_debris_offset_a[4] SDATA(g_chainblade_debris_offset_a);
extern float g_chainblade_debris_offset_b[4] SDATA(g_chainblade_debris_offset_b);
extern char g_chainblade_spawn_record_c[] SDATA(g_chainblade_spawn_record_c);
extern char g_chainblade_spawn_record_a[] SDATA(g_chainblade_spawn_record_a);
extern char g_chainblade_spawn_record_b[] SDATA(g_chainblade_spawn_record_b);
extern int g_chainblade_landing_point __attribute__((sda));

/* Decides if the boss should land: only near the arena centre, after a long enough wait, with rising odds. */
int chainblade_should_land_pal(Moby *self) {
    ChainbladeVars *state = self->pvars;
    short timer;
    int delta;

    if (vec_distance_xy(self->position, &g_chainblade_landing_point) > 18.0f) {
        return 0;
    }
    timer = state->timer;
    if (timer < 0x1F4) {
        return 0;
    }
    if (timer < 0x385) {
        delta = PAL_FRAMES(0x384 - state->throw_frames);
        if (delta > 0) {
            if (math_random_int_below(delta) != 0) {
                return 0;
            }
        }
    }
    state->throw_frames = 0;
    state->timer = 0;
    return 1;
}

/* Spawns the particle bursts of one joint (chainblade_update_effects_timers calls it for joints 2 and 3, the
 * second mirrored): the joint's position and matrix give the origin and the emission axis,
 * the length of the state's vector at +0x1B0 sets a 0..1 strength, and two offset points (the
 * first pulled horizontally towards g_camera_l02_position) emit g_chainblade_burst_particle_count particles and a
 * strength-scaled number of particle pairs. The random term is an argument of each velocity
 * call, as in retail: hoisted into its own statement, the second loop's preheader copies swap
 * places. */

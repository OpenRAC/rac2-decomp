#include "common.h"
#include "pal_units.h"
#include "pvars/oscillating_height.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/math.h"
#include "game/audio.h"

extern Moby *g_moby_pool_start_l06 __attribute__((nosda));
extern float g_oscillation_speed __attribute__((sda));

/* Makes an object bob up and down on a sine wave, with a sound at each end of the swing; it waits while its parent object is busy (PAL: 50 Hz timings). */
void oscillating_height_update_pal(Moby *object)
{
    OscillatingHeightVars *state = object->pvars;
    int advance;
    Moby *parent;
    float wave;
    if (state == 0)
        return;
    if (object->state == 0) {
        anim_start_immediate(object, 0, 0);
        object->anim_speed = 0;
        state->phase = state->start_phase;
        object->state = 1;
        state->base_z = object->position[2];
    }
    advance = 1;
    if (state->linked_moby > 0) {
        parent = &g_moby_pool_start_l06[state->linked_moby];
        if (parent != 0 && *(unsigned char *)(parent->pvars + 0x14) != 0)
            advance = 0;
    }
    if (FastDiffRots(state->phase, 0.0f) < g_oscillation_speed * PAL_SPEED(DEG_PER_SEC(1)) ||
        FastDiffRots(state->phase, DEG(180)) < g_oscillation_speed * PAL_SPEED(DEG_PER_SEC(1)))
        PlayMobySound(0, 0, object);
    if (advance)
        state->phase = FastAddRotations(state->phase, g_oscillation_speed * PAL_SPEED(DEG_PER_SEC(1)));
    wave = FastSin(state->phase);
    object->position[2] = (state->base_z - 2.0f) + (wave + wave);
}

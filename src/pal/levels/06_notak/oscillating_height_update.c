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
void oscillating_height_update_pal(Moby *moby)
{
    OscillatingHeightVars *vars = moby->pvars;
    int advance;
    Moby *parent;
    float wave;
    if (vars == 0)
        return;
    if (moby->state == 0) {
        anim_start_immediate(moby, 0, 0);
        moby->anim_speed = 0;
        vars->phase = vars->start_phase;
        moby->state = 1;
        vars->base_z = moby->position[2];
    }
    advance = 1;
    if (vars->linked_moby > 0) {
        parent = &g_moby_pool_start_l06[vars->linked_moby];
        if (parent != 0 && *(unsigned char *)(parent->pvars + 0x14) != 0)
            advance = 0;
    }
    if (FastDiffRots(vars->phase, 0.0f) < g_oscillation_speed * PAL_SPEED(DEG_PER_SEC(1)) ||
        FastDiffRots(vars->phase, DEG(180)) < g_oscillation_speed * PAL_SPEED(DEG_PER_SEC(1)))
        PlayMobySound(0, 0, moby);
    if (advance)
        vars->phase = FastAddRotations(vars->phase, g_oscillation_speed * PAL_SPEED(DEG_PER_SEC(1)));
    wave = FastSin(vars->phase);
    moby->position[2] = (vars->base_z - 2.0f) + (wave + wave);
}

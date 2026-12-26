#include "common.h"
#include "pal_units.h"
#include "pvars/triggered_effect.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/audio.h"

extern void part_spawn_scaled_bolts_pal(char *a0, int a1, float f12);
extern void debris_spawn_ring(char *a0, int a1, float f12, float f13, float f14, float f15);

/* Waits for its effect slot to be claimed, then bursts bolts, plays a sound and spawns a debris ring
   before removing itself (PAL: 50 Hz timings). */
void triggered_effect_update_pal(Moby *moby)
{
    TriggeredEffectVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0 && vars->stays_on == 0)
            moby_set_state(moby, 2, -1);
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_spawn_scaled_bolts_pal(moby, 1, 0.0f);
        PlayMobySound(0, 0, moby);
        debris_spawn_ring(moby, 0x1E, 0.4f, 4.4f, 1.0f, PAL_SPEED(PER_SEC(5)));
        DeleteMoby(moby);
        break;
    }
}

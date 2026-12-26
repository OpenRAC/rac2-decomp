#include "common.h"
#include "pvars/triggered_effect.h"
#include "structs/moby.h"

extern void moby_set_state(char *a0, int a1, int a2);
extern void *moby_get_hit(char *a0, int a1, int a2);
extern void part_spawn_scaled_bolts_pal(char *a0, int a1, float f12);
extern int PlayMobySound(int a0, int a1, char *a2);
extern void debris_spawn_ring(char *a0, int a1, float f12, float f13, float f14, float f15);
extern void DeleteMoby(char *a0);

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
        debris_spawn_ring(moby, 0x1E, 0.4f, 4.4f, 1.0f, 0.10000001f);
        DeleteMoby(moby);
        break;
    }
}


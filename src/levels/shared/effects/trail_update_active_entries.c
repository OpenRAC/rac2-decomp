#include "common.h"
#include "globals/racer_trail_entry.h"
extern RacerTrailEntry g_racer_trail_pool[];
extern void DrawCameraFacingRibbon(RacerTrailEntry *a0, int a1, int a2, int a3, int a4, int a5);

/* Goes through all 140 table entries and starts the effect call for each entry that is active. */
void trail_update_active_entries(void)
{
    int i;
    for (i = 0; i < 140; i++) {
        RacerTrailEntry *e = &g_racer_trail_pool[i];
        if (e->active != 0 && e->count >= 2)
            DrawCameraFacingRibbon(e, 0x43, 0x44, 0x45, e->count, e->colour);
    }
}

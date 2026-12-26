#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern int FastDecTimer(short *p);

/* Counts frames the hover creature has been following, ticks its timers, and eases its target height (PAL version). */
void hover_update_follow_counters_pal(char *moby_in)
{
    Moby *moby = moby_in;
    char *vars = moby->pvars;

    if (moby->state_time < 0x7FFD)
        moby->state_time = moby->state_time + 1;
    if (moby->in_view == 0)
        *(u16 *)(vars + 0x1BC) = *(u16 *)(vars + 0x1BC) + 1;
    else
        *(u16 *)(vars + 0x1BC) = 0;
    FastDecTimer((short *)(vars + 0x1B0));
    if (moby->state >= 3) {
        if (*(s16 *)(vars + 0x1BE) < 0x64)
            *(u16 *)(vars + 0x1BE) = *(u16 *)(vars + 0x1BE) + 1;
    }
    if (moby->state >= 2) {
        moby->height_min = *(f32 *)(vars + 0x1C4) - moby->position[2];
        moby->height_max = 2.0f;
        moby->shadow_range = *(u8 *)&moby->draw_dist;
        moby->shadow_light = 0;
    }
}


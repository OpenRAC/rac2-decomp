#include "names.h"
/* Per-frame counters of an object: bumps +0x96 up to 0x7FFD, counts the frames at +0x1BC
   of its record while +0x31 is clear, hands the record's +0x1B0 to func_00282978, steps
   its +0x1BE counter to 0x78 from stage 3, and from stage 2 sets the follow values. */
#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

extern int FastDecTimer(short *p);

/* Updates the object each frame: counts how long it has been alive and follows a base height. */
void hover_update_follow_counters(char *moby_in)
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
        if (*(s16 *)(vars + 0x1BE) < 0x78)
            *(u16 *)(vars + 0x1BE) = *(u16 *)(vars + 0x1BE) + 1;
    }
    if (moby->state >= 2) {
        moby->height_min = *(f32 *)(vars + 0x1C4) - moby->position[2];
        moby->height_max = 2.0f;
        moby->shadow_range = *(u8 *)&moby->draw_dist;
        moby->shadow_light = 0;
    }
}

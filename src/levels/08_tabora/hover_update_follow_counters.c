#include "names.h"
/* Per-frame counters of an object: bumps +0x96 up to 0x7FFD, counts the frames at +0x1BC
   of its record while +0x31 is clear, hands the record's +0x1B0 to func_00282978, steps
   its +0x1BE counter to 0x78 from stage 3, and from stage 2 sets the follow values. */
#include "include_asm.h"
#include "common.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"

extern int FastDecTimer(short *p);

/* Updates the object each frame: counts how long it has been alive and follows a base height. */
void hover_update_follow_counters(char *moby_in)
{
    Moby *moby = moby_in;
    DesertDuneMonsterVars *vars = moby->pvars;

    if (moby->state_time < 0x7FFD)
        moby->state_time = moby->state_time + 1;
    if (moby->in_view == 0)
        vars->chase_frames = *(u16 *)&vars->chase_frames + 1;
    else
        vars->chase_frames = 0;
    FastDecTimer((short *)&vars->idle_delay);
    if (moby->state >= 3) {
        if (vars->burrow_frames < 0x78)
            vars->burrow_frames = *(u16 *)&vars->burrow_frames + 1;
    }
    if (moby->state >= 2) {
        moby->height_min = vars->height - moby->position[2];
        moby->height_max = 2.0f;
        moby->shadow_range = *(u8 *)&moby->draw_dist;
        moby->shadow_light = 0;
    }
}

#include "include_asm.h"

#include "common.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
extern int FastDecTimer(short *p);

/* Counts frames the hover creature has been following, ticks its timers, and eases its target height (PAL version). */
void hover_update_follow_counters_pal(char *moby_in)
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
        if (vars->burrow_frames < 0x64)
            vars->burrow_frames = *(u16 *)&vars->burrow_frames + 1;
    }
    if (moby->state >= 2) {
        moby->height_min = vars->height - moby->position[2];
        moby->height_max = 2.0f;
        moby->shadow_range = *(u8 *)&moby->draw_dist;
        moby->shadow_light = 0;
    }
}


#include "common.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"
#include "game/animation.h"

#include "pvars/muckdweller.h"
#include "structs/moby.h"

/* Ticks the Muckdweller's colour fade, age counter and countdown timers (PAL copy). */
void muckdweller_tick_timers_pal(Moby *moby)
{
    u32 value;
    MuckdwellerVars *vars = moby->pvars;

    gfx_update_color_fade(moby, &vars->fade);
    value = moby->state_time;
    if (value <= 0xFFFE) {
        moby->state_time = value + 1;
    }
    FastDecTimer(&vars->timer_3D8);
    fast_dec_word_timer(&vars->timer_404);
    FastDecTimer(&vars->timer_3D6);
    value = vars->idle_frames;
    if (value != 0) {
        vars->timer_3D6 = 0x12C;
        vars->idle_frames = 0;
    }
    joint_turn_set_cheat_scale(moby, &vars->joint1_turn, 1, 1, 1.8f);
}

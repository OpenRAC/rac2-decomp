#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/moby.h"


/* runs a three-float setup over two resident blocks when the mode is 124, then publishes a
   height once two resident flags are clear */
void hero_update_model_wobble_pal(void)
{

    if (g_hero.state.current == HERO_STATE_FREEZE_IN_WATER)
        moby_wobble(g_hero.moby, &g_hero.rock_phase_a, &g_hero.rock_phase_b,
                      0.174532949924469f, 0.031415932f, 0.04188791f);
    if (g_hero.grind_rolls == 0)
        return;
    if (g_hero.rail_switching != 0)
        return;
    g_hero.moby->rot[1] = g_hero.grind_roll;
}

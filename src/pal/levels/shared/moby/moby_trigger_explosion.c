#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/gameplay.h"

/* Runs the explosion routine for the object and makes it fully visible. */
void moby_trigger_explosion_pal(Moby *moby) {
    int vars = (int)moby->pvars;
    moby_explode(moby, vars, vars);
    moby->update_dist = 0xFF;
}

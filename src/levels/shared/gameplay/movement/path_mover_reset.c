#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/gameplay.h"
#include "structs/moby_blocks.h"
#include "structs/gameplay/path_mover_reset.h"



/* The actor_revive reset for the level-11 mover: the same turn rates, its own state
   layout, and the path follower (part_spawn_damage_debris) restarted in place of the two child
   slots. */
void path_mover_reset(Moby *moby, int mode) {
    PathMoverVars *state = moby->pvars;

    state->info.health = (float)state->info.max_health;
    state->unk_256 = 0;
    state->reaction.flags = 0;
    moby_set_controller_speed_limits(moby, PER_SEC_SQ(16), PER_SEC(8),
                  DEG_PER_SEC(4), PER_SEC(DEG(360)));
    moby_set_state(moby, 3, 0);
    moby->collision = moby->pclass->collision;
    state->reaction.phase = 0;
    state->info.morph = 1;
    moby->in_view = 1;
    moby->death_count = 0;
    moby->flags = (moby->flags | MOBY_IS_TARGET) & ~(MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM);
    state->mode = mode;
    state->aim.moby = 0;
    part_spawn_damage_debris(moby, state->aim.position, &state->info.health);
    if (state->reaction.fade.timer != 0) {
        state->reaction.fade.timer = 0;
        set_moby_color(moby, state->reaction.fade.normal[0], state->reaction.fade.normal[1],
                      state->reaction.fade.normal[2]);
        state->reaction.fade.goes_back = 1;
    }
}

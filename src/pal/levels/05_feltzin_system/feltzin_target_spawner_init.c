#include "common.h"
#include "pvars/feltzin_target_spawner.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/text.h"

extern void feltzin_target_spawner_init_pal(Moby *a0);

/* Puts the spawner object into its active state and clears its timers. */
void feltzin_target_spawner_init_pal(Moby *moby) {
    FeltzinTargetSpawnerVars *vars = moby->pvars;

    moby->flags |= MOBY_OWN_MATRIX;
    moby->state = 1;
    *(s32 *)((u8 *)moby_get_flight_motion(moby) + 0x148) = 0xA;
    space_enemy_spawn_pal(moby, 1);
    vars->delay = 0;
    vars->count = 0;
    vars->info.health = 10.0f;
    enemy_ship_set_marker_value(moby, 0xFFFF);
}

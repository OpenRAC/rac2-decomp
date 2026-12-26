#include "common.h"
#include "pvars/feltzin_target_spawner.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "game/moby.h"

extern void moby_init_spawned_sub_object_pal(u8 *a0, s32 a1);
extern void level_set_object_state_field(u8 *a0, s32 a1);
extern void feltzin_target_spawner_init_pal(Moby *a0);


/* Puts the spawner object into its active state and clears its timers. */
void feltzin_target_spawner_init_pal(Moby *moby) {
    FeltzinTargetSpawnerVars *vars = moby->pvars;

    moby->flags |= MOBY_OWN_MATRIX;
    moby->state = 1;
    *(s32 *)((u8 *)moby_get_motion_data(moby) + 0x148) = 0xA;
    moby_init_spawned_sub_object_pal(moby, 1);
    vars->delay = 0;
    vars->count = 0;
    vars->info.health = 10.0f;
    level_set_object_state_field(moby, 0xFFFF);
}

/* shared native body of family 5a97ab89858c */

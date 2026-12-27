#include "common.h"
#include "pvars/hopping_enemy.h"
#include "structs/moby.h"

extern s32 g_spherical_world;
extern void moby_aim_at_target_offset_pal();
extern int moby_turn_toward_target_l01_pal();
extern int moby_turn_toward_target_and_step_pal(f32);

/* Moves the object one step using one of three shared movement routines, chosen by a level flag and the mode. */
void moby_step_shared_movement_pal(Moby *moby, s32 unused, s32 mode) {
    HoppingEnemyVars *vars;

    vars = moby->pvars;
    if (g_spherical_world != 0) {
        moby_aim_at_target_offset_pal();
        return;
    }
    if (mode == 0) {
        moby_turn_toward_target_l01_pal();
        return;
    }
    moby_turn_toward_target_and_step_pal(vars->side);
}

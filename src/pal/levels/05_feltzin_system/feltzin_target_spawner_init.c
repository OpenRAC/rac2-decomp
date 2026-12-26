#include "common.h"
#include "pvars/feltzin_target_spawner.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"

extern u32 *func_00379CA0(u8 *a0);
extern void func_0037AEC0(u8 *a0, s32 a1);
extern void func_00379C68(u8 *a0, s32 a1);
extern void feltzin_target_spawner_init_pal(Moby *a0);


/* func_L05_00420360 lives in L05_00420360-g8.c. */

/* func_L05_00420788 lives in L05_00420788-g8.c. */

/* func_L05_004209D8 lives in the -g8 sibling: its reset flag is reached through $gp. */

/* func_L05_00420A88 lives in L05_00420A88-g8.c. */

/* func_L05_00420FB0 lives in L05_00420FB0-g8.c. */

/* func_L05_00421100 lives in L05_00421100-g8.c. */

/* func_L05_00421B98 lives in L05_00421B98-g8.c. */

/* Puts the spawner object into its active state and clears its timers. */
void feltzin_target_spawner_init_pal(Moby *moby) {
    FeltzinTargetSpawnerVars *vars = moby->pvars;

    moby->flags |= MOBY_OWN_MATRIX;
    moby->state = 1;
    *(s32 *)((u8 *)func_00379CA0(moby) + 0x148) = 0xA;
    func_0037AEC0(moby, 1);
    vars->delay = 0;
    vars->count = 0;
    vars->info.health = 10.0f;
    func_00379C68(moby, 0xFFFF);
}

/* func_L05_00422540 lives in L05_00422540-qcopy.c. */

/* shared native body of family 5a97ab89858c */

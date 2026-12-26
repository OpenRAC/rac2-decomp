#include "common.h"
#include "pvars/rotation_cycle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/snivelak_turret.h"

extern void func_002E74B8(char *, char *, char *);

/* cam_update_turret_follow uses its dedicated quadword-copy and G16 profile. */

/* the model index the object's data block points at */
s32 turret_get_model_index_pal(Moby *moby) {
    SnivelakTurretVars *vars = moby->pvars;
    return vars->target_index;
}


extern void func_002E74B8(char *, char *, char *);

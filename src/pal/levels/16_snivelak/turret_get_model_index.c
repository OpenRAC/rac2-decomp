#include "common.h"
#include "units.h"
#include "pvars/rotation_cycle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/snivelak_turret.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/camera.h"
#include "game/audio.h"


/* cam_update_turret_follow uses its dedicated quadword-copy and G16 profile. */

/* the model index the object's data block points at */
s32 turret_get_model_index_pal(Moby *moby) {
    SnivelakTurretVars *vars = moby->pvars;
    return vars->target_index;
}



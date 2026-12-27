#include "common.h"
#include "pvars/falling_debris.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

/* The private data of the object, as far as this file uses it. */

extern f32 g_moby_hit_radius_scale __attribute__((sda));

/* Same body as falling_debris_update_l03, with this function's own callees. */
void falling_debris_update_l01_pal(Moby *moby) {
    FallingDebrisVars *vars = moby->pvars;
    MobyClass *owner = moby->pclass;

    moby->scale = owner->scale * g_moby_hit_radius_scale;
    vars->velocity_z = vars->velocity_z - 0.006f;
    FastVecAdd(moby->position, moby->position, vars);
    FastVecAdd(moby->rot, moby->rot, vars->spin);
    moby->rot[0] = FastAddRotations(moby->rot[0], vars->spin[0]);
    moby->rot[1] = FastAddRotations(moby->rot[1], vars->spin[1]);
    moby->rot[2] = FastAddRotations(moby->rot[2], vars->spin[2]);
    moby->command = moby->command - 1;
    if (moby->command == 0)
        DeleteMoby(moby);
}

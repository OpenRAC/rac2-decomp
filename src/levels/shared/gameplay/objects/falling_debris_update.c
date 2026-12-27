#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "pvars/falling_debris.h"
#include "vector_math.h"
#include "game/moby.h"


extern f32 g_moby_hit_radius_scale __attribute__((sda));

/* Same body as falling_debris_update_l03, with this function's own callees. */
/* Moves and turns a falling piece of debris (moby class 1086), makes it fall faster each frame, and removes it when its time runs out. */
void falling_debris_update_l00(Moby *object) {
    FallingDebrisVars *vars = object->pvars;
    MobyClass *config = object->pclass;

    object->scale = config->scale * g_moby_hit_radius_scale;
    vars->velocity_z = vars->velocity_z - PER_SEC_SQ(15);
    FastVecAdd(object->position, object->position, vars);
    FastVecAdd(object->rot, object->rot, vars->spin);
    object->rot[0] = FastAddRotations(object->rot[0], vars->spin[0]);
    object->rot[1] = FastAddRotations(object->rot[1], vars->spin[1]);
    object->rot[2] = FastAddRotations(object->rot[2], vars->spin[2]);
    object->command = object->command - 1;
    if (object->command == 0)
        DeleteMoby(object);
}

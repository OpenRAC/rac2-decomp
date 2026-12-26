#include "common.h"
#include "structs/moby.h"
#include "pvars/falling_debris.h"

extern void FastVecAdd(u8 *, u8 *, u8 *);
extern f32 g_moby_hit_radius_scale __attribute__((sda));
extern f32 FastAddRotations(f32, f32);
extern void DeleteMoby(u8 *);

/* Same body as func_L03_0042B930, with this function's own callees. */
/* Moves and turns a falling piece of debris (moby class 1086), makes it fall faster each frame, and removes it when its time runs out (PAL: 50 Hz gravity). */
void falling_l00_debris_update_pal(Moby *object) {
    FallingDebrisVars *vars = object->pvars;
    u8 *config = object->pclass;

    object->scale = *(f32 *)(config + 0x24) * g_moby_hit_radius_scale;
    vars->velocity_z = vars->velocity_z - 0.006f;
    FastVecAdd(object->position, object->position, vars);
    FastVecAdd(object->rot, object->rot, vars->spin);
    object->rot[0] = FastAddRotations(object->rot[0], vars->spin[0]);
    object->rot[1] = FastAddRotations(object->rot[1], vars->spin[1]);
    object->rot[2] = FastAddRotations(object->rot[2], vars->spin[2]);
    object->command = object->command - 1;
    if (object->command == 0)
        DeleteMoby(object);
}

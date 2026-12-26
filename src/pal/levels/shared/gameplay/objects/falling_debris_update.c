#include "common.h"
#include "structs/moby.h"

extern void FastVecAdd(u8 *, u8 *, u8 *);
extern f32 g_moby_hit_radius_scale __attribute__((sda));
extern f32 FastAddRotations(f32, f32);
extern void DeleteMoby(u8 *);

/* Same body as func_L03_0042B930, with this function's own callees. */
/* Moves and turns a falling piece of debris (moby class 1086), makes it fall faster each frame, and removes it when its time runs out (PAL: 50 Hz gravity). */
void falling_l00_debris_update_pal(Moby *object) {
    u8 *vars = object->pvars;
    u8 *config = object->pclass;

    object->scale = *(f32 *)(config + 0x24) * g_moby_hit_radius_scale;
    *(f32 *)(vars + 0x8) = *(f32 *)(vars + 0x8) - 0.006f;
    FastVecAdd(object->position, object->position, vars);
    FastVecAdd(object->rot, object->rot, vars + 0x10);
    object->rot[0] = FastAddRotations(object->rot[0], *(f32 *)(vars + 0x10));
    object->rot[1] = FastAddRotations(object->rot[1], *(f32 *)(vars + 0x14));
    object->rot[2] = FastAddRotations(object->rot[2], *(f32 *)(vars + 0x18));
    object->unk_BC = object->unk_BC - 1;
    if (object->unk_BC == 0)
        DeleteMoby(object);
}

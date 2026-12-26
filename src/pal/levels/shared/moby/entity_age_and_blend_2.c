#include "common.h"
#include "structs/moby.h"

extern void FastVecAdd(u8 *, u8 *, u8 *);
extern f32 g_moby_hit_radius_scale __attribute__((sda));
extern f32 FastAddRotations(f32, f32);
extern void DeleteMoby(u8 *);

/* Same body as func_L03_0042B930, with this function's own callees. */
/* Moves a thrown piece: it falls, spins, and is removed when its timer runs out. */
void entity_l03_age_and_blend_pal(Moby *moby) {
    u8 *vars = moby->pvars;
    u8 *class_data = moby->pclass;

    moby->scale = *(f32 *)(class_data + 0x24) * g_moby_hit_radius_scale;
    *(f32 *)(vars + 0x8) = *(f32 *)(vars + 0x8) - 0.006f;
    FastVecAdd(moby->position, moby->position, vars);
    FastVecAdd(moby->rot, moby->rot, vars + 0x10);
    moby->rot[0] = FastAddRotations(moby->rot[0], *(f32 *)(vars + 0x10));
    moby->rot[1] = FastAddRotations(moby->rot[1], *(f32 *)(vars + 0x14));
    moby->rot[2] = FastAddRotations(moby->rot[2], *(f32 *)(vars + 0x18));
    moby->unk_BC = moby->unk_BC - 1;
    if (moby->unk_BC == 0)
        DeleteMoby(moby);
}

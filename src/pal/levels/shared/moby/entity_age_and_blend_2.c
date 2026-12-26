#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EntityL03AgeAndBlendVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
} EntityL03AgeAndBlendVars;

extern void FastVecAdd(u8 *, u8 *, u8 *);
extern f32 g_moby_hit_radius_scale __attribute__((sda));
extern f32 FastAddRotations(f32, f32);
extern void DeleteMoby(u8 *);

/* Same body as func_L03_0042B930, with this function's own callees. */
/* Moves a thrown piece: it falls, spins, and is removed when its timer runs out. */
void entity_l03_age_and_blend_pal(Moby *moby) {
    EntityL03AgeAndBlendVars *vars = moby->pvars;
    u8 *class_data = moby->pclass;

    moby->scale = *(f32 *)(class_data + 0x24) * g_moby_hit_radius_scale;
    vars->unk_08 = vars->unk_08 - 0.006f;
    FastVecAdd(moby->position, moby->position, vars);
    FastVecAdd(moby->rot, moby->rot, vars->unk_10);
    moby->rot[0] = FastAddRotations(moby->rot[0], vars->unk_10[0]);
    moby->rot[1] = FastAddRotations(moby->rot[1], vars->unk_10[1]);
    moby->rot[2] = FastAddRotations(moby->rot[2], vars->unk_10[2]);
    moby->command = moby->command - 1;
    if (moby->command == 0)
        DeleteMoby(moby);
}

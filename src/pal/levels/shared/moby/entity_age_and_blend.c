#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EntityL01AgeAndBlendVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 unk_10[4];
} EntityL01AgeAndBlendVars;

extern f32 g_moby_hit_radius_scale __attribute__((sda));

/* Same body as entity_age_and_blend, with this function's own callees. */
void entity_l01_age_and_blend_pal(Moby *moby) {
    EntityL01AgeAndBlendVars *vars = moby->pvars;
    u8 *owner = moby->pclass;

    moby->scale = *(f32 *)(owner + 0x24) * g_moby_hit_radius_scale;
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

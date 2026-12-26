#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TaboraMobyVars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ u8 pad_94[0xE4];
    /* 0x178 */ f32 unk_178;
    /* 0x17C */ u8 pad_17C[0x48];
    /* 0x1C4 */ f32 height;
    /* 0x1C8 */ f32 unk_1C8;
} TaboraMobyVars;

extern float coll_find_ground_height_floor(void *position, float first, float second, float floor);
extern int GetCollHitMaterial(void);

/* Works out the ground heights under the object and keeps a floor height at least a little above a minimum. */
void moby_update_ground_probe(Moby *moby)
{
    float aim[4] __attribute__((aligned(16)));
    TaboraMobyVars *vars = moby->pvars;

    qcopy(aim, moby->position);
    aim[2] = aim[2] + 20.0f;
    vars->height = coll_find_ground_height_floor(aim, vars->unk_178 + 10.0f, vars->unk_178 - 3.0f, vars->unk_90);
    if (GetCollHitMaterial() == 0)
        vars->height = vars->height + 2.0f;
    {
        float height = vars->height + 6.5f;
        vars->unk_1C8 = height > g_hero.motion.pos[2] ? height : g_hero.motion.pos[2];
    }
}

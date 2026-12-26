/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* Moby.pvars of the class that is spawned here. */
typedef struct {
    /* 0x00 */ f32 unk_00[4]; /* an acceleration (assumed) */
    /* 0x10 */ f32 unk_10[4]; /* a velocity (assumed) */
    /* 0x20 */ u8 unk_20[0x44];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ s32 timer; /* (assumed) */
    /* 0x74 */ u8 unk_74;
    /* 0x75 */ u8 unk_75;
    /* 0x76 */ u8 unk_76;
    /* 0x77 */ u8 unk_77;
} TrailEffectVars;

#define TRAIL_EFFECT_CLASS 2906

extern void func_002A0F48(Moby *moby);

/* Spawns a moby at a position and fills in its pvars. It returns the moby, or 0 when there is no room. */
Moby *part_spawn_trail_effect_moby(VecQuad *position, VecQuad *unk_00, VecQuad *unk_10, u8 unk_75, u8 unk_76, u8 unk_77,
                                   float unk_6C, float unk_68, float unk_64)
{
    Moby *moby;
    TrailEffectVars *vars;

    moby = CreateMoby(TRAIL_EFFECT_CLASS);
    if (moby != 0) {
        qcopy(moby->position, position);
        moby->scale = 0.015f;
        moby->draw_dist = 255;
        moby->update_dist = 255;
        moby->state = 0;
        vars = moby->pvars;
        qcopy(vars->unk_00, unk_00);
        qcopy(vars->unk_10, unk_10);
        vars->timer = 270;
        vars->unk_75 = unk_75;
        vars->unk_76 = unk_76;
        vars->unk_77 = unk_77;
        vars->unk_68 = unk_68;
        vars->unk_6C = unk_6C;
        vars->unk_64 = unk_64;
        func_002A0F48(moby);
    }
    return moby;
}

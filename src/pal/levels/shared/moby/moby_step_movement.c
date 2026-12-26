#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyStepVars {
    /* 0x00 */ u8 pad_00[0x33C];
    /* 0x33C */ f32 unk_33C;
} MobyStepVars;

extern s32 ref_L12_00427C58_00;
extern void ref_L12_00427C58_01();
extern void ref_L12_00427C58_02();
extern void ref_L12_00427C58_03(f32);

/* Moves the object one step using one of three shared movement routines, chosen by a level flag and the mode. */
void moby_step_shared_movement_pal(Moby *moby, s32 unused, s32 mode) {
    MobyStepVars *vars;

    vars = moby->pvars;
    if (ref_L12_00427C58_00 != 0) {
        ref_L12_00427C58_01();
        return;
    }
    if (mode == 0) {
        ref_L12_00427C58_02();
        return;
    }
    ref_L12_00427C58_03(vars->unk_33C);
}

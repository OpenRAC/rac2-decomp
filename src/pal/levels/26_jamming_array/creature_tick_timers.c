#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JammingCreatureTickVars {
    /* 0x00 */ u8 pad_00[0x27C];
    /* 0x27C */ f32 angle;
} JammingCreatureTickVars;

extern s8 ref_L26_003DC048_00[];
extern void ref_L26_003DC048_01(s8 *);
extern void ref_L26_003DC048_02(s8 *, s8 *);
extern f32 ref_L26_003DC048_03(f32, f32);
extern void ref_L26_003DC048_04(s8 *, s8 *, s32, s8 *, f32);

/* Ticks the creature's part timers and turn angle (PAL), and counts up the 16-bit frame counter at +0x96 until it saturates. */
void creature_tick_timers_pal(Moby *moby) {
    JammingCreatureTickVars *vars;
    f32 angle;
    u16 counter;

    vars = moby->pvars;
    ref_L26_003DC048_01((s8 *)vars + 0x220);
    ref_L26_003DC048_01((s8 *)vars + 0x222);
    ref_L26_003DC048_02(moby, (s8 *)vars + 0x278);
    if (moby->behavior == 2) {
        angle = ref_L26_003DC048_03(vars->angle, 0.25132746f);
        vars->angle = angle;
        ref_L26_003DC048_04(moby, (s8 *)vars + 0x270, 1, ref_L26_003DC048_00, angle);
    } else {
        angle = ref_L26_003DC048_03(vars->angle, 0.013962637f);
        vars->angle = angle;
        ref_L26_003DC048_04(moby, (s8 *)vars + 0x270, 0, ref_L26_003DC048_00, angle);
    }
    counter = moby->state_time;
    if (counter <= 0xFFFE) {
        moby->state_time = counter + 1;
    }
}

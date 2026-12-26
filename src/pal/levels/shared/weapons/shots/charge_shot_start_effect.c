#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ChargeShotVars {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 pad_04[0x4];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x1C];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 mode;
} ChargeShotVars;

extern s32 ref_L00_00410430_00(s32, s32);
extern s32 ref_L00_00410430_01(s32, s32, void *);
extern void *ref_L00_00410430_02(void *, s32, s32, void *, f32, f32, f32, f32);
extern s32 ref_L00_00410430_03(void *, s32);
extern u8 ref_L00_00410430_04[];
extern volatile s32 ref_L00_00410430_05;

/* Starts an effect on the object. Mode 0 creates a new one; other modes set up counters and start it differently. */
void charge_shot_start_effect_pal(Moby *moby, s32 param, s32 mode) {
    ChargeShotVars *state = moby->pvars;
    void *result;
    s32 count_minus_one;
    if (mode == 0) {
        ref_L00_00410430_01(5, 0, moby);
        result = ref_L00_00410430_02(moby, param, state->unk_00, ref_L00_00410430_04 - 0x70E0, state->unk_08, 2.0f, 5.0f, 0.6f);
        if (result != 0) {
            ref_L00_00410430_00(-1, 1);
            ref_L00_00410430_05 = 1;
            *(void **)((u8 *)result + 0xB8) = moby;
        }
    } else {
        count_minus_one = mode - 1;
        state->mode = mode;
        state->unk_28 = count_minus_one;
        state->unk_2C = count_minus_one;
        ref_L00_00410430_01(5, 0, moby);
        ref_L00_00410430_03(moby, param);
    }
}

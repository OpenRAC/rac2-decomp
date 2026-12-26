#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct EffectInitPalVars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x3C];
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ u8 pad_70[0x10];
    /* 0x80 */ s32 unk_80;
    /* 0x84 */ u8 pad_84[0x10];
    /* 0x94 */ s32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ f32 unk_A0;
    /* 0xA4 */ f32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x10];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ s32 unk_C0;
    /* 0xC4 */ u8 pad_C4[0x14];
    /* 0xD8 */ s32 unk_D8;
    /* 0xDC */ s32 unk_DC;
    /* 0xE0 */ u8 pad_E0[0x8];
    /* 0xE8 */ f32 unk_E8;
} EffectInitPalVars;

typedef int TI128 __attribute__((mode(TI)));

extern int g_effect_init_flag __attribute__((sda));

/* func_PAL_L03_0038E5C8, the PAL copy of func_L03_0038B4E8: the same C, with the three
   timers at 0x18, 0x1C and 0x20 scaled to 50 Hz. */
void effect_init_moby_state_pal(Moby *object) {
    EffectInitPalVars *state = object->pvars;
    unsigned char *origin = object;
    int value;

    value = state->unk_9C;
    state->unk_94 = 0;
    if (value < 0)
        state->unk_9C = 0xE;
    value = state->unk_80;
    if (value < 0)
        state->unk_80 = 0x10;
    state->unk_BC = 0x80402080;
    state->unk_C0 = 0x80004880;
    state->unk_A4 = 1.0f;
    state->unk_A0 = 0.25f;
    state->unk_A8 = 0;
    state->unk_60 = 0x807F0000;
    state->unk_64 = 0x8000007F;
    state->unk_68 = 0x807F0000;
    state->unk_6C = 0x8000007F;
    origin += 0x10;
    *(TI128 *)((unsigned char *)state + 0xE0) = *(TI128 *)origin;
    state->unk_E8 = state->unk_E8 + 1.1f;
    state->unk_18 = (state->unk_18 * 5 + 2) / 6;
    state->unk_1C = (state->unk_1C * 5 + 2) / 6;
    state->unk_20 = (state->unk_20 * 5 + 2) / 6;
    state->unk_D8 = -1;
    state->unk_DC = state->unk_DC << 3;
    g_effect_init_flag = 0;
}

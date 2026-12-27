#ifndef PVARS_EQUIPMENT_HOLDER_H
#define PVARS_EQUIPMENT_HOLDER_H

#include "common.h"

/*
 * Class 4031 (MOBY_CLASS_EQUIPMENT_HOLDER).
 * Its update: equipment_holder_update.
 */
typedef struct EquipmentHolderVars {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ s32 unk_004;
    /* 0x008 */ s16 unk_008;
    /* 0x00A */ s16 unk_00A;
    /* 0x00C */ u8 pad_00C[0x8];
    /* 0x014 */ s32 unk_014;
    /* 0x018 */ s32 unk_018;
    /* 0x01C */ s32 f1_c;
    /* 0x020 */ u8 pad_020[0x10];
    /* 0x030 */ s32 unk_030;
    /* 0x034 */ s32 unk_034;
    /* 0x038 */ s32 unk_038;
    /* 0x03C */ s32 f3_c;
    /* 0x040 */ u8 *unk_040;
    /* 0x044 */ u8 *unk_044;
    /* 0x048 */ u8 *unk_048;
    /* 0x04C */ u8 *f4_c;
    /* 0x050 */ u8 *unk_050;
    /* 0x054 */ s32 unk_054;
    /* 0x058 */ s32 unk_058;
    /* 0x05C */ s32 f5_c;
    /* 0x060 */ u8 pad_060[0x40];
    /* 0x0A0 */ s32 unk_0A0;
    /* 0x0A4 */ u8 pad_0A4[0x8];
    /* 0x0AC */ u8 *unk_0AC;
    /* 0x0B0 */ u8 pad_0B0[0x140];
    /* 0x1F0 */ u8 *f1_f0;
    /* 0x1F4 */ u8 *f1_f4;
    /* 0x1F8 */ u8 *f1_f8;
    /* 0x1FC */ u8 *f1_fc;
    /* 0x200 */ u8 *unk_200;
    /* 0x204 */ u8 *unk_204;
    /* 0x208 */ u8 *unk_208;
    /* 0x20C */ s32 f20_c;
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ u8 pad_214[0x4C];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 unk_264;
    /* 0x268 */ s32 unk_268;
    /* 0x26C */ s32 f26_c;
    /* 0x270 */ s32 unk_270;
    /* 0x274 */ u8 *unk_274;
    /* 0x278 */ u8 *unk_278;
    /* 0x27C */ s32 f27_c;
} EquipmentHolderVars;

#endif /* PVARS_EQUIPMENT_HOLDER_H */

#ifndef PVARS_MEGACORP_VENDOR_H
#define PVARS_MEGACORP_VENDOR_H

#include "common.h"

/*
 * Class 1143 (MOBY_CLASS_MEGACORP_VENDOR_LOGO).
 * Its update: megacorp_vendor_logo_update.
 */
typedef struct MegacorpVendorVars {
    /* 0x00 */ u8 joint_id;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 pad_02[0x2];
    /* 0x04 */ u32 unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ u8 pad_0C[0x10];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ u8 pad_2C[0x14];
    /* 0x40 */ f32 unk_40;
} MegacorpVendorVars;

#endif /* PVARS_MEGACORP_VENDOR_H */

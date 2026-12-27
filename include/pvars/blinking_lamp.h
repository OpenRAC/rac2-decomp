#ifndef PVARS_BLINKING_LAMP_H
#define PVARS_BLINKING_LAMP_H

#include "common.h"

/*
 * Its update: blinking_lamp_update.
 */
typedef struct BlinkingLampVars {
    /* 0x00 */ u8 pad_00[0x74];
    /* 0x74 */ u16 timer;
    /* 0x76 */ u8 pad_76[0x16];
    /* 0x8C */ u32 unk_8_c;
} BlinkingLampVars;

#endif /* PVARS_BLINKING_LAMP_H */

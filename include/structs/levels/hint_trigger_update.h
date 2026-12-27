#ifndef STRUCTS_LEVELS_HINT_TRIGGER_UPDATE_H
#define STRUCTS_LEVELS_HINT_TRIGGER_UPDATE_H

#include "common.h"

typedef struct HintHistory {
    char pad0[0xf0];
    u16 countF0; char padF2[2]; u32 timeF4; u32 levelsF8;
    char padFC[0x24];
    u16 count120; char pad122[2]; u32 time124;
    char pad128[0x10]; u16 count138;
    char pad13A[0x18]; u16 count152; u32 time154; s32 flags158; u16 count15C;
    char pad15E[0x162]; s32 value2C0;
    char pad2C4[0x358]; u32 time61C;
} HintHistory;

#endif

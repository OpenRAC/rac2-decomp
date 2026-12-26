#ifndef PVARS_BOLDAN_CLOCK_H
#define PVARS_BOLDAN_CLOCK_H

#include "structs/moby.h"

/*
 * The clock in Boldan that shows the time of the console.
 * Its update: UpdateBoldanClock. The clock itself is the second hand.
 */
typedef struct BoldanClockVars {
    /* 0x00 */ s32 hour;
    /* 0x04 */ s32 second;
    /* 0x08 */ s32 minute;
    /* 0x0C */ s32 chime_delay; /* frames to the next chime */
    /* 0x10 */ Moby *minute_hand;
    /* 0x14 */ Moby *hour_hand;
    /* 0x18 */ s32 chime_voice;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 chimes_left;
    /* 0x24 */ s32 three_oclock_moby; /* index of a moby that is on from 3 to 4; -1: none */
    /* 0x28 */ s32 even_hour_moby; /* index of a moby that is there at even hours */
    /* 0x2C */ u8 pad_2C[0x4];
} BoldanClockVars;

typedef char BoldanClockVarsSizeCheck[(sizeof(BoldanClockVars) == 0x30) ? 1 : -1];

#endif /* PVARS_BOLDAN_CLOCK_H */

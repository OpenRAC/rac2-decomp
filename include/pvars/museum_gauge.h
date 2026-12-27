#ifndef PVARS_MUSEUM_GAUGE_H
#define PVARS_MUSEUM_GAUGE_H

#include "common.h"

struct Moby;

/*
 * The gauge of the museum ship.
 * Its function: DrawMuseumStatusGauge.
 */
typedef struct MuseumGaugeVars {
    /* 0x00 */ u8 pad_00[0x5C];
    /* 0x5C */ f32 turn;
    /* 0x60 */ u8 pad_60[0x4];
    /* 0x64 */ s32 frame;
    /* 0x68 */ u8 pad_68[0x2C];
    /* 0x94 */ f32 last_hp;
    /* 0x98 */ s32 last_fill;
} MuseumGaugeVars;

#endif /* PVARS_MUSEUM_GAUGE_H */

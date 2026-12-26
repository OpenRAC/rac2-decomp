#ifndef PVARS_CHAINBLADE_FLIGHT_H
#define PVARS_CHAINBLADE_FLIGHT_H

#include "common.h"

/* The private data of the object (Moby.pvars), as far as the code uses it. */
typedef struct ChainbladeFlightVars {
    /* 0x00 */ u8 pad_00[0x32A];
    /* 0x32A */ s16 unk_32A;
    /* 0x32C */ u8 pad_32C[0x2];
    /* 0x32E */ s16 timer;
} ChainbladeFlightVars;

#endif /* PVARS_CHAINBLADE_FLIGHT_H */

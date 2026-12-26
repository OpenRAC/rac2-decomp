#ifndef GLOBALS_ELEVATOR_STOP_CUBOIDS_H
#define GLOBALS_ELEVATOR_STOP_CUBOIDS_H
#include "common.h"

/* One entry of g_elevator_stop_cuboids, g_elevator_stop_cuboids_abs. */
typedef struct ElevatorStopCuboids {
    /* 0x000 */ u8 pad_000[0x38];
    /* 0x038 */ f32 unk_038;
    /* 0x03C */ u8 pad_03C[0x44];
} ElevatorStopCuboids;

#endif

#ifndef STRUCTS_RUMBLE_H
#define STRUCTS_RUMBLE_H
#include "common.h"

#define RUMBLE_WAVES_END 255 /* RumbleWave.kind after the last one */

/* A part of a vibration of the controller. actuator_play_waves starts a list of up to 8 of them. */
typedef struct RumbleWave {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 permanent; /* it goes on until somebody stops it */
    /* 0x02 */ u8 output; /* which motor */
    /* 0x03 */ u8 multiply;
    /* 0x04 */ u16 delay;
    /* 0x06 */ u16 duration;
    /* 0x08 */ u16 frame;
    /* 0x0A */ u16 rise;
    /* 0x0C */ u16 fall;
    /* 0x0E */ u8 peak;
    /* 0x0F */ u8 bias;
} RumbleWave;

#endif

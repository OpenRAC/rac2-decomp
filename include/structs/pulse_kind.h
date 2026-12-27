#ifndef STRUCTS_PULSE_KIND_H
#define STRUCTS_PULSE_KIND_H

#include "common.h"

/* The part of an enemy's class with its pulsing color. */

/* Measured partial layouts; the original types and game roles are unknown. */
typedef struct PulseColorClass {
    unsigned char pad00[0x46];
    short type;
} PulseColorClass;

#endif

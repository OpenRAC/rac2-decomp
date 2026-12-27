#ifndef STRUCTS_BALLISTIC_MOBY_H
#define STRUCTS_BALLISTIC_MOBY_H

#include "common.h"

/* An object that is thrown and falls. */

typedef struct {
    float offset[4];       /* 0x00 */
    float vel[4];          /* 0x10 */
    char *owner;           /* 0x20 */
    char pad24[0x10];
    float x34;             /* 0x34 */
} BallisticMobyVars;

#endif

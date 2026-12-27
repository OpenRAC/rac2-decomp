#ifndef STRUCTS_VIEW_RECOIL_H
#define STRUCTS_VIEW_RECOIL_H

#include "common.h"

/* How a weapon's shot pushes the view back. */

/* The parts of an object state (object +0x70) that weapon_reset_view_state resets. */
typedef struct {
    short h0, h2;                 /* 0x00 */
    char pad4[0x1C - 0x4];
    float f1C, f20;               /* 0x1C */
    char pad24[0x28 - 0x24];
    float f28, f2C, f30;          /* 0x28 */
    float f34, f38;               /* 0x34 */
} ViewRecoil;

#endif

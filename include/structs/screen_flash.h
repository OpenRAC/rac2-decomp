#ifndef STRUCTS_SCREEN_FLASH_H
#define STRUCTS_SCREEN_FLASH_H

#include "common.h"

/* A flash over the whole screen: its time and how strong it is. */

typedef struct {
    short current, end, active, unused06;
    float first, second, opacity;
    int unused14, effect, flash, unused20, unused24, unused28, unused2C, unused30, unused34, visible;
} ScreenFlash;

#endif

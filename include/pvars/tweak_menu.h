#ifndef PVARS_TWEAK_MENU_H
#define PVARS_TWEAK_MENU_H

#include "common.h"

struct Moby;

/*
 * The menu of the museum in which values can be changed.
 * Its function: museum_tweak_menu_draw.
 */
typedef struct TweakMenuVars {
    /* 0x00 */ s32 selected;
    /* 0x04 */ s32 count;
    /* 0x08 */ s32 first_shown;
} TweakMenuVars;

#endif /* PVARS_TWEAK_MENU_H */

#ifndef STRUCTS_HUD_BLINK_H
#define STRUCTS_HUD_BLINK_H

#include "common.h"

/* The timer of a HUD line that blinks. */

/* The HUD object's variables: the health bar blinks while health is low. */
typedef struct {
    u8 pad00[0x34];
    s32 blinkTimer;
    s32 blinkOn;
} HudBlinkVars;

#endif

#ifndef STRUCTS_HELD_ANIMATION_SLOT_H
#define STRUCTS_HELD_ANIMATION_SLOT_H

#include "common.h"

/* The animation of an item that Ratchet holds. */

/* One of the hero's two held-item animation slots. */
typedef struct {
    char reserved00[5];
    unsigned char state;            /* bit 1 is tested by update_hero_held_items_and_orientation */
    char reserved06[2];
    float weight;
    char reserved0C[0x17];
    unsigned char animation;
    int reserved24;
    int loopCount;
    char reserved2C[0xC];
    unsigned char *firstMatrices;
    unsigned char *secondMatrices;
} HeldAnimationSlot;

#endif

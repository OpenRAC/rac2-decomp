#ifndef STRUCTS_SPACE_SHIP_AMMO_H
#define STRUCTS_SPACE_SHIP_AMMO_H
#include "common.h"

/* What a space ship can still shoot (0x10 bytes). There is one for each of the two sides. */
typedef struct SpaceShipAmmo {
    /* 0x00 */ s32 boost_frames; /* the shots of the first weapon are stronger until this is 0 */
    /* 0x04 */ s32 second_boost_frames; /* the same for the second weapon */
    /* 0x08 */ s32 ammo;
    /* 0x0C */ s32 second_ammo;
} SpaceShipAmmo;

#endif

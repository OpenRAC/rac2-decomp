#ifndef STRUCTS_WEAPONS_WEAPON_UPDATE_HELD_ANIM_STATE_H
#define STRUCTS_WEAPONS_WEAPON_UPDATE_HELD_ANIM_STATE_H

#include "common.h"

/* The animation state at +0x60 of the object's state. */
typedef struct {
    char pad0[0x10];
    float a[4];                   /* 0x10 */
    float b[4];                   /* 0x20 */
    char sound[0x94];             /* 0x30 */
    u8 state, prev;               /* 0xC4 */
    short timer;                  /* 0xC6 */
    float rate, rate2, level;     /* 0xC8 */
    short timer2;                 /* 0xD4 */
    u8 pad[1];
    u8 flag;                      /* 0xD7 */
} WeaponHeldAnim;

#endif

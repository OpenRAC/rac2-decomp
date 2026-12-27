#ifndef STRUCTS_WEAPON_RETICLE_H
#define STRUCTS_WEAPON_RETICLE_H

#include "common.h"

/* The aiming mark of a weapon in the museum. */

/* These measured fields share the block at 0x001B3B40. Its full 0x20-byte
 * extent keeps the reticle reset absolute while the small globals below use GP.
 */
typedef struct {
    int active;
    char gap[0x18];
    float reticle;
} WeaponEffects;

#endif

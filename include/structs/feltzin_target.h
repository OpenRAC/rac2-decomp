#ifndef STRUCTS_FELTZIN_TARGET_H
#define STRUCTS_FELTZIN_TARGET_H

#include "common.h"
#include "structs/moby.h"

/* What the enemies of the Feltzin System keep about their target. */

/* The fields of the record moby_get_flight_motion returns that feltzin_enemy_b_update uses; +0x120 is the
   target moby (its position is at +0x10), +0x11C says one is set. */
typedef struct {
    char pad0[0x104];
    int x104, x108, pad10C, mode, pad114, pad118;
    int has_target;
    Moby *target;
} FeltzinEnemyTarget;

#endif

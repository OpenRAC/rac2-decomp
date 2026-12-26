#ifndef PVARS_ORB_H
#define PVARS_ORB_H

#include "common.h"

/*
 * Class 2244.
 * Its update: orb_update.
 */
typedef struct OrbVars {
    /* 0x00 */ f32 base_speed;
    /* 0x04 */ void *flag_owner;
} OrbVars;

#endif /* PVARS_ORB_H */

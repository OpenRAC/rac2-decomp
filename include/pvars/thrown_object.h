#ifndef PVARS_THROWN_OBJECT_H
#define PVARS_THROWN_OBJECT_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/*
 * Class 3704.
 * Its update: thrown_object_update_l08.
 */
typedef struct ThrownObjectVars {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ f32 gravity;
    /* 0x14 */ f32 spin;
    /* 0x18 */ struct Moby *owner;
    /* 0x1C */ void *mount;
} ThrownObjectVars;

#endif /* PVARS_THROWN_OBJECT_H */

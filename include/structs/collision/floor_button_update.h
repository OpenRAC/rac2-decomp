#ifndef STRUCTS_COLLISION_FLOOR_BUTTON_UPDATE_H
#define STRUCTS_COLLISION_FLOOR_BUTTON_UPDATE_H

#include "common.h"
#include "pvars/floor_button.h"

/* A path, as 16-byte slots: slot 0 holds the point count, slots 1 to count the points. */
typedef union {
    int count;
    struct {
        float position[3];
        float tag;              /* matched against FloorButtonVars.tag */
    } point;
} PathSlot;

#endif

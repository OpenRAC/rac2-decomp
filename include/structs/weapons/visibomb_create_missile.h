#ifndef STRUCTS_WEAPONS_VISIBOMB_CREATE_MISSILE_H
#define STRUCTS_WEAPONS_VISIBOMB_CREATE_MISSILE_H

#include "common.h"

typedef struct {
    char *owner;
    float speed;
    int field08, field0c, lifetime;
    char *attachment;
    int field18, field1c;
    char *attachment20;
    void *matrix24, *matrix28;
    int field2c;
    char pad30[0x14];
    float field44, field48;
    int field4c;
} TetherState;

#endif

#ifndef STRUCTS_MOBY_SPAWN_PROJECTILE_H
#define STRUCTS_MOBY_SPAWN_PROJECTILE_H

#include "common.h"
#include "structs/vector.h"

typedef struct {
    Vec4 velocity;
    char *owner;
    short age;
    short mode;
    float life;
    float speed;
    float scale;
    int counter24;
    int counter28;
    short counter2C;
    short counter2E;
    float spinX;
    float spinY;
    float spinZ;
    int pad3C;
    int target;
    int pad44;
    int effect;
    int pad4C;
    Vec4 backup;
} ProjectileVars;

#endif

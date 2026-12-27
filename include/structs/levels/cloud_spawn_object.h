#ifndef STRUCTS_LEVELS_CLOUD_SPAWN_OBJECT_H
#define STRUCTS_LEVELS_CLOUD_SPAWN_OBJECT_H

#include "common.h"

/* Work record of the cloud objects: velocity at +0x00, the spawner's argument, a timer
   and the index of the start point in g_cloud_start_points. */
typedef struct {
    float vel[4];
    char pad10[4];
    int arg;
    char pad18[4];
    int timer;
    char pad20[8];
    int index;
} CloudWork;

#endif

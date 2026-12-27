#ifndef STRUCTS_LEVELS_UPDATE_MOBY_GROUP_TRIGGER_H
#define STRUCTS_LEVELS_UPDATE_MOBY_GROUP_TRIGGER_H

#include "common.h"

/* -G8 unit: the moby table's base is read through $gp in the first two group walks. */
typedef struct JobaGroupMoby {
    char pad00[0x10];
    float position[4];     /* 0x10 */
    unsigned char state;   /* 0x20 */
    char pad21[3];
    char *classData;       /* 0x24 */
    char pad28[0xC];
    unsigned short flags;  /* 0x34 */
    char pad36[0x32];
    int *vars;             /* 0x68 */
    char pad6C[0x29];
    unsigned char active;  /* 0x95 */
    unsigned short timer;  /* 0x96 */
    int update;            /* 0x98 */
    char pad9C[0xC];
    unsigned char slot;    /* 0xA8 */
    char padA9;
    short type;            /* 0xAA */
    char padAC[4];
    unsigned char index;   /* 0xB0 */
    char padB1[0xF];
    float target[4];       /* 0xC0 */
} JobaGroupMoby;

#endif

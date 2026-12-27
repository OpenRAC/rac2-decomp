#ifndef STRUCTS_CUTSCENE_PARTS_H
#define STRUCTS_CUTSCENE_PARTS_H

#include "common.h"

/* The parts that a cutscene has loaded. */

/* Cutscene state: cleared whole when a cutscene starts. */
typedef struct {
    char pad[0xC];
    unsigned char n;
    char padD[0x3B];
    int slots[1];
} CutsceneParts;

#endif

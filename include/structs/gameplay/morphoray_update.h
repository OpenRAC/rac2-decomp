#ifndef STRUCTS_GAMEPLAY_MORPHORAY_UPDATE_H
#define STRUCTS_GAMEPLAY_MORPHORAY_UPDATE_H

#include "common.h"

typedef struct {
    unsigned char pad0[0x10];
    unsigned char current;
    unsigned char pad11[0x48-0x11];
    unsigned char equipped;
} Inventory;

#endif

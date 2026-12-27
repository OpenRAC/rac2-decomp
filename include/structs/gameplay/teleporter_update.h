#ifndef STRUCTS_GAMEPLAY_TELEPORTER_UPDATE_H
#define STRUCTS_GAMEPLAY_TELEPORTER_UPDATE_H

#include "common.h"

typedef struct {
 int target, event, unlock, unk0C, unk10;
 char *children[3];
 float x20, x24, x28, x2C;
 int x30;
 float x34;
 int x38, x3C, x40, x44, x48, x4C, x50;
} CarryData;

#endif

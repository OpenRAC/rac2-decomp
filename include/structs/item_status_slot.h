#ifndef STRUCTS_ITEM_STATUS_SLOT_H
#define STRUCTS_ITEM_STATUS_SLOT_H

#include "common.h"

/* One slot of the HUD's item status. */

typedef struct {
    int present;
    char pad[20];
    int item;
} MenuSlot;

#endif

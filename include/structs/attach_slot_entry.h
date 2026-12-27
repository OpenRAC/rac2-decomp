#ifndef STRUCTS_ATTACH_SLOT_ENTRY_H
#define STRUCTS_ATTACH_SLOT_ENTRY_H

#include "common.h"

/* One entry of the table of slots that a menu can attach packets to. */

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[2];
    u8 f13;
    u8 pad14[8];
    u32 f1c[8];
} MenuAttachSlotEntry;

#endif

#ifndef STRUCTS_SLOT_ENTRY_H
#define STRUCTS_SLOT_ENTRY_H

#include "common.h"

/* One entry of a table of slots. */

/* One 28-byte entry of the slot table (layout as in node_free_slot.c): used holds the frame it was taken. */
typedef struct {
    unsigned char pad0[0xC];
    int used;
    unsigned char pad10[4];
    unsigned char id[8];
} SlotEntry;

#endif

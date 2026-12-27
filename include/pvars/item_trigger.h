#ifndef PVARS_ITEM_TRIGGER_H
#define PVARS_ITEM_TRIGGER_H

#include "common.h"

/*
 * A trigger that waits for the hero to step into a cuboid. Then it plays its requests and gives an item.
 * Each level has its own copy of the update.
 */
typedef struct ItemTriggerVars {
    /* 0x0 */ s32 cuboid; /* -1: the hero can be anywhere */
    /* 0x4 */ s32 link;
    /* 0x8 */ u8 request_list; /* of the level, in g_item_trigger_entry_lists_l10 */
    /* 0x9 */ s8 item; /* -1: none */
    /* 0xA */ u8 is_on;
    /* 0xB */ s8 count;
    /* 0xC */ union {
        s32 word;
        s8 low;
        struct {
            u8 pad_0;
            u8 repeats; /* 1: it plays requests that were played before */
            u8 pad_2;
            u8 has_request;
        } b;
    } tail;
} ItemTriggerVars;

typedef char ItemTriggerVarsSizeCheck[(sizeof(ItemTriggerVars) == 0x10) ? 1 : -1];

#endif /* PVARS_ITEM_TRIGGER_H */

#ifndef STRUCTS_SPECIAL_PAGE_H
#define STRUCTS_SPECIAL_PAGE_H

#include "common.h"

/* The entries of the special page of the menu, and what each needs before it opens. */

/* Copies two fields of the current class record (picked by item_list_screen_get_selected through the
 * g_item_slot_to_record index table) into the object and its target. */
typedef struct {
    char pad00[6];
    short f06;
    char pad08[0x3A];
    short f42;
    char pad44[0x9C];
} ClassRecord;

typedef struct {
    int text_id;
    int unk04;
    void *data;
    int unk0C;
    int unk10;
} MenuEntry;

#endif

#ifndef STRUCTS_UI_SPECIAL_PAGE_ENTER_H
#define STRUCTS_UI_SPECIAL_PAGE_ENTER_H

#include "common.h"

/* 0xE0-byte class records indexed through g_item_slot_to_record. */
typedef struct {
    int active;
    char pad04[0x94];
    int requirement[3];
    char pad_a4[0x3C];
} ClassRecord;

typedef struct {
    int text_id;
    int unk04;
    void *data;
    int unk0C;
    int unk10;
} MenuEntry;

typedef struct {
    char header[0x40];
    MenuEntry entries[3];
} Menu;

#endif

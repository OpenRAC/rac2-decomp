#ifndef STRUCTS_RENDER_RENDER_LOCALIZED_UI_ENTRY_LIST_H
#define STRUCTS_RENDER_RENDER_LOCALIZED_UI_ENTRY_LIST_H

#include "common.h"

/* A row of a text list: its label, its state (0 disabled, 2 shows the "unavailable" text),
 * the action's value, a second line and the timer of its highlight fade. */
typedef struct {
    short text_id;
    short enabled;
    int action_value;
    short secondary_text_id;
    short fade_timer;
} MenuItem;

typedef struct {
    unsigned char pad0[0x20];
    int width;
    int height;
    unsigned char pad28[8];
    int flags;
    MenuItem *items;
    unsigned char pad38[8];
    int selected_entry;
} MenuDescriptor;

#endif

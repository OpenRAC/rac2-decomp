#ifndef STRUCTS_VENDOR_PROMPT_H
#define STRUCTS_VENDOR_PROMPT_H

#include "common.h"

/* The vendor's list, as the "buy this" prompt reads it. */

typedef struct {
    int id;
    int kind;
    char pad[12];
    int owned;
} VendorSlot;

typedef struct {
    char pad[0x80];
    int index;
    char pad2[0xBC];
    VendorSlot slots[1];
} VendorPromptState;

#endif

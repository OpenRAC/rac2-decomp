#ifndef STRUCTS_GAMEPLAY_PREPARE_VENDOR_SELECTION_PREVIEW_H
#define STRUCTS_GAMEPLAY_PREPARE_VENDOR_SELECTION_PREVIEW_H

#include "common.h"

typedef struct {
    char pad[0x10]; unsigned char frames, unused11, unused12, triggers;
    char pad14[8]; unsigned int data[1];
} PreviewAnimation;

#endif

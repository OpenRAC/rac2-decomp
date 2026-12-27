#ifndef STRUCTS_LEVELS_PROCESS_HERO_ITEM_ACTION_INPUT_H
#define STRUCTS_LEVELS_PROCESS_HERO_ITEM_ACTION_INPUT_H

#include "common.h"

typedef union ButtonPair {
    struct { unsigned int buffered; unsigned int pressed; } word;
    unsigned long both;
} ButtonPair;

typedef struct InputView {
    unsigned char prefix[0x1A0];
    ButtonPair buttons;
} InputView;

#endif

#ifndef STRUCTS_DELAYED_SLOT_H
#define STRUCTS_DELAYED_SLOT_H

#include "common.h"

/* A sound that starts after some frames. */

/* The eight 8-byte entries hero_queue_delayed_event claims at resident +0x23EC. */
typedef struct {
    short pending;
    short id;
    short timer;
    short arg;
} DelayedSlot;

#endif

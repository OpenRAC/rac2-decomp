#ifndef STRUCTS_MOBY_MOBY_GROUND_SNAPPED_UPDATE_H
#define STRUCTS_MOBY_MOBY_GROUND_SNAPPED_UPDATE_H

#include "common.h"

/* Partial contact view; the external allocation remains incomplete. */
typedef struct {
    char prefix[0x18];
    char *target;
    char reserved[0xC];
    float height;
} ContactView;

#endif

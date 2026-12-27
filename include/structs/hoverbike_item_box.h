#ifndef STRUCTS_HOVERBIKE_ITEM_BOX_H
#define STRUCTS_HOVERBIKE_ITEM_BOX_H

#include "common.h"

/* The shield dome of an item box in the hoverbike race. */

/* The spawned object's state: a jitter table, a scale and a link back to the entity. */
typedef struct {
    float jitter[28];
    float scale;
    unsigned char *owner;
    int timer;
    float age;
} HoverbikeItemBoxVars;

#endif

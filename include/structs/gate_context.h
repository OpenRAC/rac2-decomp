#ifndef STRUCTS_GATE_CONTEXT_H
#define STRUCTS_GATE_CONTEXT_H

#include "common.h"

/* A gate: the parts it moves and the volumes that open and close it. */

typedef struct {
    int child[4];
    int destroy_on_child;
    int close_volume;
    int block_volume;
    int group;
} GateContext;

#endif

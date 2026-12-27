#ifndef STRUCTS_PRISON_GATE_STATE_H
#define STRUCTS_PRISON_GATE_STATE_H

#include "common.h"

/* A gate of the prison and the objects linked to it. */

/* Per-object state of the sliding gate (sliding_gate_update_l14). */
typedef struct {
    int linked[4];
    int f10;
    int f14;
    int f18;
    int group;
} PrisonGateState;

#endif

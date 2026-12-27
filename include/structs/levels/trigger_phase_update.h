#ifndef STRUCTS_LEVELS_TRIGGER_PHASE_UPDATE_H
#define STRUCTS_LEVELS_TRIGGER_PHASE_UPDATE_H

#include "common.h"

typedef struct {
    int source, handle, active, first, second;
    int handles[4];
    int actions[4];
    int pad[3];
    int phase;
} TriggerState;

#endif

#ifndef STRUCTS_BOLT_COUNTER_H
#define STRUCTS_BOLT_COUNTER_H

#include "common.h"

/* The rolling bolt counter: two rows of digits and the bolts still to be added. */

typedef struct {
    int value;
    int timer;
    int age;
    short reserved;
    short state;
} CounterRow;

typedef struct {
    CounterRow rows[2];
    int shown;
    int base;
    int pending;
    int active;
    int falling;
} CounterState;

#endif

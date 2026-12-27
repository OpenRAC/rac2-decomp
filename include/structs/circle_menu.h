#ifndef STRUCTS_CIRCLE_MENU_H
#define STRUCTS_CIRCLE_MENU_H

#include "common.h"

/* One entry of a round menu. */

typedef struct {
    int first, second, color;
    float angle;
    short id;
    short pad;
    int text;
} CircleMenuEntry;

#endif

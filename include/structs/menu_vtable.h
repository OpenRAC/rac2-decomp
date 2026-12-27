#ifndef STRUCTS_MENU_VTABLE_H
#define STRUCTS_MENU_VTABLE_H

#include "common.h"

/* One entry of a menu object's function table: how far to move the pointer, and the function. */

typedef struct {
    char pad[8];
    short n;
    void (*fn)(char *);
} MenuVtable;

typedef struct {
    short pad[4];
    short offset;
    short pad2;
    void (*call)(char *);
} ListVtable;

#endif

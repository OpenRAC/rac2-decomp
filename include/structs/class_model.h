#ifndef STRUCTS_CLASS_MODEL_H
#define STRUCTS_CLASS_MODEL_H

#include "common.h"

/* The head of a class's model and its list of parts. */

typedef struct ModelRec {
    u16 flags;
    u8 pad02[2];
    u32 part_count;
    u16 pad08;
    u8 pad0A[2];
    u16 num_parts;
    u8 pad0E[2];
    u32 end_off;
    int part_off[1];
} ModelRec;

typedef struct PartList {
    u8 pad00[6];
    u8 flag;
    u8 pad07[5];
    u8 used;
    u8 pad0D[0x3B];
    u32 entries[1];
} PartList;

#endif

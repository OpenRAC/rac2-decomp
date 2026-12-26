#ifndef GLOBALS_TIE_CLASS_ENTRY_H
#define GLOBALS_TIE_CLASS_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_tie_class_table: ListOverrideObject by tie class. */
typedef struct TieClassEntry {
    /* 0x000 */ void *lod_tables[3];
    /* 0x00C */ u8 lod_counts[3];
    /* 0x00F */ u8 count;
    /* 0x010 */ u8 pad_010[0x4];
    /* 0x014 */ f32 lod_distance_1;
    /* 0x018 */ f32 lod_distance_2;
    /* 0x01C */ void *rows;
    /* 0x020 */ void *first_instance;
    /* 0x024 */ u8 pad_024[0xC];
    /* 0x030 */ char *table;
    /* 0x034 */ u8 *unk_034;
    /* 0x038 */ s16 unk_038;
    /* 0x03A */ u8 pad_03A[0x4];
    /* 0x03E */ u16 instance_count;
    /* 0x040 */ f32 scale;
    /* 0x044 */ u8 pad_044[0x2];
    /* 0x046 */ u16 class_slot;
    /* 0x048 */ f32 scale_048;
    /* 0x04C */ u8 pad_04C[0x4];
    /* 0x050 */ Vec4 sphere;
} TieClassEntry;

#endif

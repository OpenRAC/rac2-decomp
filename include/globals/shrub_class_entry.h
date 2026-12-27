#ifndef GLOBALS_SHRUB_CLASS_ENTRY_H
#define GLOBALS_SHRUB_CLASS_ENTRY_H
#include "common.h"

/* One entry of g_shrub_class_table_l00: ShrubClass pointers by class. */
typedef struct ShrubClassEntry {
    /* 0x000 */ u8 pad_000[0xC];
    /* 0x00C */ f32 radius;
    /* 0x010 */ f32 scale;
    /* 0x014 */ u8 pad_014[0x2];
    /* 0x016 */ u16 instance_count;
    /* 0x018 */ void *first_instance;
    /* 0x01C */ f32 *mip_packet;
    /* 0x020 */ f32 scale_020;
} ShrubClassEntry;

#endif

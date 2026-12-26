#ifndef GLOBALS_CONTROL_ZONE_ENTRY_H
#define GLOBALS_CONTROL_ZONE_ENTRY_H
#include "common.h"

/* One entry of g_control_zone_table: entries indexed by moby. */
typedef struct ControlZoneEntry {
    /* 0x000 */ f32 unk_000;
    /* 0x004 */ f32 unk_004;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ u8 pad_00C[0x10];
    /* 0x01C */ void *vars;
} ControlZoneEntry;

#endif

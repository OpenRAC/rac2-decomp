#ifndef GLOBALS_TURRET_BEAM_ENTRY_H
#define GLOBALS_TURRET_BEAM_ENTRY_H
#include "common.h"

/* One entry of g_turret_beam_table: TurretBeam entries. */
typedef struct TurretBeamEntry {
    /* 0x000 */ f32 size;
    /* 0x004 */ u8 pad_004[0xC];
    /* 0x010 */ f32 pos[3];
    /* 0x01C */ f32 alpha;
} TurretBeamEntry;

#endif

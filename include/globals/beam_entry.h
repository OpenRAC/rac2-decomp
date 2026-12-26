#ifndef GLOBALS_BEAM_ENTRY_H
#define GLOBALS_BEAM_ENTRY_H
#include "common.h"
#include "structs/vector.h"

/* One entry of g_beam_records: Entry05 records. */
typedef struct BeamEntry {
    /* 0x000 */ VecQuad position;
    /* 0x010 */ VecQuad next;
    /* 0x020 */ VecQuad offset;
    /* 0x030 */ VecQuad origin;
    /* 0x040 */ char *owner;
    /* 0x044 */ s32 mode;
    /* 0x048 */ f32 progress;
    /* 0x04C */ s32 hit;
} BeamEntry;

#endif

#ifndef PVARS_RECORD_H
#define PVARS_RECORD_H

#include "common.h"

/*
 * Class 2580.
 * Its update: turn_record_update_l09.
 */
typedef struct RecordVars {
    /* 0x000 */ s64 tie_group;
    /* 0x008 */ f32 unk_008;
    /* 0x00C */ u8 pad_00C[0xC4E];
    /* 0xC5A */ u8 unk_C5A;
    /* 0xC5B */ u8 pad_C5B[0x1315];
} RecordVars;

typedef char RecordVarsSizeCheck[(sizeof(RecordVars) == 0x1F70) ? 1 : -1];

#endif /* PVARS_RECORD_H */

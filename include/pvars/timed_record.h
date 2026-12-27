#ifndef PVARS_TIMED_RECORD_H
#define PVARS_TIMED_RECORD_H

#include "common.h"

/*
 * Classes 3933, 4494.
 * Its update: timed_record_update.
 */
typedef struct TimedRecordVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 hit_delay;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 damage;
} TimedRecordVars;

#endif /* PVARS_TIMED_RECORD_H */

#ifndef PVARS_INFILTRATOR_LOCK_H
#define PVARS_INFILTRATOR_LOCK_H

#include "common.h"
#include "structs/moby.h"

struct Moby;

/* Moby.state */
enum InfiltratorLockState {
    INFILTRATOR_LOCK_WAITS = 1,
    INFILTRATOR_LOCK_TAKES_HERO = 2,
    INFILTRATOR_LOCK_TURNS_VIEW = 3,
    INFILTRATOR_LOCK_STARTS_PUZZLE = 4,
    INFILTRATOR_LOCK_WAITS_FOR_PUZZLE = 5,
    INFILTRATOR_LOCK_PUZZLE_RUNS = 6,
    INFILTRATOR_LOCK_IS_SOLVED = 7,
    INFILTRATOR_LOCK_IS_OPEN = 8,
    INFILTRATOR_LOCK_SHOWS_MENU = 9 /* in the museum */
};

/*
 * Class 2857 (MOBY_CLASS_INFILTRATOR_LOCK).
 * Its update: infiltrator_lock_update.
 */
typedef struct InfiltratorLockVars {
    /* 0x00 */ s32 child_ids[2];
    /* 0x08 */ s32 cleanup_id;
    /* 0x0C */ s32 track_ids[14];
    /* 0x44 */ u16 settings;
    /* 0x46 */ u8 pad_46[0x2];
    /* 0x48 */ s32 duration;
    /* 0x4C */ s32 limit;
    /* 0x50 */ s32 music;
    /* 0x54 */ s32 volume;
    /* 0x58 */ struct Moby *child;
    /* 0x5C */ void *unk_5C;
    /* 0x60 */ s32 completed;
    /* 0x64 */ s32 active_gadget_item;
    /* 0x68 */ s32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ s32 resume;
    /* 0x74 */ u8 pad_74[0xC];
} InfiltratorLockVars;

typedef char InfiltratorLockVarsSizeCheck[(sizeof(InfiltratorLockVars) == 0x80) ? 1 : -1];

#endif /* PVARS_INFILTRATOR_LOCK_H */

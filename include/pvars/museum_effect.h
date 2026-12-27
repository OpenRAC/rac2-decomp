#ifndef PVARS_MUSEUM_EFFECT_H
#define PVARS_MUSEUM_EFFECT_H

#include "common.h"

struct Moby;

/*
 * Class 4882.
 * Its update: museum_exhibit_update.
 */
typedef struct MuseumEffectVars {
    /* 0x00 */ s32 child_ids[2];
    /* 0x08 */ s32 cleanup_id;
    /* 0x0C */ s32 track_ids[14];
    /* 0x44 */ u16 settings;
    /* 0x46 */ u8 pad_46[0x2];
    /* 0x48 */ s32 duration;
    /* 0x4C */ s32 limit;
    /* 0x50 */ struct Moby *holder;
    /* 0x54 */ void *menu;
    /* 0x58 */ s32 completed;
    /* 0x5C */ s32 saved;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 pad_68[0x8];
} MuseumEffectVars;

typedef char MuseumEffectVarsSizeCheck[(sizeof(MuseumEffectVars) == 0x70) ? 1 : -1];

#endif /* PVARS_MUSEUM_EFFECT_H */

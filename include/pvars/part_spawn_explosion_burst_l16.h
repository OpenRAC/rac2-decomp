#ifndef PVARS_PART_SPAWN_EXPLOSION_BURST_L16_H
#define PVARS_PART_SPAWN_EXPLOSION_BURST_L16_H

#include "common.h"

/*
 * Classes 3758, 3777, 4458, 4581, 4840, 5021.
 * Its update: explosion_update, moby_register_callback, museum_run_follow_up_step, timed_effect_update.
 */
typedef struct PartL16SpawnExplosionBurstVars {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 delay;
    /* 0x06 */ u8 pad_06[0x2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 spread;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 mode;
    /* 0x20 */ s32 ring_count;
    /* 0x24 */ s32 ring_size;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 c2c;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 is_bright;
} PartL16SpawnExplosionBurstVars;

#endif /* PVARS_PART_SPAWN_EXPLOSION_BURST_L16_H */

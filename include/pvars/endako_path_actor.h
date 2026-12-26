#ifndef PVARS_ENDAKO_PATH_ACTOR_H
#define PVARS_ENDAKO_PATH_ACTOR_H

#include "structs/moby_blocks.h"

/*
 * Class 4092 (MOBY_CLASS_MEGACORP_RIVET_BOT).
 * Its update: UpdateEndakoPathActor.
 */
typedef struct EndakoPathActorVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ MoveController move;
    /* 0x1F0 */ AimTarget aim;
    /* 0x210 */ s32 unk_210;
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ f32 distance;
    /* 0x21C */ u8 pad_21C[0x64];
    /* 0x280 */ f32 unk_280;
    /* 0x284 */ u8 pad_284[0x4];
    /* 0x288 */ f32 unk_288;
    /* 0x28C */ u8 pad_28C[0x74];
    /* 0x300 */ f32 unk_300;
    /* 0x304 */ u8 pad_304[0x4];
    /* 0x308 */ f32 unk_308;
    /* 0x30C */ u8 pad_30C[0x24];
    /* 0x330 */ s16 unk_330;
    /* 0x332 */ s16 timer;
    /* 0x334 */ u8 pad_334[0x2];
    /* 0x336 */ s16 unk_336;
    /* 0x338 */ u8 pad_338[0x4];
    /* 0x33C */ f32 unk_33C;
    /* 0x340 */ f32 unk_340;
    /* 0x344 */ u8 pad_344[0x4];
    /* 0x348 */ f32 unk_348;
    /* 0x34C */ s32 unk_34C;
    /* 0x350 */ s32 slot;
    /* 0x354 */ s16 unk_354;
    /* 0x356 */ s16 unk_356;
    /* 0x358 */ u8 pad_358[0x88];
} EndakoPathActorVars;

typedef char EndakoPathActorVarsSizeCheck[(sizeof(EndakoPathActorVars) == 0x3E0) ? 1 : -1];

#endif /* PVARS_ENDAKO_PATH_ACTOR_H */

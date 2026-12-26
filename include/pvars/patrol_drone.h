#ifndef PVARS_PATROL_DRONE_H
#define PVARS_PATROL_DRONE_H

#include "structs/moby_blocks.h"

/*
 * Class 3376.
 * Its update: patrol_drone_update.
 */
typedef struct PatrolDroneVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ MoveController move;
    /* 0x140 */ AimTarget aim;
    /* 0x160 */ HitReaction reaction;
    /* 0x210 */ u8 pad_210[0x64];
    /* 0x274 */ f32 angle_274;
    /* 0x278 */ f32 angle_278;
    /* 0x27C */ u8 pad_27C[0x4];
    /* 0x280 */ f32 unk_280;
    /* 0x284 */ u8 pad_284[0x54];
    /* 0x2D8 */ f32 unk_2D8;
    /* 0x2DC */ u8 pad_2DC[0x1C];
    /* 0x2F8 */ f32 unk_2F8;
    /* 0x2FC */ u8 pad_2FC[0x14];
    /* 0x310 */ s32 unk_310;
    /* 0x314 */ s32 unk_314;
    /* 0x318 */ s32 unk_318;
    /* 0x31C */ u8 pad_31C[0x4];
    /* 0x320 */ u32 unk_320;
    /* 0x324 */ s32 save;
    /* 0x328 */ s16 unk_328;
    /* 0x32A */ s16 wrap;
    /* 0x32C */ f32 unk_32C;
    /* 0x330 */ f32 unk_330[4];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ f32 unk_350[4];
    /* 0x360 */ f32 unk_360[4];
    /* 0x370 */ f32 unk_370[4];
    /* 0x380 */ f32 unk_380;
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ f32 unk_388;
    /* 0x38C */ f32 unk_38C;
    /* 0x390 */ f32 point[4];
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ f32 unk_3A4;
    /* 0x3A8 */ f32 unk_3A8;
    /* 0x3AC */ Moby *target;
    /* 0x3B0 */ f32 unk_3B0;
    /* 0x3B4 */ f32 unk_3B4;
    /* 0x3B8 */ f32 unk_3B8;
    /* 0x3BC */ f32 unk_3BC;
    /* 0x3C0 */ f32 unk_3C0;
    /* 0x3C4 */ f32 unk_3C4;
    /* 0x3C8 */ f32 unk_3C8;
    /* 0x3CC */ f32 unk_3CC;
    /* 0x3D0 */ f32 unk_3D0;
    /* 0x3D4 */ s16 unk_3D4;
    /* 0x3D6 */ s16 unk_3D6;
    /* 0x3D8 */ f32 unk_3D8;
    /* 0x3DC */ f32 angle_3DC;
    /* 0x3E0 */ f32 angle_3E0;
    /* 0x3E4 */ f32 unk_3E4;
    /* 0x3E8 */ f32 unk_3E8;
    /* 0x3EC */ f32 keep;
    /* 0x3F0 */ s32 sound;
    /* 0x3F4 */ u8 pad_3F4[0xC];
    /* 0x400 */ f32 unk_400;
    /* 0x404 */ f32 unk_404;
    /* 0x408 */ f32 unk_408;
    /* 0x40C */ u8 pad_40C[0x4];
    /* 0x410 */ s16 timer_410;
    /* 0x412 */ s16 unk_412;
    /* 0x414 */ f32 unk_414;
    /* 0x418 */ f32 unk_418;
    /* 0x41C */ f32 unk_41C;
    /* 0x420 */ s16 unk_420;
    /* 0x422 */ s16 unk_422;
    /* 0x424 */ s16 unk_424;
    /* 0x426 */ s16 unk_426;
    /* 0x428 */ u8 unk_428;
    /* 0x429 */ u8 unk_429;
    /* 0x42A */ u8 timer_42A;
    /* 0x42B */ u8 unk_42B;
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ f32 unk_430;
    /* 0x434 */ f32 unk_434;
    /* 0x438 */ u8 pad_438[0x4];
    /* 0x43C */ f32 unk_43C;
    /* 0x440 */ u8 unk_440;
    /* 0x441 */ u8 unk_441;
    /* 0x442 */ u8 pad_442[0x2];
    /* 0x444 */ s32 unk_444;
    /* 0x448 */ s32 unk_448;
    /* 0x44C */ s32 unk_44C;
} PatrolDroneVars;

typedef char PatrolDroneVarsSizeCheck[(sizeof(PatrolDroneVars) == 0x450) ? 1 : -1];

#endif /* PVARS_PATROL_DRONE_H */

#ifndef PVARS_SPACE_SHIP_H
#define PVARS_SPACE_SHIP_H

#include "structs/moby_blocks.h"

/*
 * Class 3595.
 * Its update: space_ship_update.
 */
typedef struct SpaceShipVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ u8 pad_050[0x10];
    /* 0x060 */ HitReaction reaction;
    /* 0x110 */ MoveController move;
    /* 0x200 */ f32 unk_200[4];
    /* 0x210 */ u8 pad_210[0x110];
    /* 0x320 */ s16 unk_320;
    /* 0x322 */ s16 unk_322;
    /* 0x324 */ s16 unk_324;
    /* 0x326 */ s16 unk_326;
    /* 0x328 */ s16 unk_328;
    /* 0x32A */ s16 unk_32A;
    /* 0x32C */ s16 unk_32C;
    /* 0x32E */ s16 unk_32E;
    /* 0x330 */ f32 unk_330;
    /* 0x334 */ f32 unk_334;
    /* 0x338 */ f32 unk_338;
    /* 0x33C */ f32 unk_33C;
    /* 0x340 */ u8 pad_340[0x4];
    /* 0x344 */ s32 unk_344;
    /* 0x348 */ u8 pad_348[0x4];
    /* 0x34C */ s16 unk_34C;
    /* 0x34E */ s16 unk_34E;
    /* 0x350 */ s16 unk_350;
    /* 0x352 */ u16 unk_352;
    /* 0x354 */ s16 previous_lane;
    /* 0x356 */ s16 entry_end;
    /* 0x358 */ u8 pad_358[0x6];
    /* 0x35E */ s16 unk_35E;
    /* 0x360 */ f32 unk_360[4];
    /* 0x370 */ u8 pad_370[0x8];
    /* 0x378 */ s16 unk_378;
    /* 0x37A */ u8 pad_37A[0x2];
    /* 0x37C */ s32 unk_37C;
    /* 0x380 */ s16 unk_380;
    /* 0x382 */ u8 pad_382[0x2];
    /* 0x384 */ s16 unk_384;
    /* 0x386 */ s16 unk_386;
    /* 0x388 */ void *end_effect;
    /* 0x38C */ f32 unk_38C;
    /* 0x390 */ f32 unk_390[4];
    /* 0x3A0 */ f32 unk_3A0;
    /* 0x3A4 */ u16 range_side;
    /* 0x3A6 */ s16 reload_attack_mode;
    /* 0x3A8 */ f32 unk_3A8;
    /* 0x3AC */ Moby *lane_target;
    /* 0x3B0 */ f32 unk_3B0[4];
    /* 0x3C0 */ u8 pad_3C0[0x10];
    /* 0x3D0 */ s32 facing_hero;
    /* 0x3D4 */ s32 unk_3D4;
    /* 0x3D8 */ s32 unk_3D8;
    /* 0x3DC */ f32 flt;
    /* 0x3E0 */ f32 range;
    /* 0x3E4 */ f32 unk_3E4;
    /* 0x3E8 */ f32 unk_3E8;
    /* 0x3EC */ s32 unk_3EC;
    /* 0x3F0 */ f32 unk_3F0[4];
    /* 0x400 */ f32 unk_400[4];
    /* 0x410 */ f32 unk_410;
    /* 0x414 */ f32 unk_414;
    /* 0x418 */ s32 unk_418;
    /* 0x41C */ s16 unk_41C;
    /* 0x41E */ s16 unk_41E;
    /* 0x420 */ u8 pad_420[0x10];
    /* 0x430 */ s16 unk_430;
    /* 0x432 */ u8 pad_432[0x8];
    /* 0x43A */ s16 unk_43A;
    /* 0x43C */ f32 unk_43C;
    /* 0x440 */ s32 child;
    /* 0x444 */ void *second_part;
    /* 0x448 */ void *wreck_part;
    /* 0x44C */ f32 unk_44C;
    /* 0x450 */ u8 pad_450[0x8];
    /* 0x458 */ s32 brake;
    /* 0x45C */ u8 pad_45C[0x4];
    /* 0x460 */ s16 space_ship_tilt;
    /* 0x462 */ u8 pad_462[0x2];
    /* 0x464 */ s32 unk_464;
    /* 0x468 */ s16 unk_468;
    /* 0x46A */ s16 unk_46A;
    /* 0x46C */ u8 pad_46C[0x80];
    /* 0x4EC */ s32 unk_4EC;
} SpaceShipVars;

typedef char SpaceShipVarsSizeCheck[(sizeof(SpaceShipVars) == 0x4F0) ? 1 : -1];

#endif /* PVARS_SPACE_SHIP_H */

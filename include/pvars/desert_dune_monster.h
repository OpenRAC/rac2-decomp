#ifndef PVARS_DESERT_DUNE_MONSTER_H
#define PVARS_DESERT_DUNE_MONSTER_H

#include "structs/moby_blocks.h"

/*
 * Class 4098 (MOBY_CLASS_DESERT_DUNE_MONSTER).
 * Its update: dune_monster_update.
 */
typedef struct DesertDuneMonsterVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ BreakableParts parts;
    /* 0x114 */ u8 pad_114[0xC];
    /* 0x120 */ f32 unk_120[4];
    /* 0x130 */ u8 pad_130[0x10];
    /* 0x140 */ f32 unk_140[4];
    /* 0x150 */ u8 pad_150[0x14];
    /* 0x164 */ s32 unk_164;
    /* 0x168 */ u8 pad_168[0x8];
    /* 0x170 */ f32 unk_170[4];
    /* 0x180 */ f32 unk_180[4];
    /* 0x190 */ f32 movement[4];
    /* 0x1A0 */ f32 unk_1A0[4];
    /* 0x1B0 */ s16 unk_1B0;
    /* 0x1B2 */ u8 pad_1B2[0x2];
    /* 0x1B4 */ s16 unk_1B4;
    /* 0x1B6 */ s16 unk_1B6;
    /* 0x1B8 */ s16 unk_1B8;
    /* 0x1BA */ u16 unk_1BA;
    /* 0x1BC */ s16 unk_1BC;
    /* 0x1BE */ s16 unk_1BE;
    /* 0x1C0 */ u8 pad_1C0[0x4];
    /* 0x1C4 */ f32 height;
    /* 0x1C8 */ f32 unk_1C8;
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ s32 plane_list_index_1D0;
    /* 0x1D4 */ s32 face_box_index_1D4;
    /* 0x1D8 */ s32 plane_list_index_1D8;
    /* 0x1DC */ s32 face_box_index_1DC;
    /* 0x1E0 */ s32 corner_box_index;
    /* 0x1E4 */ s32 unk_1E4;
    /* 0x1E8 */ s32 handle_1E8;
    /* 0x1EC */ s32 handle_1EC;
    /* 0x1F0 */ f32 unk_1F0;
    /* 0x1F4 */ f32 sweep;
    /* 0x1F8 */ void *unk_1F8;
    /* 0x1FC */ void *unk_1FC;
    /* 0x200 */ void *unk_200;
    /* 0x204 */ s32 unk_204;
    /* 0x208 */ f32 speed_208;
    /* 0x20C */ u8 unk_20C;
    /* 0x20D */ u8 unk_20D;
    /* 0x20E */ u8 unk_20E;
    /* 0x20F */ u8 unk_20F;
    /* 0x210 */ u8 pad_210[0x8];
    /* 0x218 */ u8 unk_218;
    /* 0x219 */ u8 unk_219;
    /* 0x21A */ s16 unk_21A;
    /* 0x21C */ f32 speed_21C;
    /* 0x220 */ u8 pad_220[0x4];
    /* 0x224 */ s32 unk_224;
    /* 0x228 */ s32 unk_228;
    /* 0x22C */ Moby *child;
} DesertDuneMonsterVars;

typedef char DesertDuneMonsterVarsSizeCheck[(sizeof(DesertDuneMonsterVars) == 0x230) ? 1 : -1];

#endif /* PVARS_DESERT_DUNE_MONSTER_H */

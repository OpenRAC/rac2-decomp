#ifndef PVARS_CRAWLER_H
#define PVARS_CRAWLER_H

#include "structs/moby_blocks.h"

/* Moby.state */
enum CrawlerState {
    CRAWLER_STARTS = 0,
    CRAWLER_WAITS = 1,
    CRAWLER_DIGS = 2,
    CRAWLER_WAITS_TO_RISE = 3,
    CRAWLER_LEAPS = 4,
    CRAWLER_LANDS = 5,
    CRAWLER_WANDERS = 6,
    CRAWLER_HUNTS = 7,
    CRAWLER_ATTACKS = 8,
    CRAWLER_IS_HIT = 9,
    CRAWLER_TURNS_BACK = 10,
    CRAWLER_DIES = 11
};

/*
 * Class 2502 (MOBY_CLASS_SPITTING_DUNE_CRAWLER).
 * Its update: UpdateTaboraChaseEnemyAI.
 */
typedef struct CrawlerVars {
    /* 0x000 */ MobyBlocks blocks;
    /* 0x020 */ TargetInfo info;
    /* 0x050 */ HitReaction reaction;
    /* 0x100 */ BreakableParts parts;
    /* 0x114 */ u8 pad_114[0xC];
    /* 0x120 */ MoveController move;
    /* 0x210 */ f32 search_center[4];
    /* 0x220 */ u8 pad_220[0x10];
    /* 0x230 */ f32 goal[4];
    /* 0x240 */ u8 pad_240[0x8];
    /* 0x248 */ f32 unk_248;
    /* 0x24C */ u8 pad_24C[0x4];
    /* 0x250 */ s32 hit;
    /* 0x254 */ s32 mood;
    /* 0x258 */ u8 pad_258[0x8];
    /* 0x260 */ JointTurn neck_turns[3];
    /* 0x3E0 */ f32 target_position[4];
    /* 0x3F0 */ f32 point[4];
    /* 0x400 */ s32 moby_index_400;
    /* 0x404 */ s32 handle;
    /* 0x408 */ s16 near_range;
    /* 0x40A */ u16 unk_40A;
    /* 0x40C */ u8 wake_mode;
    /* 0x40D */ u8 attack_kind;
    /* 0x40E */ s16 far_range;
    /* 0x410 */ s32 face_box_index_410;
    /* 0x414 */ s32 near_group;
    /* 0x418 */ s32 edge_box_index_418;
    /* 0x41C */ s32 face_box_index_41C;
    /* 0x420 */ s32 far_group;
    /* 0x424 */ s32 edge_box_index_424;
    /* 0x428 */ s32 shape_index;
    /* 0x42C */ s32 unk_42C;
    /* 0x430 */ s32 hit_frames;
    /* 0x434 */ f32 ground_z;
    /* 0x438 */ u8 pad_438[0x8];
    /* 0x440 */ s32 delay;
    /* 0x444 */ u8 pad_444[0x4];
    /* 0x448 */ s32 chase_frames;
    /* 0x44C */ s32 wander_frames;
    /* 0x450 */ s32 unk_450;
    /* 0x454 */ u8 pad_454[0xC];
    /* 0x460 */ f32 pitch_velocity;
    /* 0x464 */ f32 roll_velocity;
    /* 0x468 */ s32 moby_index_468;
    /* 0x46C */ f32 unk_46C;
    /* 0x470 */ f32 unk_470;
    /* 0x474 */ s32 unk_474;
    /* 0x478 */ u8 pad_478[0x8];
    /* 0x480 */ s32 stuck_count;
    /* 0x484 */ s32 sound;
    /* 0x488 */ s32 sound_488;
    /* 0x48C */ s32 alert_frames;
} CrawlerVars;

typedef char CrawlerVarsSizeCheck[(sizeof(CrawlerVars) == 0x490) ? 1 : -1];

#endif /* PVARS_CRAWLER_H */

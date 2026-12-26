#ifndef PVARS_SKILL_POINT_ZONE_H
#define PVARS_SKILL_POINT_ZONE_H

#include "common.h"

/*
 * Class 3293.
 * Its update: skill_point_zone_update.
 */
typedef struct SkillPointZoneVars {
    /* 0x00 */ s32 cuboid_index_00;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ s32 line_kind;
    /* 0x14 */ s32 frames_inside;
    /* 0x18 */ s32 cuboid_index_18;
    /* 0x1C */ s32 cuboid_index_1C;
    /* 0x20 */ u8 pad_20[0xC];
    /* 0x2C */ s32 hero_cranked;
    /* 0x30 */ s32 has_spoken;
    /* 0x34 */ s32 cuboid_index_34;
    /* 0x38 */ u8 pad_38[0x8];
} SkillPointZoneVars;

typedef char SkillPointZoneVarsSizeCheck[(sizeof(SkillPointZoneVars) == 0x40) ? 1 : -1];

#endif /* PVARS_SKILL_POINT_ZONE_H */

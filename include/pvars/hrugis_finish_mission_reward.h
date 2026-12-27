#ifndef PVARS_HRUGIS_FINISH_MISSION_REWARD_H
#define PVARS_HRUGIS_FINISH_MISSION_REWARD_H

#include "common.h"

/*
 * Class 4437.
 * Its update: UpdateHrugisController.
 */
typedef struct HrugisFinishMissionRewardVars {
    /* 0x00 */ s32 index;
    /* 0x04 */ u8 pad_04[0x1C];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 linked_moby;
    /* 0x28 */ s32 moby;
    /* 0x2C */ s32 next_moby;
    /* 0x30 */ u8 pad_30[0x4];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 pad_38[0x8];
    /* 0x40 */ s32 timer_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ s32 unk_4C;
    /* 0x50 */ s32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ s32 timer_58;
    /* 0x5C */ s32 unk_5C;
    /* 0x60 */ u8 pad_60[0x10];
} HrugisFinishMissionRewardVars;

typedef char HrugisFinishMissionRewardVarsSizeCheck[(sizeof(HrugisFinishMissionRewardVars) == 0x70) ? 1 : -1];

#endif /* PVARS_HRUGIS_FINISH_MISSION_REWARD_H */

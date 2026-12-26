#ifndef PVARS_HRUGIS_FINISH_MISSION_REWARD_H
#define PVARS_HRUGIS_FINISH_MISSION_REWARD_H

#include "common.h"

/*
 * Class 4437.
 * Its update: UpdateHrugisController.
 */
typedef struct HrugisFinishMissionRewardVars {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 linked_moby;
    /* 0x28 */ u8 pad_28[0x4];
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 timer_40;
    /* 0x44 */ u8 pad_44[0x4];
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 pad_4C[0xC];
    /* 0x58 */ s32 timer_58;
    /* 0x5C */ u8 pad_5C[0x14];
} HrugisFinishMissionRewardVars;

typedef char HrugisFinishMissionRewardVarsSizeCheck[(sizeof(HrugisFinishMissionRewardVars) == 0x70) ? 1 : -1];

#endif /* PVARS_HRUGIS_FINISH_MISSION_REWARD_H */

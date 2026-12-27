#ifndef PVARS_DAMOSEL_GROUP_TRIGGER_H
#define PVARS_DAMOSEL_GROUP_TRIGGER_H

#include "common.h"
#include "structs/cam_override.h"

/*
 * Class 3841.
 * Its update: UpdateDamoselGroupTriggerController.
 */
typedef struct DamoselGroupTriggerVars {
    /* 0x000 */ u8 pad_000[0x44];
    /* 0x044 */ s32 cuboid_index_44;
    /* 0x048 */ u8 pad_048[0x38];
    /* 0x080 */ CamOverride *camera; /* while the hero is near the group */
    /* 0x084 */ s32 cuboid_index_84;
    /* 0x088 */ s32 mode;
    /* 0x08C */ f32 unk_8C;
    /* 0x090 */ u8 pad_090[0x10];
    /* 0x0A0 */ s16 group_flags[4];
    /* 0x0A8 */ s16 is_started;
    /* 0x0AA */ s16 random_delay;
    /* 0x0AC */ s16 is_active;
    /* 0x0AE */ s16 chosen;
    /* 0x0B0 */ s32 mission;
    /* 0x0B4 */ s32 done_mission;
    /* 0x0B8 */ s32 group_flag;
    /* 0x0BC */ s32 start_mission;
    /* 0x0C0 */ s32 moby_to_switch_on;
    /* 0x0C4 */ s32 first_actor;
    /* 0x0C8 */ s32 second_actor;
    /* 0x0CC */ s32 third_actor;
    /* 0x0D0 */ s32 first_flagged;
    /* 0x0D4 */ s32 second_flagged;
    /* 0x0D8 */ s32 protopet;
    /* 0x0DC */ s32 linked_moby;
    /* 0x0E0 */ s32 condition_list;
    /* 0x0E4 */ s32 placed_moby;
    /* 0x0E8 */ s32 flag_to_mark;
    /* 0x0EC */ u8 pad_0EC[0x14];
    /* 0x100 */ s32 reach;
    /* 0x104 */ s32 request_key;
    /* 0x108 */ u8 pad_108[0x8];
} DamoselGroupTriggerVars;

typedef char DamoselGroupTriggerVarsSizeCheck[(sizeof(DamoselGroupTriggerVars) == 0x110) ? 1 : -1];

#endif /* PVARS_DAMOSEL_GROUP_TRIGGER_H */

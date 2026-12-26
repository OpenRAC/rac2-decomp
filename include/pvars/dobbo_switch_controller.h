#ifndef PVARS_DOBBO_SWITCH_CONTROLLER_H
#define PVARS_DOBBO_SWITCH_CONTROLLER_H

#include "common.h"

/*
 * Class 3485.
 * Its update: switch_controller_update.
 */
typedef struct DobboSwitchControllerVars {
    /* 0x000 */ s32 trigger_id_00;
    /* 0x004 */ s32 trigger_id_04;
    /* 0x008 */ u8 pad_008[0x4];
    /* 0x00C */ s32 trigger_id_0C;
    /* 0x010 */ s32 trigger_id_10;
    /* 0x014 */ u8 pad_014[0xC];
    /* 0x020 */ s32 slot;
    /* 0x024 */ s32 moby_index_24;
    /* 0x028 */ u8 pad_028[0x4];
    /* 0x02C */ s32 first_linked_moby;
    /* 0x030 */ s32 moby_index_30;
    /* 0x034 */ s32 moby_index_34;
    /* 0x038 */ s32 moby_index_38;
    /* 0x03C */ s32 moby_index_3C;
    /* 0x040 */ s32 first_switch;
    /* 0x044 */ u8 pad_044[0x4];
    /* 0x048 */ s32 first_value;
    /* 0x04C */ s32 first_group;
    /* 0x050 */ s32 linked_index_50;
    /* 0x054 */ s32 second_group;
    /* 0x058 */ s32 linked_moby;
    /* 0x05C */ s32 link_index;
    /* 0x060 */ s32 reward_moby;
    /* 0x064 */ s32 linked_index_64;
    /* 0x068 */ s32 linked_index_68;
    /* 0x06C */ s32 second_switch;
    /* 0x070 */ s32 request_key_70;
    /* 0x074 */ s32 request;
    /* 0x078 */ s32 request_key_78;
    /* 0x07C */ s32 second_linked_moby;
    /* 0x080 */ u8 pad_080[0xD0];
} DobboSwitchControllerVars;

typedef char DobboSwitchControllerVarsSizeCheck[(sizeof(DobboSwitchControllerVars) == 0x150) ? 1 : -1];

#endif /* PVARS_DOBBO_SWITCH_CONTROLLER_H */

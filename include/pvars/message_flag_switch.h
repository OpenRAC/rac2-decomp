#ifndef PVARS_MESSAGE_FLAG_SWITCH_H
#define PVARS_MESSAGE_FLAG_SWITCH_H

#include "common.h"

/*
 * Class 4722.
 * Its update: message_flag_switch_update.
 */
typedef struct MessageFlagSwitchVars {
    /* 0x00 */ s32 cuboid_index_00;
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ u8 pad_08[0x8];
    /* 0x10 */ s32 request_key_10;
    /* 0x14 */ s32 request;
    /* 0x18 */ s32 request_key_18;
    /* 0x1C */ u8 pad_1C[0x4];
} MessageFlagSwitchVars;

typedef char MessageFlagSwitchVarsSizeCheck[(sizeof(MessageFlagSwitchVars) == 0x20) ? 1 : -1];

#endif /* PVARS_MESSAGE_FLAG_SWITCH_H */

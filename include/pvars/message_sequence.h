#ifndef PVARS_MESSAGE_SEQUENCE_H
#define PVARS_MESSAGE_SEQUENCE_H

#include "common.h"

/*
 * Class 3153.
 * Its update: message_sequence_update.
 */
typedef struct MessageSequenceVars {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 cuboid_index;
    /* 0x10 */ u8 pad_10[0x10];
} MessageSequenceVars;

typedef char MessageSequenceVarsSizeCheck[(sizeof(MessageSequenceVars) == 0x20) ? 1 : -1];

#endif /* PVARS_MESSAGE_SEQUENCE_H */

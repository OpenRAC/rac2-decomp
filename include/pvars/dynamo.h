#ifndef PVARS_DYNAMO_H
#define PVARS_DYNAMO_H

#include "common.h"

/*
 * Its update: dynamo_update.
 */
typedef struct DynamoVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0xC];
    /* 0x18 */ u8 *target;
} DynamoVars;

#endif /* PVARS_DYNAMO_H */

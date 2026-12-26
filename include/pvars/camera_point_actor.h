#ifndef PVARS_CAMERA_POINT_ACTOR_H
#define PVARS_CAMERA_POINT_ACTOR_H

#include "common.h"

/*
 * Class 2853.
 * Its update: camera_point_actor_update.
 */
typedef struct CameraPointActorVars {
    /* 0x000 */ u8 pad_000[0x1C];
    /* 0x01C */ s32 request_key;
    /* 0x020 */ s32 request;
    /* 0x024 */ u8 pad_024[0x5C];
    /* 0x080 */ s32 unk_080;
    /* 0x084 */ u32 unk_084;
    /* 0x088 */ f32 unk_088;
    /* 0x08C */ f32 unk_08C;
    /* 0x090 */ s32 timer;
    /* 0x094 */ u8 pad_094[0x4];
    /* 0x098 */ f32 unk_098;
    /* 0x09C */ u8 pad_09C[0x40];
    /* 0x0DC */ s32 unk_0DC;
    /* 0x0E0 */ u8 pad_0E0[0xB0];
} CameraPointActorVars;

typedef char CameraPointActorVarsSizeCheck[(sizeof(CameraPointActorVars) == 0x190) ? 1 : -1];

#endif /* PVARS_CAMERA_POINT_ACTOR_H */

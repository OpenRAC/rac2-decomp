#ifndef PVARS_ENDAKO_CAMERA_CONSOLE_H
#define PVARS_ENDAKO_CAMERA_CONSOLE_H

#include "common.h"

/*
 * Class 2377.
 * Its update: camera_console_update.
 */
typedef struct EndakoCameraConsoleVars {
    /* 0x000 */ s32 linked_moby;
    /* 0x004 */ s32 indices[3];
    /* 0x010 */ u8 pad_010[0xC];
    /* 0x01C */ s32 shot_moby;
    /* 0x020 */ s32 moby_to_flag;
    /* 0x024 */ u8 pad_024[0xC];
    /* 0x030 */ s32 current;
    /* 0x034 */ u8 pad_034[0xFC];
} EndakoCameraConsoleVars;

typedef char EndakoCameraConsoleVarsSizeCheck[(sizeof(EndakoCameraConsoleVars) == 0x130) ? 1 : -1];

#endif /* PVARS_ENDAKO_CAMERA_CONSOLE_H */

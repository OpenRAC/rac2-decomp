#ifndef PVARS_SCRIPTED_LIGHT_H
#define PVARS_SCRIPTED_LIGHT_H

#include "common.h"

/*
 * Class 3862.
 * Its update: scripted_light_update.
 */
typedef struct ScriptedLightVars {
    /* 0x00 */ s32 ticks;
    /* 0x04 */ s32 color;
    /* 0x08 */ u8 pad_08[0x8];
} ScriptedLightVars;

typedef char ScriptedLightVarsSizeCheck[(sizeof(ScriptedLightVars) == 0x10) ? 1 : -1];

#endif /* PVARS_SCRIPTED_LIGHT_H */

#ifndef PVARS_SWITCH_H
#define PVARS_SWITCH_H

#include "common.h"

/*
 * Class 4902.
 * Its update: switch_update_l17.
 */
typedef struct SwitchVars {
    /* 0x00 */ s32 path; /* 0x0: index into g_paths_l17, -1 for none */
    /* 0x04 */ f32 marker; /* 0x4: point w values equal to it are cleared */
    /* 0x08 */ s32 trigger; /* 0x8: nonzero activates the object as well */
    /* 0x0C */ f32 phase; /* 0xC: colour pulse angle */
} SwitchVars;

#endif /* PVARS_SWITCH_H */

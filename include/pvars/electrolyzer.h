#ifndef PVARS_ELECTROLYZER_H
#define PVARS_ELECTROLYZER_H

#include "common.h"

/*
 * Class 2160 (MOBY_CLASS_ELECTROLYZER).
 * Its update: electrolyzer_update.
 */
typedef struct ElectrolyzerVars {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 pitch;
} ElectrolyzerVars;

#endif /* PVARS_ELECTROLYZER_H */

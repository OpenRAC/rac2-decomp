#ifndef PVARS_PARENT_LINKED_SOUND_H
#define PVARS_PARENT_LINKED_SOUND_H

#include "common.h"

/*
 * Class 2376.
 * Its update: parent_linked_sound_update.
 */
typedef struct ParentLinkedSoundVars {
    /* 0x00 */ s32 parent_index;
    /* 0x04 */ f32 height_scale;
    /* 0x08 */ f32 base_z;
    /* 0x0C */ s32 sound_handle;
    /* 0x10 */ f32 last_amount;
    /* 0x14 */ u8 pad_14[0xC];
} ParentLinkedSoundVars;

typedef char ParentLinkedSoundVarsSizeCheck[(sizeof(ParentLinkedSoundVars) == 0x20) ? 1 : -1];

#endif /* PVARS_PARENT_LINKED_SOUND_H */

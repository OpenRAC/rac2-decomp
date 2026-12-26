#ifndef PVARS_NOTAK_LINKED_ROTATION_H
#define PVARS_NOTAK_LINKED_ROTATION_H

#include "common.h"

/*
 * Class 4066.
 * Its update: linked_rotation_follower_update.
 */
typedef struct NotakLinkedRotationVars {
    /* 0x00 */ s32 linked_moby;
    /* 0x04 */ f32 segment_length;
    /* 0x08 */ f32 angle;
    /* 0x0C */ f32 dir_tag;
    /* 0x10 */ s32 sound;
    /* 0x14 */ f32 turn;
    /* 0x18 */ f32 start_pitch;
    /* 0x1C */ f32 seg_length;
    /* 0x20 */ s32 voice_index;
    /* 0x24 */ f32 last_amount;
    /* 0x28 */ u8 pad_28[0x18];
} NotakLinkedRotationVars;

typedef char NotakLinkedRotationVarsSizeCheck[(sizeof(NotakLinkedRotationVars) == 0x40) ? 1 : -1];

#endif /* PVARS_NOTAK_LINKED_ROTATION_H */

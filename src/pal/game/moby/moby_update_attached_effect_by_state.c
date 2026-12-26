#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct MobyUpdateAttachedEffectByStateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 origin[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x10];
    /* 0x40 */ s32 unk_40;
} MobyUpdateAttachedEffectByStateVars;

extern void part_draw_spinning_billboard_pair(void *, void *, int, float);

/* Draws a spinning billboard pair on the effect while the object is in state 2 or 3. */
void moby_update_attached_effect_by_state_pal(Moby *object)
{
    MobyUpdateAttachedEffectByStateVars *data = object->pvars;
    unsigned int mode = object->state;
    if (mode - 2 < 2 && data->unk_40 != 0)
        part_draw_spinning_billboard_pair(data->origin, data->unk_20, 0, 1.0f);
}


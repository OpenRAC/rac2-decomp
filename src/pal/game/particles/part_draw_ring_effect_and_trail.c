#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartDrawRingEffectAndTrailVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 origin[4];
    /* 0x40 */ f32 unk_40[4];
    /* 0x50 */ u8 pad_50[0x14];
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ u8 pad_68[0x10];
    /* 0x78 */ s32 unk_78;
} PartDrawRingEffectAndTrailVars;

extern void gfx_append_vu1_preset_c(void);
extern void gfx_draw_shockwave_ring(void *);
extern void part_draw_spinning_billboard_pair(void *, void *, int, float);
extern float g_ring_effect_draw_limit __attribute__((sda));

/* Draws the shockwave ring while it lasts and the spinning billboard pair of the trail. */
void part_draw_ring_effect_and_trail_pal(Moby *owner)
{
    PartDrawRingEffectAndTrailVars *data;
    gfx_append_vu1_preset_c();
    data = owner->pvars;
    if (data->unk_64 < g_ring_effect_draw_limit)
        gfx_draw_shockwave_ring(owner);
    if (data->unk_78)
        part_draw_spinning_billboard_pair(data->origin, data->unk_40, 0, 0.2f);
}

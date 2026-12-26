#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw19Vars {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 progress;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 pad_06[0x2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} GfxDraw19Vars;

extern void VU1_addGSregister(int, int);
extern void gfx_draw_colored_rectangle(int, int, int, int, unsigned long);
extern struct { char pad[0x150]; short x, y; } g_screen_adjust_offsets;
extern void gfx_draw_billboard_quad_jitter(void *, int, float, float, float, float, float, int);

/* Draws the on-screen fade and the glow effect for a timed object as its countdown runs. */
void gfx_draw_timed_fade_glow(Moby *object) {
    GfxDraw19Vars *state = object->pvars;
    if (state->progress - *(short *)state < 2 && state->unk_04) {
        if (state->unk_1C) {
            VU1_addGSregister(0x42, 0x48);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.y, 0, g_screen_adjust_offsets.x, (unsigned long)(int)0x80808080);
        }
    }
    if (state->unk_18) {
        if (state->progress - *(short *)state < 10) {
            float progress = (state->progress - *(short *)state) * 0.1f;
            gfx_draw_billboard_quad_jitter(object->position, 0x3C, state->unk_08 + (state->unk_0C - state->unk_08) * progress, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((unsigned short)(*(unsigned short *)state - 0x2E) < 4) {
            float progress = (*(short *)state - 0x2D) * 0.1f;
            gfx_draw_billboard_quad_jitter(object->position, 0x3C, state->unk_08 + (state->unk_0C - state->unk_08) * progress, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}

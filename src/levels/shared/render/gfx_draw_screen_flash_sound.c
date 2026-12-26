#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"
#include "globals/screen_adjust_offsets.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDrawVars {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 pad_06[0x2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} GfxDrawVars;

extern ScreenAdjustOffsets g_screen_adjust_offsets;
extern void gfx_draw_jittered_billboard_quad_copy(void *, int, float, float, float, float, float, int);

/* Draws the screen flash and blends a sound effect while the object's countdown nears its end. */
void gfx_draw_screen_flash_sound(Moby *obj) {
    GfxDrawVars *st = obj->pvars;
    if (st->unk_02 - *(short *)st < 2 && st->unk_04) {
        if (st->unk_1C) {
            VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.height, 0, g_screen_adjust_offsets.width, (unsigned long)(int)0x80808080);
        }
    }
    if (st->unk_18) {
        if (st->unk_02 - *(short *)st < 10) {
            float t = (st->unk_02 - *(short *)st) * 0.1f;
            gfx_draw_jittered_billboard_quad_copy(obj->position, 0x3C, st->unk_08 + (st->unk_0C - st->unk_08) * t, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((unsigned short)(*(unsigned short *)st - 0x2E) < 4) {
            float t = (*(short *)st - 0x2D) * 0.1f;
            gfx_draw_jittered_billboard_quad_copy(obj->position, 0x3C, st->unk_08 + (st->unk_0C - st->unk_08) * t, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}

#include "common.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"
#include "globals/screen_adjust_offsets.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ScreenFlashVars {
    /* 0x00 */ u8 pad_00[0x2];
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 pad_06[0x2];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ u8 pad_10[0x8];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ s32 unk_1C;
} ScreenFlashVars;

extern ScreenAdjustOffsets g_screen_adjust_offsets;
extern void gfx_draw_jittered_billboard_quad_any(void *, int, float, float, float, float, float, int);

/* Flashes the screen at the start of the effect and draws a growing glow at the object while it builds up. */
void screen_flash_and_glow_update(Moby *moby) {
    ScreenFlashVars *vars = moby->pvars;
    if (vars->unk_02 - *(short *)vars < 2 && vars->unk_04) {
        if (vars->unk_1C) {
            VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.height, 0, g_screen_adjust_offsets.width, (unsigned long)(int)0x80808080);
        }
    }
    if (vars->unk_18) {
        if (vars->unk_02 - *(short *)vars < 10) {
            float blend = (vars->unk_02 - *(short *)vars) * 0.1f;
            gfx_draw_jittered_billboard_quad_any(moby->position, 0x3C, vars->unk_08 + (vars->unk_0C - vars->unk_08) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((unsigned short)(*(unsigned short *)vars - 0x2E) < 4) {
            float blend = (*(short *)vars - 0x2D) * 0.1f;
            gfx_draw_jittered_billboard_quad_any(moby->position, 0x3C, vars->unk_08 + (vars->unk_0C - vars->unk_08) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}

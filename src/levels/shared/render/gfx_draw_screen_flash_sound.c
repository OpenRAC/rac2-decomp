#include "common.h"
#include "structs/explosion.h"
#include "structs/gs.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"

extern DisplayBuffers g_screen_adjust_offsets;
extern void gfx_draw_jittered_billboard_quad_copy(void *, int, float, float, float, float, float, int);

/* Draws the screen flash and blends a sound effect while the object's countdown nears its end. */
void gfx_draw_screen_flash_sound(Moby *obj) {
    ExplosionVars *st = obj->pvars;
    if (st->timer - st->life < 2 && st->flash_frames) {
        if (st->has_flash) {
            VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.display_height, 0, g_screen_adjust_offsets.display_width, (unsigned long)(int)0x80808080);
        }
    }
    if (st->has_distortion) {
        if (st->timer - st->life < 10) {
            float t = (st->timer - st->life) * 0.1f;
            gfx_draw_jittered_billboard_quad_copy(obj->position, 0x3C, st->double_scale + (st->quadruple_scale - st->double_scale) * t, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((unsigned short)((unsigned short)st->life - 0x2E) < 4) {
            float t = (st->life - 0x2D) * 0.1f;
            gfx_draw_jittered_billboard_quad_copy(obj->position, 0x3C, st->double_scale + (st->quadruple_scale - st->double_scale) * t, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}

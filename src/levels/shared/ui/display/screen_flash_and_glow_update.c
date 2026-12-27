#include "common.h"
#include "structs/explosion.h"
#include "structs/gs.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "game/render.h"

extern DisplayBuffers g_screen_adjust_offsets;
extern void gfx_draw_jittered_billboard_quad_any(void *, int, float, float, float, float, float, int);

/* Flashes the screen at the start of the effect and draws a growing glow at the object while it builds up. */
void screen_flash_and_glow_update(Moby *moby) {
    ExplosionVars *vars = moby->pvars;
    if (vars->timer - vars->life < 2 && vars->flash_frames) {
        if (vars->has_flash) {
            VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD);
            gfx_draw_colored_rectangle(0, g_screen_adjust_offsets.display_height, 0, g_screen_adjust_offsets.display_width, (unsigned long)(int)0x80808080);
        }
    }
    if (vars->has_distortion) {
        if (vars->timer - vars->life < 10) {
            float blend = (vars->timer - vars->life) * 0.1f;
            gfx_draw_jittered_billboard_quad_any(moby->position, 0x3C, vars->double_scale + (vars->quadruple_scale - vars->double_scale) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((unsigned short)((unsigned short)vars->life - 0x2E) < 4) {
            float blend = (vars->life - 0x2D) * 0.1f;
            gfx_draw_jittered_billboard_quad_any(moby->position, 0x3C, vars->double_scale + (vars->quadruple_scale - vars->double_scale) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
}

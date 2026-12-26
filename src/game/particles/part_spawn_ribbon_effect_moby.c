#include "structs/moby.h"

/* The ribbon's own data. */
typedef struct {
    s32 frames; /* how long it lasts */
    f32 step; /* 1 / frames */
    s32 unk_08; /* 0 at the start; the time so far (assumed) */
    u8 unk_0C[4];
    f32 width_start;
    f32 width_middle;
    f32 glow_width_start;
    f32 glow_width_end;
    s32 color_start;
    s32 color_middle;
    s32 color_end;
    s32 glow_color_start;
    f32 end_point[3];
    s32 glow_color_end;
} RibbonEffect;

extern float IntToFloat(int value);
extern void gfx_register_overlay_draw_callback(void (*draw)(Moby *), Moby *moby);
extern void gfx_draw_ribbon_effect(Moby *moby); /* draws the ribbon */

/* Makes a ribbon with a glow around it, from a place to end_point, that lasts the given number of frames. Returns the
   moby, or 0. */
Moby *part_spawn_ribbon_effect_moby(f32 *position, f32 *end_point, s32 frames, f32 width_start, f32 width_middle, f32 glow_width_start, f32 glow_width_end, s32 color_start, s32 color_middle, s32 color_end, s32 glow_color_start, s32 glow_color_end)
{
    Moby *moby = CreateMoby(0xDC1 /* moby class 3521 */);

    if (moby != 0) {
        RibbonEffect *ribbon;

        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->in_view = 1;
        moby->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        moby->state = 0;
        ribbon = moby->pvars;
        qcopy(moby->position, position);
        {
            f32 *end = ribbon->end_point;

            end[0] = end_point[0];
            end[1] = end_point[1];
            end[2] = end_point[2];
        }
        ribbon->frames = frames;
        ribbon->step = 1.0f / IntToFloat(frames);
        ribbon->glow_width_end = glow_width_end;
        ribbon->color_start = color_start;
        ribbon->color_middle = color_middle;
        ribbon->color_end = color_end;
        ribbon->glow_color_start = glow_color_start;
        ribbon->glow_color_end = glow_color_end;
        ribbon->width_start = width_start;
        ribbon->width_middle = width_middle;
        ribbon->glow_width_start = glow_width_start;
        ribbon->unk_08 = 0;
        gfx_register_overlay_draw_callback(gfx_draw_ribbon_effect, moby);
    }
    return moby;
}

#include "common.h"

typedef struct {
    s32 frames;
    f32 step;
    s32 f08;
    u8 pad0C[4];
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
} Pvar;

typedef struct {
    u8 pad00[0x10];
    f32 pos[4];
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 f34;
    u8 pad36[0x68 - 0x36];
    Pvar *pvar;
} MobyView;

extern MobyView *CreateMoby(int);
extern float IntToFloat(int);
extern void gfx_register_overlay_draw_callback(void (*)(MobyView *), MobyView *);
extern void func_0032E708(MobyView *);

/* Creates a ribbon effect moby (class 3521) that runs from pos to end_point for the given number
   of frames, with the given widths and colors for its bands and glow, and registers its draw
   callback. Returns the moby, or 0. */
MobyView *part_spawn_ribbon_effect_moby(f32 *pos, f32 *end_point, s32 frames, f32 width_start, f32 width_middle, f32 glow_width_start, f32 glow_width_end, s32 color_start, s32 color_middle, s32 color_end, s32 glow_color_start, s32 glow_color_end)
{
    MobyView *moby = CreateMoby(0xDC1 /* moby class 3521 */);
    if (moby != 0) {
        Pvar *pvars;
        moby->f30 = 0xFF;
        moby->f32 = 0xFF;
        moby->f31 = 1;
        moby->f34 |= 0x41;
        moby->f20 = 0;
        pvars = moby->pvar;
        qcopy(moby->pos, pos);
        {
            f32 *end_dst = pvars->end_point;
            end_dst[0] = end_point[0];
            end_dst[1] = end_point[1];
            end_dst[2] = end_point[2];
        }
        pvars->frames = frames;
        pvars->step = 1.0f / IntToFloat(frames);
        pvars->glow_width_end = glow_width_end;
        pvars->color_start = color_start;
        pvars->color_middle = color_middle;
        pvars->color_end = color_end;
        pvars->glow_color_start = glow_color_start;
        pvars->glow_color_end = glow_color_end;
        pvars->width_start = width_start;
        pvars->width_middle = width_middle;
        pvars->glow_width_start = glow_width_start;
        pvars->f08 = 0;
        gfx_register_overlay_draw_callback(func_0032E708, moby);
    }
    return moby;
}

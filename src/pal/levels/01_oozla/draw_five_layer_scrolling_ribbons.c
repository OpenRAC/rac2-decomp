#include "common.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"
#include "structs/world_quad.h"

#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawFiveLayerScrollingRibbons2Vars {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} DrawFiveLayerScrollingRibbons2Vars;

/* Draws the glowing scrolling ribbon strips of the moby in five layers (PAL). */
void draw_five_layer_scrolling_ribbons_pal(Moby *moby)
{
    WorldQuad quad;
    float origin[4], step[4], center[4], width[4], offset[4];
    float scratch;
    DrawFiveLayerScrollingRibbons2Vars *vars = moby->pvars;
    float phase, scroll_v, t, double_scale, scale;
    float step_scale = 2.0f;
    float increment;
    quad.tex0 = GetEffectTextureDescriptor(vars->unk_78 + 63);
    quad.tex1 = GS_TEX1_SMOOTH;
    quad.alpha = GS_BLEND_MIX | GS_BLEND_FIXED(128);
    quad.clamp = GS_CLAMP_REPEAT;
    scale = moby->scale / moby->pclass->scale;
    vars->unk_74 -= (vars->unk_68 * 0.020000001f) / step_scale;
    qzero_nc(origin);
    if (vars->unk_7C == 1) vec_scale_to_length(origin, moby->rot_rows, scale * -10.0f);
    FastVecAdd(origin, origin, moby->position);
    t = scale + scale;
    vec_scale_to_length(step, moby->rot_rows, step_scale * (float)vars->unk_7C);
    vec_scale_to_length(width, moby->rot_rows[1], scale * -2.0f);
    vec_scale_to_length(offset, moby->rot_rows[1], t * 0.8f);
    double_scale = t;
    increment = 0.2f;
    {
        int i;
        for (i = 0; i < 5; i++) {
            scroll_v = 0.0f;
            switch (i) {
            case 0:
                origin[2] += 0.02f;
                qcopy(center, origin);
                quad.colors[2] = quad.colors[3] = gfx_pack_color_floats(0.25f, 1.0f, 0.5f, 0.0f);
                phase = SplitFloatFraction(&scratch, vars->unk_74);
                scroll_v = phase;
                break;
            case 1:
                qcopy(center, origin);
                quad.colors[2] = quad.colors[3] = gfx_pack_color_floats(0.25f, 0.5f, 1.0f, 0.0f);
                scroll_v = SplitFloatFraction(&scratch, vars->unk_74 + 0.5f);
                break;
            case 2:
                origin[2] += 0.02f;
                qcopy(center, origin);
                quad.colors[2] = quad.colors[3] = gfx_pack_color_floats(1.0f, 0.0f, 0.0f, 0.0f);
                vec_scale_to_length(width, width, double_scale * 0.2f);
                step_scale *= 0.4f;
                increment *= 0.4f;
                vec_scale_to_length(step, moby->rot_rows, step_scale * (float)vars->unk_7C);
                scroll_v = SplitFloatFraction(&scratch, vars->unk_74 * 3.0f);
                break;
            case 3:
                scroll_v = SplitFloatFraction(&scratch, vars->unk_74 * 3.5f);
                quad.colors[2] = quad.colors[3] = gfx_pack_color_floats(1.0f, 1.0f, 1.0f, 0.0f);
                FastVecAdd(center, origin, offset);
                break;
            case 4:
                FastVecSub(center, origin, offset);
                break;
            }
            FastVecSub(quad.corners[2], center, width);
            t = increment;
            FastVecAdd(quad.corners[3], center, width);
            FastVecAdd(center, center, step);
            quad.uv[2][0] = quad.uv[0][0] = 0.0f;
            quad.uv[3][0] = quad.uv[1][0] = 1.0f;
            quad.uv[1][1] = quad.uv[0][1] = scroll_v;
            quad.uv[3][1] = quad.uv[2][1] = scroll_v + 1.0f;
            while (t < 1.0f) {
                phase = math_ease_out_quad(FastSin(t * 3.1415927f));
                quad.colors[0] = quad.colors[1] = quad.colors[2];
                {
                    int alpha = FloatToInt(phase * (vars->unk_70 * 102.4f));
                    quad.colors[2] = quad.colors[3] = (quad.colors[0] & 0xFFFFFF) | (alpha << 24);
                }
                qcopy(quad.corners[0], quad.corners[2]);
                qcopy(quad.corners[1], quad.corners[3]);
                FastVecSub(quad.corners[2], center, width);
                FastVecAdd(quad.corners[3], center, width);
                FastVecAdd(center, center, step);
                draw_world_quad(&quad, 0, 1);
                t += increment;
            }
        }
    }
}

#include "common.h"
#include "pvars/scrolling_ribbon.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "structs/world_quad.h"

/* Draws the glowing scrolling ribbon strips of the moby in five layers. */
void DrawFiveLayerScrollingRibbons(Moby *moby)
{
    WorldQuad quad;
    float origin[4], step[4], center[4], width[4], offset[4];
    float scratch;
    ScrollingRibbonVars *vars = moby->pvars;
    float phase, scroll_v, t, doubleScale, scale;
    float stepScale = 2.0f;
    float increment;
    quad.tex0 = GetEffectTextureDescriptor(vars->unk_78 + 63);
    quad.tex1 = GS_TEX1_SMOOTH;
    quad.alpha = GS_BLEND_MIX | GS_BLEND_FIXED(128);
    quad.clamp = GS_CLAMP_REPEAT;
    scale = moby->scale / moby->pclass->scale;
    vars->unk_74 -= (vars->speed * PER_SEC(1)) / stepScale;
    qzero_nc(origin);
    if (vars->frames == 1) vec_scale_to_length(origin, moby->rot_rows, scale * -10.0f);
    FastVecAdd(origin, origin, moby->position);
    t = scale + scale;
    vec_scale_to_length(step, moby->rot_rows, stepScale * (float)vars->frames);
    vec_scale_to_length(width, moby->rot_rows[1], scale * -2.0f);
    vec_scale_to_length(offset, moby->rot_rows[1], t * 0.8f);
    doubleScale = t;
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
                vec_scale_to_length(width, width, doubleScale * 0.2f);
                stepScale *= 0.4f;
                increment *= 0.4f;
                vec_scale_to_length(step, moby->rot_rows, stepScale * (float)vars->frames);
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
                phase = math_ease_out_quad(FastSin(t * PI));
                quad.colors[0] = quad.colors[1] = quad.colors[2];
                {
                    int alpha = FloatToInt(phase * (vars->blend * 102.4f));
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

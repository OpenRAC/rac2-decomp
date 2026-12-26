#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawFiveLayerScrollingRibbonsVars {
    /* 0x00 */ u8 pad_00[0x68];
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ u8 pad_6C[0x4];
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ s32 unk_78;
    /* 0x7C */ s32 unk_7C;
} DrawFiveLayerScrollingRibbonsVars;

extern unsigned long GetEffectTextureDescriptor(int);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern int gfx_pack_color_floats(float, float, float, float);
extern float SplitFloatFraction(void *, float);
extern float FastSin(float);
extern float math_ease_out_quad(float);
extern int FloatToInt(float);
extern void draw_world_quad(void *, int, int);

typedef struct {
    float pos[4][4];
    unsigned int color[4];
    float uv[4][2];
    unsigned long reserved, texture, state, primitive;
} Quad;

/* Draws the glowing scrolling ribbon strips of the moby in five layers. */
void DrawFiveLayerScrollingRibbons(Moby *moby)
{
    Quad quad;
    float origin[4], step[4], center[4], width[4], offset[4];
    float scratch;
    DrawFiveLayerScrollingRibbonsVars *vars = moby->pvars;
    float phase, scroll_v, t, doubleScale, scale;
    float stepScale = 2.0f;
    float increment;
    quad.texture = GetEffectTextureDescriptor(vars->unk_78 + 63);
    quad.state = 0xFF9000000260UL;
    quad.primitive = 0x8000000044UL;
    quad.reserved = 0;
    scale = moby->scale / moby->pclass->scale;
    vars->unk_74 -= (vars->unk_68 * 0.016666668f) / stepScale;
    qzero_nc(origin);
    if (vars->unk_7C == 1) vec_scale_to_length(origin, moby->rot_rows, scale * -10.0f);
    FastVecAdd(origin, origin, moby->position);
    t = scale + scale;
    vec_scale_to_length(step, moby->rot_rows, stepScale * (float)vars->unk_7C);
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
                quad.color[2] = quad.color[3] = gfx_pack_color_floats(0.25f, 1.0f, 0.5f, 0.0f);
                phase = SplitFloatFraction(&scratch, vars->unk_74);
                scroll_v = phase;
                break;
            case 1:
                qcopy(center, origin);
                quad.color[2] = quad.color[3] = gfx_pack_color_floats(0.25f, 0.5f, 1.0f, 0.0f);
                scroll_v = SplitFloatFraction(&scratch, vars->unk_74 + 0.5f);
                break;
            case 2:
                origin[2] += 0.02f;
                qcopy(center, origin);
                quad.color[2] = quad.color[3] = gfx_pack_color_floats(1.0f, 0.0f, 0.0f, 0.0f);
                vec_scale_to_length(width, width, doubleScale * 0.2f);
                stepScale *= 0.4f;
                increment *= 0.4f;
                vec_scale_to_length(step, moby->rot_rows, stepScale * (float)vars->unk_7C);
                scroll_v = SplitFloatFraction(&scratch, vars->unk_74 * 3.0f);
                break;
            case 3:
                scroll_v = SplitFloatFraction(&scratch, vars->unk_74 * 3.5f);
                quad.color[2] = quad.color[3] = gfx_pack_color_floats(1.0f, 1.0f, 1.0f, 0.0f);
                FastVecAdd(center, origin, offset);
                break;
            case 4:
                FastVecSub(center, origin, offset);
                break;
            }
            FastVecSub(quad.pos[2], center, width);
            t = increment;
            FastVecAdd(quad.pos[3], center, width);
            FastVecAdd(center, center, step);
            quad.uv[2][0] = quad.uv[0][0] = 0.0f;
            quad.uv[3][0] = quad.uv[1][0] = 1.0f;
            quad.uv[1][1] = quad.uv[0][1] = scroll_v;
            quad.uv[3][1] = quad.uv[2][1] = scroll_v + 1.0f;
            while (t < 1.0f) {
                phase = math_ease_out_quad(FastSin(t * 3.1415927f));
                quad.color[0] = quad.color[1] = quad.color[2];
                {
                    int alpha = FloatToInt(phase * (vars->unk_70 * 102.4f));
                    quad.color[2] = quad.color[3] = (quad.color[0] & 0xFFFFFF) | (alpha << 24);
                }
                qcopy(quad.pos[0], quad.pos[2]);
                qcopy(quad.pos[1], quad.pos[3]);
                FastVecSub(quad.pos[2], center, width);
                FastVecAdd(quad.pos[3], center, width);
                FastVecAdd(center, center, step);
                draw_world_quad(&quad, 0, 1);
                t += increment;
            }
        }
    }
}

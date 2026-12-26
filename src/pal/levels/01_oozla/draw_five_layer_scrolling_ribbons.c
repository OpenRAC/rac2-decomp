#include "include_asm.h"

#include "common.h"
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

/* Draws the glowing scrolling ribbon strips of the moby in five layers (PAL). */
void draw_five_layer_scrolling_ribbons_pal(Moby *moby)
{
    Quad q;
    float origin[4], step[4], center[4], width[4], offset[4];
    float scratch;
    DrawFiveLayerScrollingRibbons2Vars *vars = moby->pvars;
    float phase, v, t, double_scale, scale;
    float step_scale = 2.0f;
    float increment;
    q.texture = GetEffectTextureDescriptor(vars->unk_78 + 63);
    q.state = 0xFF9000000260UL;
    q.primitive = 0x8000000044UL;
    q.reserved = 0;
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
            v = 0.0f;
            switch (i) {
            case 0:
                origin[2] += 0.02f;
                qcopy(center, origin);
                q.color[2] = q.color[3] = gfx_pack_color_floats(0.25f, 1.0f, 0.5f, 0.0f);
                phase = SplitFloatFraction(&scratch, vars->unk_74);
                v = phase;
                break;
            case 1:
                qcopy(center, origin);
                q.color[2] = q.color[3] = gfx_pack_color_floats(0.25f, 0.5f, 1.0f, 0.0f);
                v = SplitFloatFraction(&scratch, vars->unk_74 + 0.5f);
                break;
            case 2:
                origin[2] += 0.02f;
                qcopy(center, origin);
                q.color[2] = q.color[3] = gfx_pack_color_floats(1.0f, 0.0f, 0.0f, 0.0f);
                vec_scale_to_length(width, width, double_scale * 0.2f);
                step_scale *= 0.4f;
                increment *= 0.4f;
                vec_scale_to_length(step, moby->rot_rows, step_scale * (float)vars->unk_7C);
                v = SplitFloatFraction(&scratch, vars->unk_74 * 3.0f);
                break;
            case 3:
                v = SplitFloatFraction(&scratch, vars->unk_74 * 3.5f);
                q.color[2] = q.color[3] = gfx_pack_color_floats(1.0f, 1.0f, 1.0f, 0.0f);
                FastVecAdd(center, origin, offset);
                break;
            case 4:
                FastVecSub(center, origin, offset);
                break;
            }
            FastVecSub(q.pos[2], center, width);
            t = increment;
            FastVecAdd(q.pos[3], center, width);
            FastVecAdd(center, center, step);
            q.uv[2][0] = q.uv[0][0] = 0.0f;
            q.uv[3][0] = q.uv[1][0] = 1.0f;
            q.uv[1][1] = q.uv[0][1] = v;
            q.uv[3][1] = q.uv[2][1] = v + 1.0f;
            while (t < 1.0f) {
                phase = math_ease_out_quad(FastSin(t * 3.1415927f));
                q.color[0] = q.color[1] = q.color[2];
                {
                    int alpha = FloatToInt(phase * (vars->unk_70 * 102.4f));
                    q.color[2] = q.color[3] = (q.color[0] & 0xFFFFFF) | (alpha << 24);
                }
                qcopy(q.pos[0], q.pos[2]);
                qcopy(q.pos[1], q.pos[3]);
                FastVecSub(q.pos[2], center, width);
                FastVecAdd(q.pos[3], center, width);
                FastVecAdd(center, center, step);
                draw_world_quad(&q, 0, 1);
                t += increment;
            }
        }
    }
}

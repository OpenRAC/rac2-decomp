#include "names.h"
/* func_L01_003D1A48: builds GS packet words for a quad strip, then for five
 * passes (a switch over i, which owns the unit's five-entry jump table) sets a
 * base point, colour and v offset, and walks t from step to 1 emitting quads
 * through func_00280B90; each colour's top byte comes from func_00283CF0 of
 * func_002A7798(func_00283198(t*pi)). Profile -O2 -G8 -ffunction-sections -g;
 * the copies use qcopy.
 * The RGB mask is a local constant declared inside the inner loop: its set is
 * then the first movable in the loop and loop.c hoists it on the first pass,
 * ahead of the pointer preparations, which gives retail's preheader order
 * (the 128.0f constant moves to the rerun instead).
 * Written inline (0xFFFFFF) it was rejected on pass one and hoisted on the
 * rerun, after them.
 */
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaGfxDrawVars {
    /* 0x00 */ u8 pad_00[0x60];
    /* 0x60 */ f32 unk_60[4];
    /* 0x70 */ u8 pad_70[0x3C];
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0x4];
    /* 0xB4 */ s32 unk_B4;
    /* 0xB8 */ f32 unk_B8;
} OozlaGfxDrawVars;

typedef float Vec[4] __attribute__((aligned(16)));
typedef struct { Vec p[4]; int color[4]; float uv[4][2]; long gs[4]; } Quad;
extern long GetEffectTextureDescriptor(int);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern u32 gfx_pack_color_floats(float, float, float, float);
extern float SplitFloatFraction(float *, float);
extern float FastSin(float);
extern float math_ease_out_quad(float);
extern int FloatToInt(float);
extern void draw_world_quad(void *, int, int);
extern float g_ribbon_length __attribute__((sda));
extern float g_ribbon_l01_segment_count __attribute__((sda));
extern float g_ribbon_width __attribute__((sda));
extern int g_ribbon_l01_blend_a __attribute__((sda));
extern int g_ribbon_l01_blend_b __attribute__((sda));
extern int g_ribbon_l01_blend_c __attribute__((sda));
extern int g_ribbon_l01_blend_d __attribute__((sda));
extern int g_ribbon_blend_fix __attribute__((sda));
extern float g_ribbon_alpha_scale __attribute__((sda));
extern float g_ribbon_color_a_red __attribute__((sda));
extern float g_ribbon_color_a_green __attribute__((sda));
extern float g_ribbon_color_a_blue __attribute__((sda));
extern float g_ribbon_color_b_red __attribute__((sda));
extern float g_ribbon_color_b_green __attribute__((sda));
extern float g_ribbon_color_b_blue __attribute__((sda));
extern float g_ribbon_color_c_red __attribute__((sda));
extern float g_ribbon_color_c_green __attribute__((sda));
extern float g_ribbon_color_c_blue __attribute__((sda));
extern float g_ribbon_color_d_red __attribute__((sda));
extern float g_ribbon_color_d_green __attribute__((sda));
extern float g_ribbon_color_d_blue __attribute__((sda));
extern float g_ribbon_height_offset __attribute__((sda));
extern float g_ribbon_side_width_scale __attribute__((sda));
extern float g_ribbon_texture_repeat __attribute__((sda));
extern float g_ribbon_scroll_speed_a __attribute__((sda));
extern float g_ribbon_scroll_speed_b __attribute__((sda));
extern float g_ribbon_scroll_rate __attribute__((sda));

/* Draws a scrolling, fading ribbon of quads along the platform path. */
void gfx_draw_scrolling_ribbon(Moby *moby)
{
    Quad quad;
    Vec origin,step_along,cursor_pos,half_side,edge_offset;
    float whole_scroll;
    OozlaGfxDrawVars *pvars = moby->pvars;
    float segment_length, progress_step, progress, texture_v, fade, start_offset, scroll;
    long alpha_blend;
    int color;
    int pass;
    quad.gs[1] = GetEffectTextureDescriptor(pvars->unk_B4+0x3F);
    segment_length = g_ribbon_length / g_ribbon_l01_segment_count;
    scroll = (g_ribbon_scroll_rate * (1.0f/60.0f)) / segment_length;
    start_offset = -(g_ribbon_length*0.5f);
    quad.gs[2] = 0xFF9000000260ULL;
    alpha_blend = (long)g_ribbon_l01_blend_a | ((long)g_ribbon_l01_blend_b << 2);
    alpha_blend |= (long)g_ribbon_l01_blend_c << 4;
    alpha_blend |= (long)g_ribbon_l01_blend_d << 6;
    alpha_blend |= (long)g_ribbon_blend_fix << 32;
    quad.gs[3] = alpha_blend;
    quad.gs[0] = 0;
    pvars->unk_B8 -= scroll;
    vec_scale_to_length(origin,moby->rot_rows,start_offset);
    FastVecAdd(origin,origin,pvars->unk_60);
    vec_scale_to_length(step_along,moby->rot_rows,segment_length);
    vec_scale_to_length(half_side,moby->rot_rows[1],-(g_ribbon_width*0.5f));
    vec_scale_to_length(edge_offset,moby->rot_rows[1],g_ribbon_width*((1.0f-g_ribbon_texture_repeat)*0.5f));
    progress_step = 1.0f / g_ribbon_l01_segment_count;
    for(pass=0;pass<5;pass++) {
        texture_v=0.0f;
        switch(pass) {
        case 0:
            origin[2]+=g_ribbon_height_offset;
            qcopy(cursor_pos,origin);
            color=gfx_pack_color_floats(g_ribbon_color_a_red,g_ribbon_color_a_green,g_ribbon_color_a_blue,0.0f);
            quad.color[2]=quad.color[3]=color;
            texture_v=SplitFloatFraction(&whole_scroll,pvars->unk_B8);
            break;
        case 1:
            qcopy(cursor_pos,origin);
            color=gfx_pack_color_floats(g_ribbon_color_b_red,g_ribbon_color_b_green,g_ribbon_color_b_blue,0.0f);
            quad.color[2]=quad.color[3]=color;
            texture_v=SplitFloatFraction(&whole_scroll,pvars->unk_B8+0.5f);
            break;
        case 2:
            origin[2]+=g_ribbon_height_offset;
            qcopy(cursor_pos,origin);
            color=gfx_pack_color_floats(g_ribbon_color_c_red,g_ribbon_color_c_green,g_ribbon_color_c_blue,0.0f);
            quad.color[2]=quad.color[3]=color;
            vec_scale_to_length(half_side,half_side,g_ribbon_width*(g_ribbon_side_width_scale*0.5f));
            segment_length*=g_ribbon_texture_repeat;
            progress_step*=g_ribbon_texture_repeat;
            vec_scale_to_length(step_along,moby->rot_rows,segment_length);
            texture_v=SplitFloatFraction(&whole_scroll,(g_ribbon_scroll_speed_a * pvars->unk_B8)/g_ribbon_texture_repeat);
            break;
        case 3:
            texture_v=SplitFloatFraction(&whole_scroll,(g_ribbon_scroll_speed_b * pvars->unk_B8)/g_ribbon_texture_repeat);
            color=gfx_pack_color_floats(g_ribbon_color_d_red,g_ribbon_color_d_green,g_ribbon_color_d_blue,0.0f);
            quad.color[2]=quad.color[3]=color;
            FastVecAdd(cursor_pos,origin,edge_offset);
            break;
        case 4:
            FastVecSub(cursor_pos,origin,edge_offset);
            break;
        }
        FastVecSub(quad.p[2],cursor_pos,half_side);
        progress=progress_step;
        FastVecAdd(quad.p[3],cursor_pos,half_side);
        FastVecAdd(cursor_pos,cursor_pos,step_along);
        quad.uv[2][0]=quad.uv[0][0]=0.0f;
        quad.uv[3][0]=quad.uv[1][0]=1.0f;
        quad.uv[1][1]=quad.uv[0][1]=texture_v;
        quad.uv[3][1]=quad.uv[2][1]=texture_v+1.0f;
        while(progress<1.0f) {
            int rgb = 0xFFFFFF;
            fade=math_ease_out_quad(FastSin(progress*3.14159274f))*128.0f;
            quad.color[0]=quad.color[1]=quad.color[2];
            color=FloatToInt((g_ribbon_alpha_scale*fade)* pvars->unk_AC);
            quad.color[2]=quad.color[3]=(quad.color[0]&rgb)|(color<<24);
            qcopy(quad.p[0],quad.p[2]);
            qcopy(quad.p[1],quad.p[3]);
            FastVecSub(quad.p[2],cursor_pos,half_side);
            progress+=progress_step;
            FastVecAdd(quad.p[3],cursor_pos,half_side);
            FastVecAdd(cursor_pos,cursor_pos,step_along);
            draw_world_quad(&quad,0,1);
        }
    }
}

/* gfx_draw_scrolling_ribbon_pal, the PAL copy of gfx_draw_scrolling_ribbon: the same C, where 1.0f / 60.0f becomes
   0.020000001f. */
#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "structs/world_quad.h"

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

/* Draws the scrolling ribbon strips of the moby in five layers (PAL: 50 Hz scroll rate). */
void gfx_draw_scrolling_ribbon_pal(Moby *moby)
{
    WorldQuad q;
    Vec origin,step_vec,cursor,half_width_vec,offset_vec;
    float phase;
    OozlaGfxDrawVars *vars = moby->pvars;
    float segment_length, step, t, v, angle, half_length, scroll_step;
    long blend;
    int color;
    int i;
    q.tex0 = GetEffectTextureDescriptor(vars->unk_B4+0x3F);
    segment_length = g_ribbon_length / g_ribbon_l01_segment_count;
    scroll_step = (g_ribbon_scroll_rate * (0.020000001f)) / segment_length;
    half_length = -(g_ribbon_length*0.5f);
    q.tex1 = 0xFF9000000260ULL;
    blend = (long)g_ribbon_l01_blend_a | ((long)g_ribbon_l01_blend_b << 2);
    blend |= (long)g_ribbon_l01_blend_c << 4;
    blend |= (long)g_ribbon_l01_blend_d << 6;
    blend |= (long)g_ribbon_blend_fix << 32;
    q.alpha = blend;
    q.clamp = GS_CLAMP_REPEAT;
    vars->unk_B8 -= scroll_step;
    vec_scale_to_length(origin,moby->rot_rows,half_length);
    FastVecAdd(origin,origin,vars->unk_60);
    vec_scale_to_length(step_vec,moby->rot_rows,segment_length);
    vec_scale_to_length(half_width_vec,moby->rot_rows[1],-(g_ribbon_width*0.5f));
    vec_scale_to_length(offset_vec,moby->rot_rows[1],g_ribbon_width*((1.0f-g_ribbon_texture_repeat)*0.5f));
    step = 1.0f / g_ribbon_l01_segment_count;
    for(i=0;i<5;i++) {
        v=0.0f;
        switch(i) {
        case 0:
            origin[2]+=g_ribbon_height_offset;
            qcopy(cursor,origin);
            color=gfx_pack_color_floats(g_ribbon_color_a_red,g_ribbon_color_a_green,g_ribbon_color_a_blue,0.0f);
            q.colors[2]=q.colors[3]=color;
            v=SplitFloatFraction(&phase,vars->unk_B8);
            break;
        case 1:
            qcopy(cursor,origin);
            color=gfx_pack_color_floats(g_ribbon_color_b_red,g_ribbon_color_b_green,g_ribbon_color_b_blue,0.0f);
            q.colors[2]=q.colors[3]=color;
            v=SplitFloatFraction(&phase,vars->unk_B8+0.5f);
            break;
        case 2:
            origin[2]+=g_ribbon_height_offset;
            qcopy(cursor,origin);
            color=gfx_pack_color_floats(g_ribbon_color_c_red,g_ribbon_color_c_green,g_ribbon_color_c_blue,0.0f);
            q.colors[2]=q.colors[3]=color;
            vec_scale_to_length(half_width_vec,half_width_vec,g_ribbon_width*(g_ribbon_side_width_scale*0.5f));
            segment_length*=g_ribbon_texture_repeat;
            step*=g_ribbon_texture_repeat;
            vec_scale_to_length(step_vec,moby->rot_rows,segment_length);
            v=SplitFloatFraction(&phase,(g_ribbon_scroll_speed_a * vars->unk_B8)/g_ribbon_texture_repeat);
            break;
        case 3:
            v=SplitFloatFraction(&phase,(g_ribbon_scroll_speed_b * vars->unk_B8)/g_ribbon_texture_repeat);
            color=gfx_pack_color_floats(g_ribbon_color_d_red,g_ribbon_color_d_green,g_ribbon_color_d_blue,0.0f);
            q.colors[2]=q.colors[3]=color;
            FastVecAdd(cursor,origin,offset_vec);
            break;
        case 4:
            FastVecSub(cursor,origin,offset_vec);
            break;
        }
        FastVecSub(q.corners[2],cursor,half_width_vec);
        t=step;
        FastVecAdd(q.corners[3],cursor,half_width_vec);
        FastVecAdd(cursor,cursor,step_vec);
        q.uv[2][0]=q.uv[0][0]=0.0f;
        q.uv[3][0]=q.uv[1][0]=1.0f;
        q.uv[1][1]=q.uv[0][1]=v;
        q.uv[3][1]=q.uv[2][1]=v+1.0f;
        while(t<1.0f) {
            int rgb = 0xFFFFFF;
            angle=math_ease_out_quad(FastSin(t*PI))*128.0f;
            q.colors[0]=q.colors[1]=q.colors[2];
            color=FloatToInt((g_ribbon_alpha_scale*angle)* vars->unk_AC);
            q.colors[2]=q.colors[3]=(q.colors[0]&rgb)|(color<<24);
            qcopy(q.corners[0],q.corners[2]);
            qcopy(q.corners[1],q.corners[3]);
            FastVecSub(q.corners[2],cursor,half_width_vec);
            t+=step;
            FastVecAdd(q.corners[3],cursor,half_width_vec);
            FastVecAdd(cursor,cursor,step_vec);
            draw_world_quad(&q,0,1);
        }
    }
}

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawExpandingBillboardEffectVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ u8 pad_06[0xA];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0x8];
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ u8 pad_20[0x18];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ f32 size;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ s32 texture;
} DrawExpandingBillboardEffectVars;

typedef unsigned int QW __attribute__((mode(TI)));
extern int FloatToInt(float);
extern float IntToFloat(int);
extern void VU1_addGSregister(unsigned int, unsigned long);
extern void gfx_draw_colored_rectangle(int, int,int, int, unsigned long);
extern void gfx_init_quad_packet_state(void *, int, int,int);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void FastVecCross(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void transform_vector(void *, void *, void *);
extern void euler_rotation_basis(void *, void *);
extern void multiply_matrix3x3(void *, void *, void *);
extern void draw_world_quad(void *, int, int);
extern void gfx_draw_billboard_quad(void *, int, unsigned int, int, float, float,float);
typedef struct { char pad[0x150]; short width, height; } Screen;
extern Screen g_screen_adjust_offsets;
extern char g_camera_l05_position[];
extern float g_expanding_effect_scales[] __attribute__((sda));
extern int g_expanding_effect_alphas[] __attribute__((sda));
extern char g_ground_quad_vertices[];
extern float g_pickup_vertex_scale __attribute__((sda));
/* Draws the slot effect, with an optional screen fade and flash quad, then
   expands its billboards while reducing the slot alpha. */
void DrawExpandingBillboardEffect(Moby *moby)
{
    struct { float vertex[4][4]; unsigned int color[4]; float uv[4][2]; long tail[4]; } quad;
    struct { float a[4], b[4], c[4], d[4], e[4], f[4], g[4], matrix[12]; } work __attribute__((aligned(16)));
    DrawExpandingBillboardEffectVars *vars=moby->pvars;
    int i;
    if (vars->unk_04) {
        if (vars->unk_1C) {
            int intensity=128-FloatToInt((float)vars->unk_04);
            int color=(intensity<<24)|(intensity<<16);
            color |= intensity << 8;
            color |= intensity;
            VU1_addGSregister(0x42,0x48);
            gfx_draw_colored_rectangle(0,g_screen_adjust_offsets.height,0,g_screen_adjust_offsets.width,color);
        }
        if (vars->unk_04 && vars->unk_38) {
            float alpha;
            unsigned int color;
            qcopy_nc(work.a,moby->rot_rows[2]);
            alpha=IntToFloat(vars->unk_04) * vars->unk_10;
            gfx_init_quad_packet_state(&quad,11,4,128);
            color=(FloatToInt(alpha*255.0f)<<24)|0xffffff;
            quad.color[0]=quad.color[1]=quad.color[2]=quad.color[3]=color;
            quad.uv[0][0]=0; quad.uv[0][1]=0; quad.uv[1][0]=0; quad.uv[1][1]=1;
            quad.uv[2][0]=1; quad.uv[2][1]=0; quad.uv[3][0]=1; quad.uv[3][1]=1;
            FastVecSub(work.b,moby->position,g_camera_l05_position);
            vec_scale_to_length(work.c,work.b,0.1f);
            FastVecAdd(work.d,g_camera_l05_position,work.c);
            FastVecCross(work.e,work.b,work.a); vec_scale_to_length(work.e,work.e,0.075f);
            FastVecCross(work.f,work.e,work.b); vec_scale_to_length(work.f,work.f,0.075f);
            FastVecAdd(work.g,work.d,work.f);
            FastVecAdd(quad.vertex[0],work.g,work.e); FastVecSub(quad.vertex[1],work.g,work.e);
            FastVecSub(work.g,work.d,work.f);
            FastVecAdd(quad.vertex[2],work.g,work.e); FastVecSub(quad.vertex[3],work.g,work.e);
            draw_world_quad(&quad,0,0);
        }
    }
    {
        /* Two camera-facing glows, then a flat quad turned by the angle at vars+0x44. */
        float size = vars->size * 4.0f;

        gfx_draw_billboard_quad(moby->position,vars->texture,(g_expanding_effect_alphas[vars->unk_3C]<<24)|0x804040,1,g_expanding_effect_scales[vars->unk_3C]*size,0.08f,0);
    }
    gfx_draw_billboard_quad(moby->position,vars->texture,(g_expanding_effect_alphas[vars->unk_3C]<<24)|0xc84064,1,g_expanding_effect_scales[vars->unk_3C]*(vars->size*8.0f),0.08f,0);
    gfx_init_quad_packet_state(&quad,vars->texture,1,128);
    quad.color[0]=quad.color[1]=quad.color[2]=quad.color[3]=0x7f0000ff;
    quad.uv[0][0]=0; quad.uv[0][1]=0; quad.uv[1][0]=0; quad.uv[1][1]=1;
    quad.uv[2][0]=1; quad.uv[2][1]=0; quad.uv[3][0]=1; quad.uv[3][1]=1;
    qcopy(work.d,moby->position);
    FastVecSub(work.a,g_camera_l05_position,work.d); vec_scale_to_length(work.a,work.a,1);
    FastVecCross(work.b,work.a,g_hero.gravity_dir); vec_scale_to_length(work.b,work.b,1);
    FastVecCross(work.c,work.b,work.a);
    *(QW *)work.f = 0;
    work.f[2] = vars->unk_44 * 0.017453294f;
    *(QW *)work.e = *(QW *)work.f;
    euler_rotation_basis(work.matrix,work.e); multiply_matrix3x3(work.a,work.a,work.matrix);
    for(i=0;i<4;i++) {
        FastVecScale(quad.vertex[i],g_ground_quad_vertices+i*16,(g_pickup_vertex_scale*g_expanding_effect_scales[vars->unk_3C])*vars->size);
        transform_vector(quad.vertex[i],quad.vertex[i],work.a);
        quad.color[i]=i<=1?0x70804040:0x50204090;
    }
    quad.tail[3]=((unsigned long long)g_expanding_effect_alphas[vars->unk_3C]<<32)|0x68;
    draw_world_quad(&quad,0,0);
    g_expanding_effect_scales[vars->unk_3C]+=0.3f;
    g_expanding_effect_alphas[vars->unk_3C]-=4;
    if(g_expanding_effect_alphas[vars->unk_3C]<0) g_expanding_effect_alphas[vars->unk_3C]=0;
}

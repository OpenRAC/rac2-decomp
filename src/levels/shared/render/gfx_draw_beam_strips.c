#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw8Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x30];
    /* 0x60 */ f32 unk_60;
} GfxDraw8Vars;

/* The init call goes to a different copy of the same body per level
 * (02: func_L00_003DA2B0 at 0x422690, 11: func_L00_003C1D30 at 0x4336F0),
 * hence ref_L02_00422720_3. */
typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
typedef struct {
    Vector point[4];
    unsigned int color[4];
    float uv[8];
    u64 reserved, texture, setup, state;
} EffectPacket;
extern unsigned int g_beam_strips_l02_middle_color __attribute__((sda));
extern unsigned int g_beam_strips_l02_outer_color __attribute__((sda));
extern unsigned int g_beam_strips_l02_core_color __attribute__((sda));
extern Vector g_camera_l02_position;
extern u64 GetEffectTextureDescriptor(int);
extern int func_001163B0(void);
extern float math_random_float_range(float,float);
/* The packet initialiser: a different copy of the same body in each level. */
extern void ref_L02_00422720_3(void *);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecCross(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void transform_vector(void *,void *,void *);
extern void draw_world_quad(void *,int,int);

/* Build the three textured strips around the effect's two endpoints. */
void gfx_l02_draw_beam_strips(Moby *moby)
{
    EffectPacket middle_strip,outer_strip,core_strip;
    u64 texture;
    Vector frame[4];
    Vector middle_edge,outer_edge,core_edge;
    GfxDraw8Vars *vars=moby->pvars;
    u64 setup=0xFF9000000260ULL;
    u64 state=0x8000000048ULL;
    middle_strip.texture=GetEffectTextureDescriptor(16);
    middle_strip.setup=setup;
    middle_strip.reserved=0;
    middle_strip.state=0x8000000040ULL | ((u64)(func_001163B0()%2+1)<<2);
    middle_strip.color[1]=g_beam_strips_l02_middle_color; middle_strip.color[0]=g_beam_strips_l02_middle_color; middle_strip.color[3]=g_beam_strips_l02_middle_color; middle_strip.color[2]=g_beam_strips_l02_middle_color;
    outer_strip.texture=GetEffectTextureDescriptor(16);
    outer_strip.setup=setup; outer_strip.state=state; outer_strip.reserved=0;
    outer_strip.color[1]=g_beam_strips_l02_outer_color; outer_strip.color[0]=g_beam_strips_l02_outer_color; outer_strip.color[3]=g_beam_strips_l02_outer_color; outer_strip.color[2]=g_beam_strips_l02_outer_color;
    texture=GetEffectTextureDescriptor(16);
    core_strip.texture=texture; core_strip.setup=setup; core_strip.state=state;
    core_strip.reserved=0; core_strip.color[1]=g_beam_strips_l02_core_color; core_strip.color[0]=g_beam_strips_l02_core_color; core_strip.color[3]=g_beam_strips_l02_core_color; core_strip.color[2]=g_beam_strips_l02_core_color;
    middle_edge.q=0; outer_edge.q=0; core_edge.q=0;
    middle_edge.f[3]=1.0f; outer_edge.f[3]=1.0f; core_edge.f[3]=1.0f;
    core_edge.f[2]=math_random_float_range(0.2f,0.25f);
    middle_edge.f[2]=math_random_float_range(0.3f,0.4f);
    outer_edge.f[2]=middle_edge.f[2]+middle_edge.f[2];
    core_edge.f[2]*=vars->unk_60;
    outer_edge.f[2]*=vars->unk_60;
    middle_edge.f[2]*=vars->unk_60;
    ref_L02_00422720_3(&middle_strip); ref_L02_00422720_3(&outer_strip); ref_L02_00422720_3(&core_strip);
    middle_strip.uv[0]=0; middle_strip.uv[1]=0; middle_strip.uv[2]=0; middle_strip.uv[3]=1; middle_strip.uv[4]=1; middle_strip.uv[5]=0; middle_strip.uv[6]=1; middle_strip.uv[7]=1;
    outer_strip.uv[0]=0; outer_strip.uv[1]=0; outer_strip.uv[2]=0; outer_strip.uv[3]=1; outer_strip.uv[4]=1; outer_strip.uv[5]=0; outer_strip.uv[6]=1; outer_strip.uv[7]=1;
    core_strip.uv[0]=0; core_strip.uv[1]=0; core_strip.uv[2]=0; core_strip.uv[3]=1; core_strip.uv[4]=1; core_strip.uv[5]=0; core_strip.uv[6]=1; core_strip.uv[7]=1;
    FastVecSub(&frame[0],vars->unk_20,vars->unk_10);
    vec_scale_to_length(&frame[0],&frame[0],1.0f);
    FastVecSub(&frame[1],&g_camera_l02_position,vars->unk_10);
    FastVecCross(&frame[2],&frame[1],&frame[0]);
    vec_scale_to_length(&frame[2],&frame[2],1.0f);
    FastVecCross(&frame[1],&frame[0],&frame[2]);
    qcopy(&frame[3], vars->unk_10);
    qcopy(&middle_strip.point[0], &middle_edge); qcopy(&outer_strip.point[0], &outer_edge); qcopy(&core_strip.point[0], &core_edge);
    FastVecScale(&middle_strip.point[1],&middle_strip.point[0],-1.0f);
    FastVecScale(&outer_strip.point[1],&outer_strip.point[0],-1.0f);
    FastVecScale(&core_strip.point[1],&core_strip.point[0],-1.0f);
    transform_vector(&middle_strip.point[0],&middle_strip.point[0],frame);
    transform_vector(&middle_strip.point[1],&middle_strip.point[1],frame);
    transform_vector(&outer_strip.point[0],&outer_strip.point[0],frame);
    transform_vector(&outer_strip.point[1],&outer_strip.point[1],frame);
    transform_vector(&core_strip.point[0],&core_strip.point[0],frame);
    transform_vector(&core_strip.point[1],&core_strip.point[1],frame);
    qcopy(&frame[3], vars->unk_20);
    qcopy(&middle_strip.point[2], &middle_edge); qcopy(&outer_strip.point[2], &outer_edge); qcopy(&core_strip.point[2], &core_edge);
    FastVecScale(&middle_strip.point[3],&middle_strip.point[2],-1.0f);
    FastVecScale(&outer_strip.point[3],&outer_strip.point[2],-1.0f);
    FastVecScale(&core_strip.point[3],&core_strip.point[2],-1.0f);
    transform_vector(&middle_strip.point[2],&middle_strip.point[2],frame);
    transform_vector(&middle_strip.point[3],&middle_strip.point[3],frame);
    transform_vector(&outer_strip.point[2],&outer_strip.point[2],frame);
    transform_vector(&outer_strip.point[3],&outer_strip.point[3],frame);
    transform_vector(&core_strip.point[2],&core_strip.point[2],frame);
    transform_vector(&core_strip.point[3],&core_strip.point[3],frame);
    draw_world_quad(&middle_strip,0,0); draw_world_quad(&outer_strip,0,0); draw_world_quad(&core_strip,0,0);
}

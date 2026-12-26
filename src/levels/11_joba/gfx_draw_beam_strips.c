#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaGfxDraw2Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x30];
    /* 0x60 */ f32 unk_60;
} JobaGfxDraw2Vars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
typedef struct {
    Vector point[4];
    unsigned int color[4];
    float uv[8];
    u64 reserved, texture, setup, state;
} EffectPacket;
extern unsigned int g_beam_strips_l11_middle_color __attribute__((sda));
extern unsigned int g_beam_strips_l11_outer_color __attribute__((sda));
extern unsigned int g_beam_strips_l11_inner_color __attribute__((sda));
extern Vector g_beam_l11_camera_position;
extern u64 GetEffectTextureDescriptor(int);
extern int func_001163B0(void);
extern float math_random_float_range(float,float);
/* The packet initialiser: a different copy of the same body in each level. */
extern void ref_L11_00459F30_3(void *);
extern void FastVecSub(void *,void *,void *);
extern void vec_scale_to_length(void *,void *,float);
extern void FastVecCross(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern void transform_vector(void *,void *,void *);
extern void draw_world_quad(void *,int,int);

/* Build the three textured strips around the effect's two endpoints. */
/* Draws the crackling energy strips between the two ends of a beam effect. */
void gfx_l11_draw_beam_strips(Moby *moby)
{
    EffectPacket middle_strip,outer_strip,inner_strip;
    u64 texture;
    Vector basis[4];
    Vector middle_offset,outer_offset,inner_offset;
    JobaGfxDraw2Vars *pvars=moby->pvars;
    u64 setup=0xFF9000000260ULL;
    u64 state=0x8000000048ULL;
    middle_strip.texture=GetEffectTextureDescriptor(16);
    middle_strip.setup=setup;
    middle_strip.reserved=0;
    middle_strip.state=0x8000000040ULL | ((u64)(func_001163B0()%2+1)<<2);
    middle_strip.color[1]=g_beam_strips_l11_middle_color; middle_strip.color[0]=g_beam_strips_l11_middle_color; middle_strip.color[3]=g_beam_strips_l11_middle_color; middle_strip.color[2]=g_beam_strips_l11_middle_color;
    outer_strip.texture=GetEffectTextureDescriptor(16);
    outer_strip.setup=setup; outer_strip.state=state; outer_strip.reserved=0;
    outer_strip.color[1]=g_beam_strips_l11_outer_color; outer_strip.color[0]=g_beam_strips_l11_outer_color; outer_strip.color[3]=g_beam_strips_l11_outer_color; outer_strip.color[2]=g_beam_strips_l11_outer_color;
    texture=GetEffectTextureDescriptor(16);
    inner_strip.texture=texture; inner_strip.setup=setup; inner_strip.state=state;
    inner_strip.reserved=0; inner_strip.color[1]=g_beam_strips_l11_inner_color; inner_strip.color[0]=g_beam_strips_l11_inner_color; inner_strip.color[3]=g_beam_strips_l11_inner_color; inner_strip.color[2]=g_beam_strips_l11_inner_color;
    middle_offset.q=0; outer_offset.q=0; inner_offset.q=0;
    middle_offset.f[3]=1.0f; outer_offset.f[3]=1.0f; inner_offset.f[3]=1.0f;
    inner_offset.f[2]=math_random_float_range(0.2f,0.25f);
    middle_offset.f[2]=math_random_float_range(0.3f,0.4f);
    outer_offset.f[2]=middle_offset.f[2]+middle_offset.f[2];
    inner_offset.f[2]*=pvars->unk_60;
    outer_offset.f[2]*=pvars->unk_60;
    middle_offset.f[2]*=pvars->unk_60;
    ref_L11_00459F30_3(&middle_strip); ref_L11_00459F30_3(&outer_strip); ref_L11_00459F30_3(&inner_strip);
    middle_strip.uv[0]=0; middle_strip.uv[1]=0; middle_strip.uv[2]=0; middle_strip.uv[3]=1; middle_strip.uv[4]=1; middle_strip.uv[5]=0; middle_strip.uv[6]=1; middle_strip.uv[7]=1;
    outer_strip.uv[0]=0; outer_strip.uv[1]=0; outer_strip.uv[2]=0; outer_strip.uv[3]=1; outer_strip.uv[4]=1; outer_strip.uv[5]=0; outer_strip.uv[6]=1; outer_strip.uv[7]=1;
    inner_strip.uv[0]=0; inner_strip.uv[1]=0; inner_strip.uv[2]=0; inner_strip.uv[3]=1; inner_strip.uv[4]=1; inner_strip.uv[5]=0; inner_strip.uv[6]=1; inner_strip.uv[7]=1;
    /* Builds a basis with the beam direction first and the start point as the origin. */
    FastVecSub(&basis[0],pvars->unk_20,pvars->unk_10);
    vec_scale_to_length(&basis[0],&basis[0],1.0f);
    FastVecSub(&basis[1],&g_beam_l11_camera_position,pvars->unk_10);
    FastVecCross(&basis[2],&basis[1],&basis[0]);
    vec_scale_to_length(&basis[2],&basis[2],1.0f);
    FastVecCross(&basis[1],&basis[0],&basis[2]);
    qcopy(&basis[3], pvars->unk_10);
    qcopy(&middle_strip.point[0], &middle_offset); qcopy(&outer_strip.point[0], &outer_offset); qcopy(&inner_strip.point[0], &inner_offset);
    FastVecScale(&middle_strip.point[1],&middle_strip.point[0],-1.0f);
    FastVecScale(&outer_strip.point[1],&outer_strip.point[0],-1.0f);
    FastVecScale(&inner_strip.point[1],&inner_strip.point[0],-1.0f);
    transform_vector(&middle_strip.point[0],&middle_strip.point[0],basis);
    transform_vector(&middle_strip.point[1],&middle_strip.point[1],basis);
    transform_vector(&outer_strip.point[0],&outer_strip.point[0],basis);
    transform_vector(&outer_strip.point[1],&outer_strip.point[1],basis);
    transform_vector(&inner_strip.point[0],&inner_strip.point[0],basis);
    transform_vector(&inner_strip.point[1],&inner_strip.point[1],basis);
    qcopy(&basis[3], pvars->unk_20);
    qcopy(&middle_strip.point[2], &middle_offset); qcopy(&outer_strip.point[2], &outer_offset); qcopy(&inner_strip.point[2], &inner_offset);
    FastVecScale(&middle_strip.point[3],&middle_strip.point[2],-1.0f);
    FastVecScale(&outer_strip.point[3],&outer_strip.point[2],-1.0f);
    FastVecScale(&inner_strip.point[3],&inner_strip.point[2],-1.0f);
    transform_vector(&middle_strip.point[2],&middle_strip.point[2],basis);
    transform_vector(&middle_strip.point[3],&middle_strip.point[3],basis);
    transform_vector(&outer_strip.point[2],&outer_strip.point[2],basis);
    transform_vector(&outer_strip.point[3],&outer_strip.point[3],basis);
    transform_vector(&inner_strip.point[2],&inner_strip.point[2],basis);
    transform_vector(&inner_strip.point[3],&inner_strip.point[3],basis);
    draw_world_quad(&middle_strip,0,0); draw_world_quad(&outer_strip,0,0); draw_world_quad(&inner_strip,0,0);
}

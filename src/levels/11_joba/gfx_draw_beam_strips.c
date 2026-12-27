#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct JobaGfxDraw2Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x30];
    /* 0x60 */ f32 unk_60;
} JobaGfxDraw2Vars;

extern unsigned int g_beam_strips_middle_color_l11 __attribute__((sda));
extern unsigned int g_beam_strips_outer_color_l11 __attribute__((sda));
extern unsigned int g_beam_strips_inner_color_l11 __attribute__((sda));
extern Vec4 g_beam_camera_position_l11;
/* The packet initialiser: a different copy of the same body in each level. */
extern void gfx_init_square_packet(void *);

/* Build the three textured strips around the effect's two endpoints. */
/* Draws the crackling energy strips between the two ends of a beam effect. */
void gfx_draw_beam_strips_l11(Moby *moby)
{
    WorldQuad middle_strip,outer_strip,inner_strip;
    u64 texture;
    Vec4 basis[4];
    Vec4 middle_offset,outer_offset,inner_offset;
    JobaGfxDraw2Vars *pvars=moby->pvars;
    u64 setup=GS_TEX1_SMOOTH;
    u64 state=GS_BLEND_ADD | GS_BLEND_FIXED(128);
    middle_strip.tex0=GetEffectTextureDescriptor(16);
    middle_strip.tex1=setup;
    middle_strip.clamp=0;
    middle_strip.alpha=0x8000000040ULL | ((u64)(rand()%2+1)<<2);
    middle_strip.colors[1]=g_beam_strips_middle_color_l11; middle_strip.colors[0]=g_beam_strips_middle_color_l11; middle_strip.colors[3]=g_beam_strips_middle_color_l11; middle_strip.colors[2]=g_beam_strips_middle_color_l11;
    outer_strip.tex0=GetEffectTextureDescriptor(16);
    outer_strip.tex1=setup; outer_strip.alpha=state; outer_strip.clamp=0;
    outer_strip.colors[1]=g_beam_strips_outer_color_l11; outer_strip.colors[0]=g_beam_strips_outer_color_l11; outer_strip.colors[3]=g_beam_strips_outer_color_l11; outer_strip.colors[2]=g_beam_strips_outer_color_l11;
    texture=GetEffectTextureDescriptor(16);
    inner_strip.tex0=texture; inner_strip.tex1=setup; inner_strip.alpha=state;
    inner_strip.clamp=0; inner_strip.colors[1]=g_beam_strips_inner_color_l11; inner_strip.colors[0]=g_beam_strips_inner_color_l11; inner_strip.colors[3]=g_beam_strips_inner_color_l11; inner_strip.colors[2]=g_beam_strips_inner_color_l11;
    middle_offset.q=0; outer_offset.q=0; inner_offset.q=0;
    middle_offset.f[3]=1.0f; outer_offset.f[3]=1.0f; inner_offset.f[3]=1.0f;
    inner_offset.f[2]=math_random_float_range(0.2f,0.25f);
    middle_offset.f[2]=math_random_float_range(0.3f,0.4f);
    outer_offset.f[2]=middle_offset.f[2]+middle_offset.f[2];
    inner_offset.f[2]*=pvars->unk_60;
    outer_offset.f[2]*=pvars->unk_60;
    middle_offset.f[2]*=pvars->unk_60;
    gfx_init_square_packet(&middle_strip); gfx_init_square_packet(&outer_strip); gfx_init_square_packet(&inner_strip);
    middle_strip.uv[0][0]=0; middle_strip.uv[0][1]=0; middle_strip.uv[1][0]=0; middle_strip.uv[1][1]=1; middle_strip.uv[2][0]=1; middle_strip.uv[2][1]=0; middle_strip.uv[3][0]=1; middle_strip.uv[3][1]=1;
    outer_strip.uv[0][0]=0; outer_strip.uv[0][1]=0; outer_strip.uv[1][0]=0; outer_strip.uv[1][1]=1; outer_strip.uv[2][0]=1; outer_strip.uv[2][1]=0; outer_strip.uv[3][0]=1; outer_strip.uv[3][1]=1;
    inner_strip.uv[0][0]=0; inner_strip.uv[0][1]=0; inner_strip.uv[1][0]=0; inner_strip.uv[1][1]=1; inner_strip.uv[2][0]=1; inner_strip.uv[2][1]=0; inner_strip.uv[3][0]=1; inner_strip.uv[3][1]=1;
    /* Builds a basis with the beam direction first and the start point as the origin. */
    FastVecSub(basis,pvars->unk_20,pvars->unk_10);
    vec_scale_to_length(basis,basis,1.0f);
    FastVecSub(&basis[1],&g_beam_camera_position_l11,pvars->unk_10);
    FastVecCross(&basis[2],&basis[1],basis);
    vec_scale_to_length(&basis[2],&basis[2],1.0f);
    FastVecCross(&basis[1],basis,&basis[2]);
    qcopy(&basis[3], pvars->unk_10);
    qcopy(middle_strip.corners, &middle_offset); qcopy(outer_strip.corners, &outer_offset); qcopy(inner_strip.corners, &inner_offset);
    FastVecScale(middle_strip.corners[1],middle_strip.corners,-1.0f);
    FastVecScale(outer_strip.corners[1],outer_strip.corners,-1.0f);
    FastVecScale(inner_strip.corners[1],inner_strip.corners,-1.0f);
    transform_vector(middle_strip.corners,middle_strip.corners,basis);
    transform_vector(middle_strip.corners[1],middle_strip.corners[1],basis);
    transform_vector(outer_strip.corners,outer_strip.corners,basis);
    transform_vector(outer_strip.corners[1],outer_strip.corners[1],basis);
    transform_vector(inner_strip.corners,inner_strip.corners,basis);
    transform_vector(inner_strip.corners[1],inner_strip.corners[1],basis);
    qcopy(&basis[3], pvars->unk_20);
    qcopy(middle_strip.corners[2], &middle_offset); qcopy(outer_strip.corners[2], &outer_offset); qcopy(inner_strip.corners[2], &inner_offset);
    FastVecScale(middle_strip.corners[3],middle_strip.corners[2],-1.0f);
    FastVecScale(outer_strip.corners[3],outer_strip.corners[2],-1.0f);
    FastVecScale(inner_strip.corners[3],inner_strip.corners[2],-1.0f);
    transform_vector(middle_strip.corners[2],middle_strip.corners[2],basis);
    transform_vector(middle_strip.corners[3],middle_strip.corners[3],basis);
    transform_vector(outer_strip.corners[2],outer_strip.corners[2],basis);
    transform_vector(outer_strip.corners[3],outer_strip.corners[3],basis);
    transform_vector(inner_strip.corners[2],inner_strip.corners[2],basis);
    transform_vector(inner_strip.corners[3],inner_strip.corners[3],basis);
    draw_world_quad(&middle_strip,0,0); draw_world_quad(&outer_strip,0,0); draw_world_quad(&inner_strip,0,0);
}

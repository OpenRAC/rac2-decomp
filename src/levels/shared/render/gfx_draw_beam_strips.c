#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "structs/world_quad.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw8Vars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x30];
    /* 0x60 */ f32 unk_60;
} GfxDraw8Vars;

/* The init call goes to a different copy of the same body per level
 * (02: gfx_init_large_sprite_packet_b at 0x422690, 11: sprite_reset_large_record at 0x4336F0),
 * hence gfx_init_large_sprite_packet_b_any. */
extern unsigned int g_beam_strips_middle_color_l02 __attribute__((sda));
extern unsigned int g_beam_strips_outer_color_l02 __attribute__((sda));
extern unsigned int g_beam_strips_core_color_l02 __attribute__((sda));
extern CameraSystem g_camera_l02;
/* The packet initialiser: a different copy of the same body in each level. */
extern void gfx_init_large_sprite_packet_b_any(void *);

/* Build the three textured strips around the effect's two endpoints. */
void gfx_draw_beam_strips_l02(Moby *moby)
{
    WorldQuad middle_strip,outer_strip,core_strip;
    u64 texture;
    Vec4 frame[4];
    Vec4 middle_edge,outer_edge,core_edge;
    GfxDraw8Vars *vars=moby->pvars;
    u64 setup=GS_TEX1_SMOOTH;
    u64 state=GS_BLEND_ADD | GS_BLEND_FIXED(128);
    middle_strip.tex0=GetEffectTextureDescriptor(16);
    middle_strip.tex1=setup;
    middle_strip.clamp=0;
    middle_strip.alpha=0x8000000040ULL | ((u64)(rand()%2+1)<<2);
    middle_strip.colors[1]=g_beam_strips_middle_color_l02; middle_strip.colors[0]=g_beam_strips_middle_color_l02; middle_strip.colors[3]=g_beam_strips_middle_color_l02; middle_strip.colors[2]=g_beam_strips_middle_color_l02;
    outer_strip.tex0=GetEffectTextureDescriptor(16);
    outer_strip.tex1=setup; outer_strip.alpha=state; outer_strip.clamp=0;
    outer_strip.colors[1]=g_beam_strips_outer_color_l02; outer_strip.colors[0]=g_beam_strips_outer_color_l02; outer_strip.colors[3]=g_beam_strips_outer_color_l02; outer_strip.colors[2]=g_beam_strips_outer_color_l02;
    texture=GetEffectTextureDescriptor(16);
    core_strip.tex0=texture; core_strip.tex1=setup; core_strip.alpha=state;
    core_strip.clamp=0; core_strip.colors[1]=g_beam_strips_core_color_l02; core_strip.colors[0]=g_beam_strips_core_color_l02; core_strip.colors[3]=g_beam_strips_core_color_l02; core_strip.colors[2]=g_beam_strips_core_color_l02;
    middle_edge.q=0; outer_edge.q=0; core_edge.q=0;
    middle_edge.f[3]=1.0f; outer_edge.f[3]=1.0f; core_edge.f[3]=1.0f;
    core_edge.f[2]=math_random_float_range(0.2f,0.25f);
    middle_edge.f[2]=math_random_float_range(0.3f,0.4f);
    outer_edge.f[2]=middle_edge.f[2]+middle_edge.f[2];
    core_edge.f[2]*=vars->unk_60;
    outer_edge.f[2]*=vars->unk_60;
    middle_edge.f[2]*=vars->unk_60;
    gfx_init_large_sprite_packet_b_any(&middle_strip); gfx_init_large_sprite_packet_b_any(&outer_strip); gfx_init_large_sprite_packet_b_any(&core_strip);
    middle_strip.uv[0][0]=0; middle_strip.uv[0][1]=0; middle_strip.uv[1][0]=0; middle_strip.uv[1][1]=1; middle_strip.uv[2][0]=1; middle_strip.uv[2][1]=0; middle_strip.uv[3][0]=1; middle_strip.uv[3][1]=1;
    outer_strip.uv[0][0]=0; outer_strip.uv[0][1]=0; outer_strip.uv[1][0]=0; outer_strip.uv[1][1]=1; outer_strip.uv[2][0]=1; outer_strip.uv[2][1]=0; outer_strip.uv[3][0]=1; outer_strip.uv[3][1]=1;
    core_strip.uv[0][0]=0; core_strip.uv[0][1]=0; core_strip.uv[1][0]=0; core_strip.uv[1][1]=1; core_strip.uv[2][0]=1; core_strip.uv[2][1]=0; core_strip.uv[3][0]=1; core_strip.uv[3][1]=1;
    FastVecSub(frame,vars->unk_20,vars->unk_10);
    vec_scale_to_length(frame,frame,1.0f);
    FastVecSub(&frame[1],(Vec4 *)g_camera_l02.pos,vars->unk_10);
    FastVecCross(&frame[2],&frame[1],frame);
    vec_scale_to_length(&frame[2],&frame[2],1.0f);
    FastVecCross(&frame[1],frame,&frame[2]);
    qcopy(&frame[3], vars->unk_10);
    qcopy(middle_strip.corners, &middle_edge); qcopy(outer_strip.corners, &outer_edge); qcopy(core_strip.corners, &core_edge);
    FastVecScale(middle_strip.corners[1],middle_strip.corners,-1.0f);
    FastVecScale(outer_strip.corners[1],outer_strip.corners,-1.0f);
    FastVecScale(core_strip.corners[1],core_strip.corners,-1.0f);
    transform_vector(middle_strip.corners,middle_strip.corners,frame);
    transform_vector(middle_strip.corners[1],middle_strip.corners[1],frame);
    transform_vector(outer_strip.corners,outer_strip.corners,frame);
    transform_vector(outer_strip.corners[1],outer_strip.corners[1],frame);
    transform_vector(core_strip.corners,core_strip.corners,frame);
    transform_vector(core_strip.corners[1],core_strip.corners[1],frame);
    qcopy(&frame[3], vars->unk_20);
    qcopy(middle_strip.corners[2], &middle_edge); qcopy(outer_strip.corners[2], &outer_edge); qcopy(core_strip.corners[2], &core_edge);
    FastVecScale(middle_strip.corners[3],middle_strip.corners[2],-1.0f);
    FastVecScale(outer_strip.corners[3],outer_strip.corners[2],-1.0f);
    FastVecScale(core_strip.corners[3],core_strip.corners[2],-1.0f);
    transform_vector(middle_strip.corners[2],middle_strip.corners[2],frame);
    transform_vector(middle_strip.corners[3],middle_strip.corners[3],frame);
    transform_vector(outer_strip.corners[2],outer_strip.corners[2],frame);
    transform_vector(outer_strip.corners[3],outer_strip.corners[3],frame);
    transform_vector(core_strip.corners[2],core_strip.corners[2],frame);
    transform_vector(core_strip.corners[3],core_strip.corners[3],frame);
    draw_world_quad(&middle_strip,0,0); draw_world_quad(&outer_strip,0,0); draw_world_quad(&core_strip,0,0);
}

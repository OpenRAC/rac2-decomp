#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

typedef struct { WorldQuad packet; VecQuad firstSide,secondSide,direction,end,scratch; } BeamWorkspace;
extern CameraSystem g_camera_l19;
extern float g_beam_uv_u_table_l19[] __attribute__((sda));
extern float g_beam_uv_v_table_l19[] __attribute__((sda));

/* Draws the object's 25-unit beam along its heading: a wide tinted quad, then a narrow white core. */
void gfx_draw_beam_along_heading(Moby *moby)
{
    BeamWorkspace beam;
    int i, j;
    vec_scale_to_length(&beam.direction,moby->rot_rows[2],*(float *)(moby->pvars+0xc));
    FastVecAdd(&beam.end,moby->position,&beam.direction);
    FastVecSub(&beam.firstSide,moby->position,(char *)g_camera_l19.pos);
    FastVecSub(&beam.secondSide,&beam.end,(char *)g_camera_l19.pos);
    FastVecCross(&beam.firstSide,&beam.firstSide,&beam.direction);
    vec_scale_to_length(&beam.firstSide,&beam.firstSide,0.15f);
    FastVecCross(&beam.secondSide,&beam.secondSide,&beam.direction);
    vec_scale_to_length(&beam.secondSide,&beam.secondSide,0.15f);
    beam.packet.tex0=GetEffectTextureDescriptor(14);
    beam.packet.tex1=GS_TEX1_SMOOTH;
    beam.packet.alpha=GS_BLEND_ADD | GS_BLEND_FIXED(128);
    beam.packet.clamp=0;
    beam.packet.colors[0] = beam.packet.colors[1] = beam.packet.colors[2] = beam.packet.colors[3] = 0x80243278;
    for (i = 0; i < 4; i++) {
        beam.packet.uv[i][0] = g_beam_uv_u_table_l19[i * 2];
        beam.packet.uv[i][1] = g_beam_uv_v_table_l19[i * 2];
    }
    FastVecSub(&beam.scratch,moby->position,&beam.firstSide);
    *(VecQuad *)beam.packet.corners[0]=beam.scratch;
    FastVecAdd(&beam.scratch,moby->position,&beam.firstSide);
    *(VecQuad *)beam.packet.corners[1]=beam.scratch;
    FastVecSub(&beam.scratch,&beam.end,&beam.secondSide);
    *(VecQuad *)beam.packet.corners[2]=beam.scratch;
    FastVecAdd(&beam.scratch,&beam.end,&beam.secondSide);
    *(VecQuad *)beam.packet.corners[3]=beam.scratch;
    draw_world_quad(&beam.packet,0,0);
    FastVecSub(&beam.firstSide,moby->position,(char *)g_camera_l19.pos);
    FastVecSub(&beam.secondSide,&beam.end,(char *)g_camera_l19.pos);
    FastVecCross(&beam.firstSide,&beam.firstSide,&beam.direction);
    vec_scale_to_length(&beam.firstSide,&beam.firstSide,0.05f);
    FastVecCross(&beam.secondSide,&beam.secondSide,&beam.direction);
    vec_scale_to_length(&beam.secondSide,&beam.secondSide,0.05f);
    beam.packet.tex0=GetEffectTextureDescriptor(14);
    beam.packet.tex1=GS_TEX1_SMOOTH;
    beam.packet.alpha=GS_BLEND_ADD | GS_BLEND_FIXED(128);
    beam.packet.clamp=0;
    beam.packet.colors[0] = beam.packet.colors[1] = beam.packet.colors[2] = beam.packet.colors[3] = 0x80808080;
    for (j = 0; j < 4; j++) {
        beam.packet.uv[j][0] = g_beam_uv_u_table_l19[j * 2];
        beam.packet.uv[j][1] = g_beam_uv_v_table_l19[j * 2];
    }
    FastVecSub(&beam.scratch,moby->position,&beam.firstSide);
    *(VecQuad *)beam.packet.corners[0]=beam.scratch;
    FastVecAdd(&beam.scratch,moby->position,&beam.firstSide);
    *(VecQuad *)beam.packet.corners[1]=beam.scratch;
    FastVecSub(&beam.scratch,&beam.end,&beam.secondSide);
    *(VecQuad *)beam.packet.corners[2]=beam.scratch;
    FastVecAdd(&beam.scratch,&beam.end,&beam.secondSide);
    *(VecQuad *)beam.packet.corners[3]=beam.scratch;
    draw_world_quad(&beam.packet,0,0);
}

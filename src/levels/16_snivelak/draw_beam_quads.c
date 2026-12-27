#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

typedef struct { WorldQuad packet; VecQuad firstSide,secondSide,direction,end,scratch; } BeamWorkspace;
extern CameraSystem g_camera_l16;
extern float g_quad_uv_x_table[] __attribute__((sda));
extern float g_quad_uv_y_table[] __attribute__((sda));

/* Draws the object's 25-unit beam along its heading: a wide tinted quad, then a narrow white core. */
void DrawBeamQuads(Moby *object)
{
    BeamWorkspace local;
    int i, j;
    ((float *)&local.direction)[0]=FastCos(object->rot[2])*25.0f;
    ((float *)&local.direction)[1]=FastSin(object->rot[2])*25.0f;
    ((float *)&local.direction)[2]=0.0f;
    FastVecAdd(&local.end,object->position,&local.direction);
    FastVecSub(&local.firstSide,object->position,(char *)g_camera_l16.pos);
    FastVecSub(&local.secondSide,&local.end,(char *)g_camera_l16.pos);
    FastVecCross(&local.firstSide,&local.firstSide,&local.direction);
    vec_scale_to_length(&local.firstSide,&local.firstSide,0.15f);
    FastVecCross(&local.secondSide,&local.secondSide,&local.direction);
    vec_scale_to_length(&local.secondSide,&local.secondSide,0.15f);
    local.packet.tex0=GetEffectTextureDescriptor(14);
    local.packet.tex1=GS_TEX1_SMOOTH;
    local.packet.alpha=GS_BLEND_ADD | GS_BLEND_FIXED(128);
    local.packet.clamp=0;
    local.packet.colors[0] = local.packet.colors[1] = local.packet.colors[2] = local.packet.colors[3] = 0x80243278;
    for (i = 0; i < 4; i++) {
        local.packet.uv[i][0] = g_quad_uv_x_table[i * 2];
        local.packet.uv[i][1] = g_quad_uv_y_table[i * 2];
    }
    FastVecSub(&local.scratch,object->position,&local.firstSide);
    *(VecQuad *)local.packet.corners[0]=local.scratch;
    FastVecAdd(&local.scratch,object->position,&local.firstSide);
    *(VecQuad *)local.packet.corners[1]=local.scratch;
    FastVecSub(&local.scratch,&local.end,&local.secondSide);
    *(VecQuad *)local.packet.corners[2]=local.scratch;
    FastVecAdd(&local.scratch,&local.end,&local.secondSide);
    *(VecQuad *)local.packet.corners[3]=local.scratch;
    draw_world_quad(&local.packet,0,0);
    FastVecSub(&local.firstSide,object->position,(char *)g_camera_l16.pos);
    FastVecSub(&local.secondSide,&local.end,(char *)g_camera_l16.pos);
    FastVecCross(&local.firstSide,&local.firstSide,&local.direction);
    vec_scale_to_length(&local.firstSide,&local.firstSide,0.05f);
    FastVecCross(&local.secondSide,&local.secondSide,&local.direction);
    vec_scale_to_length(&local.secondSide,&local.secondSide,0.05f);
    local.packet.tex0=GetEffectTextureDescriptor(14);
    local.packet.tex1=GS_TEX1_SMOOTH;
    local.packet.alpha=GS_BLEND_ADD | GS_BLEND_FIXED(128);
    local.packet.clamp=0;
    local.packet.colors[0] = local.packet.colors[1] = local.packet.colors[2] = local.packet.colors[3] = 0x80808080;
    for (j = 0; j < 4; j++) {
        local.packet.uv[j][0] = g_quad_uv_x_table[j * 2];
        local.packet.uv[j][1] = g_quad_uv_y_table[j * 2];
    }
    FastVecSub(&local.scratch,object->position,&local.firstSide);
    *(VecQuad *)local.packet.corners[0]=local.scratch;
    FastVecAdd(&local.scratch,object->position,&local.firstSide);
    *(VecQuad *)local.packet.corners[1]=local.scratch;
    FastVecSub(&local.scratch,&local.end,&local.secondSide);
    *(VecQuad *)local.packet.corners[2]=local.scratch;
    FastVecAdd(&local.scratch,&local.end,&local.secondSide);
    *(VecQuad *)local.packet.corners[3]=local.scratch;
    draw_world_quad(&local.packet,0,0);
}

#include "common.h"
#include "structs/camera.h"
#include "structs/gs_packet.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/text.h"
#include "game/particles.h"
#include "structs/world_quad.h"
/* electric_orb_draw_ball: draws the object's effect. It builds a basis from the object's
 * position, transforms the 290-vertex mesh into g_nanotech_ball_points_l20 and submits it in three
 * overlapping strips, then draws 32 quads whose corners come from g_nanotech_ball_indices_l20. */
#include "structs/moby.h"
#include "pvars/electric_orb.h"
#include "structs/vector.h"
extern int g_electric_ball_texture __attribute__((sda));
extern float g_electric_ball_basis_scale __attribute__((sda));
extern float g_electric_ball_narrow_size __attribute__((sda));
extern float g_electric_ball_wide_ratio __attribute__((sda));
extern int g_electric_ball_alpha __attribute__((sda));
extern CameraSystem g_camera_l20;
extern float g_nanotech_ball_points_l20[][3];
extern Vec4 g_nanotech_ball_vertices_l20[];
extern float g_nanotech_ball_uvs_l20[][2];
extern Vec4 g_nanotech_ball_scales_l20[];
extern short g_nanotech_ball_indices_l20[32][4];

/* Draws the glowing ball of the electric orb and the small flares around it. */
void electric_orb_draw_ball(Moby *object)
{
    WorldQuad packet;
    Vec4 basis[4], up, relative, transformed;
    unsigned int colors[290];
    ElectricOrbVars *state=object->pvars;
    short *face;
    float wide,narrow;
    unsigned int rgba;
    int i,j;
    packet.tex0=GetEffectTextureDescriptor(g_electric_ball_texture);
    packet.tex1=GS_TEX1_SMOOTH;
    packet.alpha=GS_BLEND_MIX | GS_BLEND_FIXED(128);
    packet.clamp=0;
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    set_vector_unit_z(&up);
    basis[3].q=*(VecQuad *)object->position;
    basis[3].f[3]=1.0f;
    FastVecSub(&relative,(Vec4 *)g_camera_l20.pos,&basis[3]);
    vec_scale_to_length(basis,&relative,1.0f);
    FastVecCross(&basis[1],basis,&up);
    vec_scale_to_length(&basis[1],&basis[1],1.0f);
    FastVecCross(&basis[2],&basis[1],basis);
    FastVecScale(basis,basis,g_electric_ball_basis_scale);
    FastVecScale(&basis[1],&basis[1],g_electric_ball_basis_scale);
    FastVecScale(&basis[2],&basis[2],g_electric_ball_basis_scale);
    rgba=FloatToInt((float)g_electric_ball_alpha * *(f32 *)&state->intensity);
    packet.colors[0]=packet.colors[1]=packet.colors[2]=packet.colors[3]=(rgba&0xffffff)|state->rgb;
    VU1_addGSregister(GS_REG_TEX0, GetEffectTextureDescriptor(g_electric_ball_texture));
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_MIX | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    VU1_addGSregister(GS_REG_FBA, 0);
    font_queue_vu_state();
    for (j=0;j<290;j++) {
        transform_vector(&transformed,&g_nanotech_ball_vertices_l20[j],basis);
        g_nanotech_ball_points_l20[j][0]=transformed.f[0];
        g_nanotech_ball_points_l20[j][1]=transformed.f[1];
        g_nanotech_ball_points_l20[j][2]=transformed.f[2];
        colors[j]=packet.colors[0];
    }
    part_draw_glint_effect(148,g_nanotech_ball_points_l20,colors,g_nanotech_ball_uvs_l20,1);
    part_draw_glint_effect(109,g_nanotech_ball_points_l20[146],colors+146,g_nanotech_ball_uvs_l20[146],1);
    part_draw_glint_effect(36,g_nanotech_ball_points_l20[254],colors+254,g_nanotech_ball_uvs_l20[254],1);
    packet.tex0=GetEffectTextureDescriptor(11);
    packet.alpha=GS_BLEND_ADD | GS_BLEND_FIXED(128);
    rgba=FloatToInt(*(f32 *)&state->intensity*64.0f);
    packet.colors[0]=packet.colors[1]=(rgba<<24)|state->rgb;
    packet.colors[3]=0;packet.colors[2]=0;
    wide=g_electric_ball_narrow_size*g_electric_ball_wide_ratio;
    narrow=g_electric_ball_narrow_size;
    for (i=0;i<32;i++) {
        face=g_nanotech_ball_indices_l20[i];
        for (j=0;j<4;j++,face++) {
            int index=*face;
            if (j>=2) FastVecScale(packet.corners[j],&g_nanotech_ball_scales_l20[index],wide);
            else FastVecScale(packet.corners[j],&g_nanotech_ball_scales_l20[index],narrow);
        }
        packet.uv[0][0]=0.5f;
        packet.uv[0][1]=0.5f;
        packet.uv[1][0]=0.5f;
        packet.uv[1][1]=0.5f;
        packet.uv[2][0]=0.5f;
        packet.uv[2][1]=1.0f;
        packet.uv[3][0]=0.5f;
        packet.uv[3][1]=1.0f;
        draw_world_quad(&packet,basis,0);
    }
}

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

typedef struct {
    WorldQuad packet;
    float a[4];
    float b[4];
    float c[4];
    VecQuad dead;
    VecQuad axis;
} GfxBeamQuadFrame;

extern void sprite_reset_large_record_any(void *);
extern char g_beam_quad_2_view_position[];

/* Fills an effect packet (texture 14, uv square, corners from the state block's two reference points) and draws it. */
void gfx_draw_beam_quad_between_points_2(Moby *obj)
{
    GfxBeamQuadFrame quad;
    char *vars = obj->pvars;
    char *p0;
    char *p1;

    quad.packet.tex0 = GetEffectTextureDescriptor(14);
    p1 = vars + 0x310;
    p0 = vars + 0x300;
    quad.axis = 0;
    quad.packet.tex1 = GS_TEX1_SMOOTH;
    quad.packet.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    quad.packet.clamp = GS_CLAMP_REPEAT;
    quad.packet.colors[1] = 0x1F7F7F7F;
    quad.packet.colors[0] = 0x1F7F7F7F;
    quad.packet.colors[3] = 0x1F7F7F7F;
    ((float *)&quad.axis)[3] = 1.0f;
    quad.packet.colors[2] = 0x1F7F7F7F;
    ((float *)&quad.axis)[2] = 0.05f;
    sprite_reset_large_record_any(&quad.packet);
    quad.packet.uv[0][0] = 0;
    quad.packet.uv[0][1] = 0;
    quad.packet.uv[1][0] = 0;
    quad.packet.uv[1][1] = 1.0f;
    quad.packet.uv[2][0] = 1.0f;
    quad.packet.uv[2][1] = 0;
    quad.packet.uv[3][0] = 1.0f;
    quad.packet.uv[3][1] = 1.0f;
    FastVecSub(quad.a, p1, p0);
    vec_scale_to_length(quad.a, quad.a, 1.0f);
    FastVecSub(quad.b, g_beam_quad_2_view_position, p0);
    FastVecCross(quad.c, quad.b, quad.a);
    vec_scale_to_length(quad.c, quad.c, 1.0f);
    FastVecCross(quad.b, quad.a, quad.c);
    quad.dead = *(VecQuad *)p0;
    *(VecQuad *)quad.packet.corners[0] = quad.axis;
    FastVecScale(quad.packet.corners[1], quad.packet.corners, -1.0f);
    transform_vector(quad.packet.corners, quad.packet.corners, quad.a);
    transform_vector(quad.packet.corners[1], quad.packet.corners[1], quad.a);
    quad.dead = *(VecQuad *)p1;
    *(VecQuad *)quad.packet.corners[2] = quad.axis;
    FastVecScale(quad.packet.corners[3], quad.packet.corners[2], -1.0f);
    transform_vector(quad.packet.corners[2], quad.packet.corners[2], quad.a);
    transform_vector(quad.packet.corners[3], quad.packet.corners[3], quad.a);
    draw_world_quad(&quad.packet, 0, 0);
}

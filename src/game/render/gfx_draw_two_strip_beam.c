#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

extern void gfx_init_small_quad_packet(void *);
extern CameraSystem g_camera;

/* A two-strip beam from start to end (the gfx_draw_twin_beam_ribbons_2_l00 layout): textures 0x2F and
   0x30, the alpha in the top byte of both colours, the strip's u running from u0 to u0+1,
   half width at the far end. */
void gfx_draw_two_strip_beam(Vec4 *start, Vec4 *end, int unused2, int alpha, int unused4, int mode,
                   float width, float unused, float u0)
{
    WorldQuad first, second;
    Vec4 basis[4], nearSize, farSize;

    first.tex0 = GetEffectTextureDescriptor(0x2F);
    first.alpha = ((unsigned long)mode << 2) | 0x8000000040UL;
    first.tex1 = GS_TEX1_SMOOTH;
    first.colors[2] = first.colors[3] = 0x800000;
    first.colors[0] = first.colors[1] = (alpha << 24) + 0x800000;
    first.clamp = GS_CLAMP_REPEAT;
    second.tex0 = GetEffectTextureDescriptor(0x30);
    nearSize.q = 0;
    farSize.q = 0;
    second.tex1 = GS_TEX1_SMOOTH;
    second.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    second.colors[2] = second.colors[3] = 0x800000;
    second.colors[0] = second.colors[1] = (alpha << 24) + 0xFFFFFF;
    second.clamp = GS_CLAMP_REPEAT;
    nearSize.f[3] = 1;
    farSize.f[3] = 1;
    nearSize.f[2] = width;
    farSize.f[2] = width;
    gfx_init_small_quad_packet(&first);
    gfx_init_small_quad_packet(&second);
    first.uv[0][0] = u0; first.uv[0][1] = 0; first.uv[1][0] = u0; first.uv[1][1] = 1;
    first.uv[2][0] = u0 + 1; first.uv[2][1] = 0; first.uv[3][0] = u0 + 1; first.uv[3][1] = 1;
    second.uv[0][0] = u0; second.uv[0][1] = 0; second.uv[1][0] = u0; second.uv[1][1] = 1;
    second.uv[2][0] = u0 + 1; second.uv[2][1] = 0; second.uv[3][0] = u0 + 1; second.uv[3][1] = 1;
    FastVecSub(basis, end, start); vec_scale_to_length(basis, basis, 1);
    FastVecSub(&basis[1], g_camera.pos, start); FastVecCross(&basis[2], &basis[1], basis);
    vec_scale_to_length(&basis[2], &basis[2], 1); FastVecCross(&basis[1], basis, &basis[2]);
    basis[3].q = (VecQuad)start->q;
    *(VecQuad *)first.corners[0] = (VecQuad)nearSize.q; *(VecQuad *)second.corners[0] = (VecQuad)farSize.q;
    FastVecScale(first.corners[1], &first, -1); FastVecScale(second.corners[1], &second, -1);
    transform_vector(&first, &first, basis); transform_vector(first.corners[1], first.corners[1], basis);
    transform_vector(&second, &second, basis); transform_vector(second.corners[1], second.corners[1], basis);
    basis[3].q = (VecQuad)end->q;
    nearSize.f[2] *= 0.5f; farSize.f[2] *= 0.5f;
    *(VecQuad *)first.corners[2] = (VecQuad)nearSize.q; *(VecQuad *)second.corners[2] = (VecQuad)farSize.q;
    FastVecScale(first.corners[3], first.corners[2], -1); FastVecScale(second.corners[3], second.corners[2], -1);
    transform_vector(first.corners[2], first.corners[2], basis); transform_vector(first.corners[3], first.corners[3], basis);
    transform_vector(second.corners[2], second.corners[2], basis); transform_vector(second.corners[3], second.corners[3], basis);
    draw_world_quad(&first, 0, 0); draw_world_quad(&second, 0, 0);
}

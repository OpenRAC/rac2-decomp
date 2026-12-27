#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

extern void gfx_init_quad_packet(void *);
extern CameraSystem g_camera_l05;

/* A single strip of the gfx_l00_draw_twin_beam_ribbons_2 kind from start to end, one colour, a caller
   texture, the same width at both ends and each end's basis taken from that end. */
/* Draws a flat glowing strip from a start point to an end point with a given color, texture
   and width. */
void gfx_draw_glowing_strip(Vec4 *start, Vec4 *end, unsigned int color, int texture, float width)
{
    WorldQuad strip;
    Vec4 basis[4], size;

    strip.tex0 = GetEffectTextureDescriptor(texture);
    size.q = 0;
    strip.tex1 = GS_TEX1_SMOOTH;
    strip.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    strip.colors[3] = strip.colors[2] = strip.colors[1] = strip.colors[0] = color;
    size.f[2] = width;
    strip.clamp = GS_CLAMP_REPEAT;
    size.f[3] = 1;
    gfx_init_quad_packet(&strip);
    strip.uv[0][0] = 0; strip.uv[0][1] = 0; strip.uv[1][0] = 0; strip.uv[1][1] = 1;
    strip.uv[2][0] = 1; strip.uv[2][1] = 0; strip.uv[3][0] = 1; strip.uv[3][1] = 1;
    FastVecSub(basis, end, start); vec_scale_to_length(basis, basis, 1);
    FastVecSub(&basis[1], g_camera_l05.pos, start); FastVecCross(&basis[2], &basis[1], basis);
    vec_scale_to_length(&basis[2], &basis[2], 1); FastVecCross(&basis[1], basis, &basis[2]);
    basis[3].q = (VecQuad)start->q;
    *(VecQuad *)strip.corners[0] = (VecQuad)size.q;
    FastVecScale(strip.corners[1], &strip, -1);
    transform_vector(&strip, &strip, basis); transform_vector(strip.corners[1], strip.corners[1], basis);
    FastVecSub(basis, end, start); vec_scale_to_length(basis, basis, 1);
    FastVecSub(&basis[1], g_camera_l05.pos, end); FastVecCross(&basis[2], &basis[1], basis);
    vec_scale_to_length(&basis[2], &basis[2], 1); FastVecCross(&basis[1], basis, &basis[2]);
    basis[3].q = (VecQuad)end->q;
    *(VecQuad *)strip.corners[2] = (VecQuad)size.q;
    FastVecScale(strip.corners[3], strip.corners[2], -1);
    transform_vector(strip.corners[2], strip.corners[2], basis); transform_vector(strip.corners[3], strip.corners[3], basis);
    draw_world_quad(&strip, 0, 0);
}

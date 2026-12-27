#include "common.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "structs/world_quad.h"

extern CameraSystem g_camera_l11;
extern float g_ribbon_u_step __attribute__((sda));
extern void gfx_init_small_sprite_packet_b_any_2(char *);

/* Draws a fixed-UV ribbon and a scaled scrolling layer along a point chain. */
void ribbon_draw_two_layer_l11(Vec4 *points, int count, int flags, u32 color0, u32 color1, float width, float scale) {
    Vec4 basis[4];
    WorldQuad mainQuad, innerQuad;
    Vec4 template0, template1;
    float u, nextU;
    int i;
    mainQuad.tex0 = GetEffectTextureDescriptor(0x2B);
    mainQuad.alpha = ((u64)(u32)flags << 32) | 0x68;
    mainQuad.tex1 = GS_TEX1_SMOOTH;
    mainQuad.clamp = GS_CLAMP_REPEAT;
    mainQuad.colors[0] = mainQuad.colors[1] = mainQuad.colors[2] = mainQuad.colors[3] = color0;
    gfx_init_small_sprite_packet_b_any_2((char *)&mainQuad);
    mainQuad.uv[0][0] = 0.0f; mainQuad.uv[0][1] = 0.0f;
    mainQuad.uv[1][0] = 0.0f; mainQuad.uv[1][1] = 1.0f;
    mainQuad.uv[2][0] = 1.0f; mainQuad.uv[2][1] = 0.0f;
    mainQuad.uv[3][0] = 1.0f; mainQuad.uv[3][1] = 1.0f;
    innerQuad.tex0 = GetEffectTextureDescriptor(0x2B);
    innerQuad.tex1 = GS_TEX1_SMOOTH;
    innerQuad.clamp = GS_CLAMP_REPEAT;
    innerQuad.alpha = ((u64)(long)(flags / 3) << 32) | 0x68;
    innerQuad.colors[0] = innerQuad.colors[1] = innerQuad.colors[2] = innerQuad.colors[3] = color1;
    gfx_init_small_sprite_packet_b_any_2((char *)&innerQuad);
    innerQuad.uv[0][0] = 0.0f; innerQuad.uv[0][1] = 0.0f;
    innerQuad.uv[1][0] = 0.0f; innerQuad.uv[1][1] = 1.0f;
    innerQuad.uv[2][0] = g_ribbon_u_step; innerQuad.uv[2][1] = 0.0f;
    innerQuad.uv[3][0] = g_ribbon_u_step; innerQuad.uv[3][1] = 1.0f;
    template0.q = 0;
    template1.q = 0;
    template0.f[3] = 1.0f;
    template1.f[3] = 1.0f;
    template0.f[2] = width;
    template1.f[2] = width * scale;
    FastVecSub(basis, &points[1], points);
    vec_scale_to_length(basis, basis, 1.0f);
    FastVecSub(&basis[1], g_camera_l11.pos, points);
    FastVecCross(&basis[2], &basis[1], basis);
    vec_scale_to_length(&basis[2], &basis[2], 1.0f);
    FastVecCross(&basis[1], basis, &basis[2]);
    qcopy(&basis[3], points);
    qcopy(mainQuad.corners, &template0);
    FastVecScale(mainQuad.corners[1], mainQuad.corners, -1.0f);
    transform_vector(mainQuad.corners, mainQuad.corners, basis);
    transform_vector(mainQuad.corners[1], mainQuad.corners[1], basis);
    qcopy(innerQuad.corners, &template1);
    FastVecScale(innerQuad.corners[1], innerQuad.corners, -1.0f);
    transform_vector(innerQuad.corners, innerQuad.corners, basis);
    transform_vector(innerQuad.corners[1], innerQuad.corners[1], basis);
    for (i = 1; i < count - 1; i++) {
        qcopy(mainQuad.corners[2], &template0);
        FastVecScale(mainQuad.corners[3], mainQuad.corners[2], -1.0f);
        qcopy(innerQuad.corners[2], &template1);
        FastVecScale(innerQuad.corners[3], innerQuad.corners[2], -1.0f);
        FastVecSub(basis, &points[i + 1], &points[i]);
        vec_scale_to_length(basis, basis, 1.0f);
        FastVecSub(&basis[1], g_camera_l11.pos, &points[i]);
        FastVecCross(&basis[2], &basis[1], basis);
        vec_scale_to_length(&basis[2], &basis[2], 1.0f);
        FastVecCross(&basis[1], basis, &basis[2]);
        qcopy(&basis[3], &points[i]);
        transform_vector(mainQuad.corners[2], mainQuad.corners[2], basis);
        transform_vector(mainQuad.corners[3], mainQuad.corners[3], basis);
        transform_vector(innerQuad.corners[2], innerQuad.corners[2], basis);
        transform_vector(innerQuad.corners[3], innerQuad.corners[3], basis);
        if (i == count - 2) {
            mainQuad.colors[2] = 0; mainQuad.colors[3] = 0;
            innerQuad.colors[2] = 0; innerQuad.colors[3] = 0;
        }
        draw_world_quad(&mainQuad, 0, 0);
        draw_world_quad(&innerQuad, 0, 0);
        u = g_ribbon_u_step * IntToFloat(i);
        nextU = u + g_ribbon_u_step;
        if (u >= 1.0f) {
            u -= 1.0f;
            nextU -= 1.0f;
        }
        innerQuad.uv[0][0] = u; innerQuad.uv[1][0] = u;
        innerQuad.uv[2][0] = nextU; innerQuad.uv[3][0] = nextU;
        qcopy(mainQuad.corners, mainQuad.corners[2]);
        qcopy(mainQuad.corners[1], mainQuad.corners[3]);
        qcopy(innerQuad.corners, innerQuad.corners[2]);
        qcopy(innerQuad.corners[1], innerQuad.corners[3]);
    }
}

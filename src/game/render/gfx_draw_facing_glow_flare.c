#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/render.h"
#include "structs/camera.h"
#include "structs/world_quad.h"

extern CameraSystem g_camera;
extern void gfx_init_large_quad_packet(char *p);

/* Draws a two-layer glowing flare at a position, turned to face the camera. The second layer is half the size of the first. */
void gfx_draw_facing_glow_flare(char *unused, float *pos, int color, int first, int second, float scale)
{
    WorldQuad pkt;
    float m[16];
    float quat[4];
    float off[4];
    long long r;
    float dx, dy;

    gfx_init_large_quad_packet(&pkt);
    pkt.uv[0][0] = 0;
    pkt.uv[1][1] = 1.0f;
    pkt.uv[2][0] = 1.0f;
    pkt.uv[3][0] = 1.0f;
    pkt.uv[3][1] = 1.0f;
    pkt.uv[0][1] = 0;
    pkt.uv[1][0] = 0;
    pkt.uv[2][1] = 0;
    r = GetEffectTextureDescriptor(11);
    pkt.clamp = 0;
    pkt.tex0 = r;
    pkt.tex1 = GS_TEX1_SMOOTH;
    pkt.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    dx = g_camera.pos[0] - pos[0];
    dy = g_camera.pos[1] - pos[1];
    pkt.colors[3] = color + first;
    pkt.colors[2] = color + first;
    pkt.colors[1] = color + first;
    pkt.colors[0] = color + first;
    quat[3] = 0;
    quat[2] = fast_arc_tan(dx, dy);
    quat[1] = -fast_arc_tan(vec_distance_xy(pos, g_camera.pos),
                              g_camera.pos[2] - pos[2]);
    quat[0] = math_random_angle();
    euler_to_matrix(m, quat);
    FastVecSub(off, g_camera.pos, pos);
    vec_scale_to_length(off, off, 0.5f);
    m[12] = pos[0] + off[0];
    m[13] = pos[1] + off[1];
    m[14] = pos[2] + off[2];
    m[15] = 1.0f;
    FastVecScale(&pkt, &pkt, scale);
    FastVecScale(pkt.corners[1], pkt.corners[1], scale);
    FastVecScale(pkt.corners[2], pkt.corners[2], scale);
    FastVecScale(pkt.corners[3], pkt.corners[3], scale);
    draw_world_quad(&pkt, m, 0);
    pkt.colors[3] = color + second;
    pkt.colors[2] = color + second;
    pkt.colors[1] = color + second;
    pkt.colors[0] = color + second;
    FastVecScale(&pkt, &pkt, 0.5f);
    FastVecScale(pkt.corners[1], pkt.corners[1], 0.5f);
    FastVecScale(pkt.corners[2], pkt.corners[2], 0.5f);
    FastVecScale(pkt.corners[3], pkt.corners[3], 0.5f);
    draw_world_quad(&pkt, m, 0);
}

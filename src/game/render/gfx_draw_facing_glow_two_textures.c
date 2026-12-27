#include "common.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "structs/camera.h"
#include "structs/world_quad.h"

extern CameraSystem g_camera;
extern void gfx_init_large_quad_packet(char *);

typedef char WorldQuadExtent[(sizeof(WorldQuad) == 0x90) ? 1 : -1];

/* The qualified 0031CB78 sibling uses the same packet and camera-facing
 * construction. This variant draws textures 5/42 with its own two colors. */
/* Draws a two-layer glow at a position, turned to face the camera, using two different textures and colors. */
void gfx_draw_facing_glow_two_textures(char *unused, float *pos, float scale, int first, int second)
{
    WorldQuad packet;
    float matrix[16] __attribute__((aligned(16)));
    float euler[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    u64 texture;
    float dx, dy;

    gfx_init_large_quad_packet((char *)&packet);
    packet.uv[0][0] = 0.0f;
    packet.uv[1][1] = 1.0f;
    packet.uv[2][0] = 1.0f;
    packet.uv[3][0] = 1.0f;
    packet.uv[3][1] = 1.0f;
    packet.uv[0][1] = 0.0f;
    packet.uv[1][0] = 0.0f;
    packet.uv[2][1] = 0.0f;
    texture = GetEffectTextureDescriptor(5);
    packet.clamp = GS_CLAMP_REPEAT;
    packet.tex0 = texture;
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    dx = g_camera.pos[0] - pos[0];
    dy = g_camera.pos[1] - pos[1];
    packet.colors[3] = (u32)first + 0x30000000;
    packet.colors[2] = (u32)first + 0x30000000;
    packet.colors[1] = (u32)first + 0x30000000;
    packet.colors[0] = (u32)first + 0x30000000;
    euler[3] = 0.0f;
    euler[2] = fast_arc_tan(dx, dy);
    euler[1] = -fast_arc_tan(vec_distance_xy(pos, g_camera.pos),
                              g_camera.pos[2] - pos[2]);
    euler[0] = math_random_angle();
    euler_to_matrix(matrix, euler);
    FastVecSub(offset, g_camera.pos, pos);
    vec_scale_to_length(offset, offset, 0.5f);
    matrix[12] = pos[0] + offset[0];
    matrix[13] = pos[1] + offset[1];
    matrix[14] = pos[2] + offset[2];
    matrix[15] = 1.0f;
    FastVecScale(packet.corners[0], packet.corners[0], scale);
    FastVecScale(packet.corners[1], packet.corners[1], scale);
    FastVecScale(packet.corners[2], packet.corners[2], scale);
    FastVecScale(packet.corners[3], packet.corners[3], scale);
    draw_world_quad(&packet, matrix, 0);
    packet.tex0 = GetEffectTextureDescriptor(42);
    packet.colors[3] = (u32)second + 0x20000000;
    packet.colors[2] = (u32)second + 0x20000000;
    packet.colors[1] = (u32)second + 0x20000000;
    packet.colors[0] = (u32)second + 0x20000000;
    FastVecScale(packet.corners[0], packet.corners[0], 1.0f);
    FastVecScale(packet.corners[1], packet.corners[1], 1.0f);
    FastVecScale(packet.corners[2], packet.corners[2], 1.0f);
    FastVecScale(packet.corners[3], packet.corners[3], 1.0f);
    draw_world_quad(&packet, matrix, 0);
}

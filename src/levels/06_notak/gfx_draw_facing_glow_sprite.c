#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"

typedef float NotakVec[4] __attribute__((aligned(16)));

extern CameraSystem g_camera_l06;
extern char g_glow_sprite_corners __attribute__((sda));

/* Draws a small glowing sprite that always faces the camera at the object's position. */
void gfx_draw_facing_glow_sprite_l06(Moby *obj) {
    WorldQuad packet;
    NotakVec matrix[4], corner, up, dir;
    u32 color;
    int i;
    qcopy(matrix[3], obj->position);
    matrix[3][3] = 1.0f;
    color = 0x307F4040;
    packet.tex0 = GetEffectTextureDescriptor(8);
    packet.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.clamp = GS_CLAMP_REPEAT;
    packet.uv[0][0] = 0; packet.uv[0][1] = 0; packet.uv[1][0] = 0; packet.uv[1][1] = 1;
    packet.uv[2][0] = 1; packet.uv[2][1] = 0; packet.uv[3][0] = 1; packet.uv[3][1] = 1;
    if (!math_random_int_below(4)) color = 0x7F7F4040;
    color = (color & 0xFFFFFF) | ((u32)FloatToInt(IntToFloat(color >> 24)) << 24);
    *(VecQuad *)up = 0; up[2] = 1; up[3] = 1;
    packet.colors[3] = color; packet.colors[2] = color; packet.colors[1] = color; packet.colors[0] = color;
    FastVecSub(dir, g_camera_l06.pos, matrix[3]);
    vec_scale_to_length(matrix[0], dir, 1);
    FastVecCross(matrix[1], matrix[0], up);
    vec_scale_to_length(matrix[1], matrix[1], 1);
    FastVecCross(matrix[2], matrix[1], matrix[0]);
    FastVecScale(dir, matrix[0], 0.2f);
    FastVecAdd(matrix[3], matrix[3], dir);
    for (i = 0; i < 4; i++) {
        FastVecScale(corner, &g_glow_sprite_corners + i * 16, 0.2f);
        transform_vector(packet.corners[i], corner, matrix);
    }
    draw_world_quad(&packet, 0, 0);
}

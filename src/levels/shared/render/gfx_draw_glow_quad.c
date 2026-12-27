#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw10Vars {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ u32 unk_C4;
} GfxDraw10Vars;

extern CameraSystem g_camera_l18;
extern float g_billboard_corners_l18[][4] __attribute__((sda));
extern float g_glow_quad_basis_x_length __attribute__((sda));
extern float g_glow_quad_offset_scale __attribute__((sda));
extern float g_glow_quad_basis_y_length[] __attribute__((sda));
extern float g_glow_quad_basis_z_length[] __attribute__((sda));
/* Draws a glowing flat square that always faces the camera at the object effect point. */
void gfx_draw_glow_quad(Moby *object)
{
    float basis[4][4], up[4], offset[4];
    WorldQuad packet;
    GfxDraw10Vars *state = object->pvars;
    float *source;
    float *vertex;
    s32 i;
    *(VecQuad *)up = 0;
    up[2] = 1.0f;
    up[3] = 1.0f;
    vec_copy(basis[3], (u8 *)state + 0x90);
    FastVecSub(basis[0], g_camera_l18.pos, basis[3]);
    vec_scale_to_length(basis[0], basis[0], 1.0f);
    FastVecCross(basis[1], basis[0], up);
    vec_scale_to_length(basis[1], basis[1], 1.0f);
    FastVecCross(basis[2], basis[1], basis[0]);
    vec_scale_to_length(basis[0], basis[0], g_glow_quad_basis_x_length);
    vec_scale_to_length(basis[1], basis[1], g_glow_quad_basis_y_length[0]);
    vec_scale_to_length(basis[2], basis[2], g_glow_quad_basis_z_length[0]);
    FastVecScale(offset, basis[0], g_glow_quad_offset_scale);
    FastVecAdd(basis[3], basis[3], offset);
    packet.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    packet.tex1 = GS_TEX1_SMOOTH;
    packet.clamp = GS_CLAMP_EDGE;
    packet.uv[0][0] = 0;
    packet.uv[0][1] = 0;
    packet.uv[1][0] = 0;
    packet.uv[1][1] = 1;
    packet.uv[2][0] = 1;
    packet.uv[2][1] = 0;
    packet.uv[3][0] = 1;
    packet.uv[3][1] = 1.0f;
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3] = state->unk_C4;
    source = g_billboard_corners_l18[0];
    for (i = 3, vertex = packet.corners[0]; i >= 0; i--) {
        FastVecScale(vertex, source, state->unk_C0);
        source += 4;
        transform_vector(vertex, vertex, basis);
        vertex += 4;
    }
    packet.tex0 = GetEffectTextureDescriptor(11);
    draw_world_quad(&packet, 0, 0);
    packet.tex0 = GetEffectTextureDescriptor(6);
    draw_world_quad(&packet, 0, 0);
}

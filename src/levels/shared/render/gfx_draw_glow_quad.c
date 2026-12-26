#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw10Vars {
    /* 0x00 */ u8 pad_00[0xC0];
    /* 0xC0 */ f32 unk_C0;
    /* 0xC4 */ u32 unk_C4;
} GfxDraw10Vars;

typedef int VectorBits __attribute__((mode(TI)));
typedef struct { float vertex[4][4]; u32 color[4]; float uv[8]; u64 primitive, texture, mode, flags; } GlowQuad;
extern float g_camera_l18_position[4];
extern float g_quad_l18_corner_table[][4] __attribute__((sda));
extern float g_glow_quad_basis_x_length __attribute__((sda));
extern float g_glow_quad_offset_scale __attribute__((sda));
extern float g_glow_quad_basis_y_length[] __attribute__((sda));
extern float g_glow_quad_basis_z_length[] __attribute__((sda));
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern u64 GetEffectTextureDescriptor(s32);
extern void draw_world_quad(void *, void *, s32);
/* Draws a glowing flat square that always faces the camera at the object effect point. */
void gfx_draw_glow_quad(Moby *object)
{
    float basis[4][4], up[4], offset[4];
    GlowQuad packet;
    GfxDraw10Vars *state = object->pvars;
    float *source;
    float *vertex;
    s32 i;
    *(VectorBits *)up = 0;
    up[2] = 1.0f;
    up[3] = 1.0f;
    *(VectorBits *)basis[3] = *(VectorBits *)((u8 *)state + 0x90);
    FastVecSub(basis[0], g_camera_l18_position, basis[3]);
    vec_scale_to_length(basis[0], basis[0], 1.0f);
    FastVecCross(basis[1], basis[0], up);
    vec_scale_to_length(basis[1], basis[1], 1.0f);
    FastVecCross(basis[2], basis[1], basis[0]);
    vec_scale_to_length(basis[0], basis[0], g_glow_quad_basis_x_length);
    vec_scale_to_length(basis[1], basis[1], g_glow_quad_basis_y_length[0]);
    vec_scale_to_length(basis[2], basis[2], g_glow_quad_basis_z_length[0]);
    FastVecScale(offset, basis[0], g_glow_quad_offset_scale);
    FastVecAdd(basis[3], basis[3], offset);
    packet.flags = 0x8000000048ULL;
    packet.mode = 0xFF9000000260ULL;
    packet.primitive = 5;
    packet.uv[0] = 0;
    packet.uv[1] = 0;
    packet.uv[2] = 0;
    packet.uv[3] = 1;
    packet.uv[4] = 1;
    packet.uv[5] = 0;
    packet.uv[6] = 1;
    packet.uv[7] = 1.0f;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = state->unk_C4;
    source = g_quad_l18_corner_table[0];
    for (i = 3, vertex = packet.vertex[0]; i >= 0; i--) {
        FastVecScale(vertex, source, state->unk_C0);
        source += 4;
        transform_vector(vertex, vertex, basis);
        vertex += 4;
    }
    packet.texture = GetEffectTextureDescriptor(11);
    draw_world_quad(&packet, 0, 0);
    packet.texture = GetEffectTextureDescriptor(6);
    draw_world_quad(&packet, 0, 0);
}

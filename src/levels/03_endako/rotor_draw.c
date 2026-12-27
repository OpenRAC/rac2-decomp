#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "structs/gs_packet.h"
#include "structs/world_quad.h"


extern int g_rotor_texture_a __attribute__((sda));
extern int g_rotor_texture_b __attribute__((sda));
extern int g_rotor_texture_c __attribute__((sda));
extern int g_rotor_blend_mode_a __attribute__((sda));
extern int g_rotor_blend_mode_b __attribute__((sda));
extern float g_rotor_quad_depths[] SDATA(D_L03_001B0060);
extern float g_rotor_uv_u_a[] SDATA(D_L03_001B0088);
extern float g_rotor_uv_v_a[] MACRO_ADDR;
extern float g_rotor_uv_u_b[] SDATA(D_L03_001B00A8);
extern float g_rotor_uv_v_b[] MACRO_ADDR;
extern float g_rotor_uv_u_c[] SDATA(D_L03_001B00C8);
extern float g_rotor_uv_v_c[] MACRO_ADDR;
extern int g_rotor_color_table_a[] SDATA(D_L03_001B00E8);
extern int g_rotor_color_table_b[] SDATA(D_L03_001B00F8);
extern int g_rotor_color_table_c[] SDATA(D_L03_001B0108);
extern VecQuad g_rotor_quad_corners[] SDATA(D_L03_001B0120);

/* Draws the spinning rotor obj as stacked flat rings, using its spin, wobble and fade values. */
void rotor_draw(Moby *obj)
{
    WorldQuad quad;
    float rotation[12];
    float world_matrix[16];
    float angle[4];
    float *state = obj->pvars;
    float blend, intensity;

    copy_matrix_rotation(world_matrix, obj->rot_rows);
    if (state[0] != 1.0f)
        scale_matrix_rows(world_matrix, world_matrix, state[0]);
    qcopy(&world_matrix[12], obj->position);
    world_matrix[15] = 1.0f;
    blend = FastSin(state[1]) * 0.5f + 0.5f;
    intensity = FastSin(state[4]) * 0.5f + 0.5f;
    quad.tex0 = GetEffectTextureDescriptor(g_rotor_texture_a);
    quad.alpha = ((u64)g_rotor_blend_mode_a << 2) |
        ((u64)g_rotor_blend_mode_b << 6) | ((u64)0x8000 << 24);
    quad.tex1 = GS_TEX1_SMOOTH;
    quad.clamp = 0;
    {
        int i, color, side;
        for (i = 0; i < 4; i++) {
            side = i & 1;
            quad.uv[i][0] = g_rotor_uv_u_a[i*2];
            quad.uv[i][1] = g_rotor_uv_v_a[i*2];
            color = FastTweenColor(g_rotor_color_table_a[side], g_rotor_color_table_a[side+2], blend);
            quad.colors[i] = color;
            quad.colors[i] = FastTweenColor(color & 0xFFFFFF, color, state[5]);
            qcopy(quad.corners[i], &g_rotor_quad_corners[side]);
        }
    }
    *(VecQuad *)angle = 0;
    angle[0] = 0.19634955f;
    euler_rotation_basis(rotation, angle);
    matrix_mul_vec3(quad.corners[2], quad.corners[2], rotation);
    matrix_mul_vec3(quad.corners[3], quad.corners[3], rotation);
    multiply_matrix3x3(rotation, rotation, rotation);
    {
        int i, j;
        for (i = 0; (float)i < 32.0f; i++) {
            j = (i & 1) ? 2 : 0;
            matrix_mul_vec3(quad.corners[j], quad.corners[j], rotation);
            matrix_mul_vec3(quad.corners[j+1], quad.corners[j+1], rotation);
            draw_world_quad(&quad, world_matrix, 1);
        }
    }
    quad.tex0 = GetEffectTextureDescriptor(g_rotor_texture_b);
    angle[0] = 0.5235988f;
    euler_rotation_basis(rotation, angle);
    {
        int i, color, side;
        for (i = 0; i < 4; i++) {
            side = i & 1;
            quad.uv[i][0] = g_rotor_uv_u_b[i*2];
            quad.uv[i][1] = g_rotor_uv_v_b[i*2];
            color = FastTweenColor(g_rotor_color_table_b[side], g_rotor_color_table_b[side+2], intensity);
            quad.colors[i] = color;
            quad.colors[i] = FastTweenColor(color & 0xFFFFFF, color, state[5]);
            qcopy(quad.corners[i], g_rotor_quad_corners);
            if (side) ((float *)quad.corners[i])[2] -= intensity * 0.1f + 0.5f;
            matrix_mul_vec3(quad.corners[i], quad.corners[i], rotation);
        }
    }
    angle[0] = -0.06544985f;
    euler_rotation_basis(rotation, angle);
    matrix_mul_vec3(quad.corners[2], quad.corners[2], rotation);
    matrix_mul_vec3(quad.corners[3], quad.corners[3], rotation);
    multiply_matrix3x3(rotation, rotation, rotation);
    {
        int i, j;
        for (i = 0; i < 16; i++) {
            j = (i & 1) ? 2 : 0;
            matrix_mul_vec3(quad.corners[j], quad.corners[j], rotation);
            matrix_mul_vec3(quad.corners[j+1], quad.corners[j+1], rotation);
            draw_world_quad(&quad, world_matrix, 1);
        }
    }
    {
        int i;
        for (i = 0; i < 4; i++)
            ((float *)quad.corners[i])[2] = -((float *)quad.corners[i])[2];
    }
    {
        int i, j;
        for (i = 0; i < 16; i++) {
            j = (i & 1) ? 0 : 2;
            matrix_mul_vec3(quad.corners[j], quad.corners[j], rotation);
            matrix_mul_vec3(quad.corners[j+1], quad.corners[j+1], rotation);
            draw_world_quad(&quad, world_matrix, 1);
        }
    }
    quad.tex0 = GetEffectTextureDescriptor(g_rotor_texture_c);
    angle[0] = state[2];
    euler_rotation_basis(rotation, angle);
    {
        int i, color;
        for (i = 0; i < 4; i++) {
            quad.uv[i][0] = g_rotor_uv_u_c[i*2];
            quad.uv[i][1] = g_rotor_uv_v_c[i*2];
            color = g_rotor_color_table_c[i];
            quad.colors[i] = FastTweenColor(color & 0xFFFFFF, color, state[5]);
            qcopy(quad.corners[i], g_rotor_quad_corners);
            ((float *)quad.corners[i])[2] = g_rotor_quad_depths[i&1];
            matrix_mul_vec3(quad.corners[i], quad.corners[i], rotation);
        }
    }
    angle[0] = 0.15707964f;
    euler_rotation_basis(rotation, angle);
    matrix_mul_vec3(quad.corners[2], quad.corners[2], rotation);
    matrix_mul_vec3(quad.corners[3], quad.corners[3], rotation);
    multiply_matrix3x3(rotation, rotation, rotation);
    {
        int i, j;
        for (i = 0; i < 20; i++) {
            j = (i & 1) ? 2 : 0;
            matrix_mul_vec3(quad.corners[j], quad.corners[j], rotation);
            matrix_mul_vec3(quad.corners[j+1], quad.corners[j+1], rotation);
            draw_world_quad(&quad, world_matrix, 1);
        }
    }
    angle[0] = state[3];
    euler_rotation_basis(rotation, angle);
    {
        int i;
        for (i = 0; i < 4; i++) {
            qcopy(quad.corners[i], g_rotor_quad_corners);
            ((float *)quad.corners[i])[2] = g_rotor_quad_depths[(i&1)+2];
            matrix_mul_vec3(quad.corners[i], quad.corners[i], rotation);
        }
    }
    angle[0] = 0.15707964f;
    euler_rotation_basis(rotation, angle);
    matrix_mul_vec3(quad.corners[2], quad.corners[2], rotation);
    matrix_mul_vec3(quad.corners[3], quad.corners[3], rotation);
    multiply_matrix3x3(rotation, rotation, rotation);
    {
        int i, j;
        for (i = 0; i < 20; i++) {
            j = (i & 1) ? 2 : 0;
            matrix_mul_vec3(quad.corners[j], quad.corners[j], rotation);
            matrix_mul_vec3(quad.corners[j+1], quad.corners[j+1], rotation);
            draw_world_quad(&quad, world_matrix, 1);
        }
    }
}

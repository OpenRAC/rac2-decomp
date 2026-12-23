#include "include_asm.h"
#include "names.h"

/* func_00327D50 is a unit of its own: it reads small data (-G8), and retail
   reloads its 16-byte clear as one register (the compiler's default since
   ti_one_gpr.py). func_00327D08 in 00327038-g8.c calls it. */

typedef unsigned int RenderQuad __attribute__((mode(TI)));
typedef union { RenderQuad word; float v[4]; } RenderVector;
typedef struct { float x, y, z, w; } RenderVec __attribute__((aligned(16)));

/* The 144-byte quad packet func_00280B90 draws: four vertices, their colours,
   their UVs and four GS words. */
typedef struct {
    RenderVec vertex[4];
    unsigned int color[4];
    float uv[4][2];
    long long tag[4];
} RenderPacket;

extern long long GetEffectTextureDescriptor(int);
extern void FastVecSub(void *, const void *, const void *);
extern void vec_scale_to_length(void *, const void *, float);
extern void FastVecCross(void *, const void *, const void *);
extern void FastVecScale(void *, const void *, float);
extern void transform_vector(void *, const void *, const void *);
extern void gfx_world_to_screen_unit(void *, float *, float *);
extern float math_fast_sin_or_cos_a(float);
extern float math_fast_sin_or_cos_b(float);
extern float math_ease_out_quad(float);
extern float FastAddRotations(float, float);
extern void draw_world_quad(void *, void *, int);
extern RenderVec g_camera_eye_state;
extern int g_distortion_ring_bits_base __attribute__((sda));
extern int g_distortion_ring_bits_mid_a __attribute__((sda));
extern int g_distortion_ring_bits_mid_b __attribute__((sda));
extern int g_distortion_ring_bits_mid_c __attribute__((sda));
extern int g_distortion_ring_bits_high __attribute__((sda));
extern int g_distortion_ring_texture_id __attribute__((sda));
extern unsigned int g_distortion_ring_color __attribute__((sda));
extern float g_distortion_ring_duration __attribute__((sda));
/* 48 quads of a flat ring of 98 vertices: per corner a vertex index and an
   index into the angle table, which holds an angle and its step. */
extern short g_distortion_ring_faces[][4][2];
extern RenderVec g_distortion_ring_vertices[];
extern float g_random_angle_pairs[][2];

/* Draws the object's ring facing the camera (D_001B5340), scaled by its
   state's size, with each corner's UV taken from its screen position and
   pushed along a rotating angle; the push weakens as the size nears
   D_001B00F4. Then advances every angle. */
void gfx_draw_distortion_ring(char *moby)
{
    RenderPacket packet;
    RenderVec matrix[4];
    RenderVector up;
    char *pvars;
    int face, corner, angle_index, vertex_index;
    long long gs_flags;
    float *u_coord, *v_coord, *first_u;
    float uv_shift, strength, wobble_cos, wobble_sin;

    pvars = *(char **)(moby + 0x68);
    up.word = 0;
    up.v[2] = 1.0f;
    packet.tag[1] = GetEffectTextureDescriptor(g_distortion_ring_texture_id);
    packet.tag[2] = 0xFF9000000260LL;
    gs_flags = (long long)g_distortion_ring_bits_base;
    gs_flags |= (long long)g_distortion_ring_bits_mid_a << 2;
    gs_flags |= (long long)g_distortion_ring_bits_mid_b << 4;
    gs_flags |= (long long)g_distortion_ring_bits_mid_c << 6;
    gs_flags |= (long long)g_distortion_ring_bits_high << 32;
    packet.tag[3] = gs_flags;
    packet.tag[0] = 0;
    FastVecSub(&matrix[0], &g_camera_eye_state, moby + 0x10);
    vec_scale_to_length(&matrix[0], &matrix[0], 1.0f);
    FastVecCross(&matrix[1], &matrix[0], &up);
    vec_scale_to_length(&matrix[1], &matrix[1], 1.0f);
    FastVecCross(&matrix[2], &matrix[1], &matrix[0]);
    matrix[3].x = *(float *)(moby + 0x10);
    matrix[3].y = *(float *)(moby + 0x14);
    matrix[3].z = *(float *)(moby + 0x18);
    matrix[3].w = 1.0f;
    packet.color[3] = g_distortion_ring_color;
    packet.color[2] = g_distortion_ring_color;
    packet.color[1] = g_distortion_ring_color;
    packet.color[0] = g_distortion_ring_color;
    first_u = &packet.uv[0][0];
    for (face = 0; face < 48; face++) {
        v_coord = &packet.uv[0][1];
        u_coord = first_u;
        for (corner = 0; corner < 4; corner++) {
            vertex_index = g_distortion_ring_faces[face][corner][0];
            angle_index = g_distortion_ring_faces[face][corner][1];
            FastVecScale(&packet.vertex[corner], &g_distortion_ring_vertices[vertex_index], *(float *)(pvars + 0x24) * 2.0f);
            transform_vector(&packet.vertex[corner], &packet.vertex[corner], matrix);
            gfx_world_to_screen_unit(&packet.vertex[corner], &packet.uv[corner][0], &packet.uv[corner][1]);
            wobble_cos = math_fast_sin_or_cos_a(g_random_angle_pairs[angle_index][0]);
            uv_shift = wobble_cos * math_ease_out_quad((1.0f - *(float *)(pvars + 0x24) / g_distortion_ring_duration) * 0.0125f);
            *u_coord += uv_shift;
            wobble_sin = math_fast_sin_or_cos_b(g_random_angle_pairs[angle_index][0]);
            strength = math_ease_out_quad((1.0f - *(float *)(pvars + 0x24) / g_distortion_ring_duration) * 0.0125f);
            uv_shift = -wobble_sin;
            uv_shift *= strength;
            *v_coord += uv_shift;
            if (*u_coord > 1.0f) *u_coord = 1.0f;
            else if (*u_coord < 0.0f) *u_coord = 0.0f;
            if (*v_coord > 1.0f) *v_coord = 1.0f;
            else if (*v_coord < 0.0f) *v_coord = 0.0f;
            v_coord += 2;
            u_coord += 2;
        }
        draw_world_quad(&packet, 0, 0);
    }
    for (face = 0; face < 98; face++)
        g_random_angle_pairs[face][0] = FastAddRotations(g_random_angle_pairs[face][0], g_random_angle_pairs[face][1]);
}

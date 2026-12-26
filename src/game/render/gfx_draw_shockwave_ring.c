#include "common.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw4Vars {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ f32 unk_64;
} GfxDraw4Vars;

typedef struct { float x, y, z, w; } RenderVec __attribute__((aligned(16)));

/* The 144-byte quad packet func_00280B90 draws: four vertices, their colours,
   their UVs and four GS words. */

extern long long GetEffectTextureDescriptor(int);
extern void FastVecSub(void *, const void *, const void *);
extern void vec_scale_to_length(void *, const void *, float);
extern void FastVecCross(void *, const void *, const void *);
extern void FastVecScale(void *, const void *, float);
extern void transform_vector(void *, const void *, const void *);
extern void gfx_world_to_screen_unit(void *, float *, float *);
extern float FastCos(float);
extern float FastSin(float);
extern float math_ease_out_quad(float);
extern float FastAddRotations(float, float);
extern void draw_world_quad(void *, void *, int);
extern RenderVec g_camera_eye_state;
extern int g_shockwave_ring_bits_base __attribute__((sda));
extern int g_shockwave_ring_bits_mid_a __attribute__((sda));
extern int g_shockwave_ring_bits_mid_b __attribute__((sda));
extern int g_shockwave_ring_bits_mid_c __attribute__((sda));
extern int g_shockwave_ring_bits_high __attribute__((sda));
extern int g_shockwave_ring_texture_id __attribute__((sda));
extern unsigned int g_shockwave_ring_color __attribute__((sda));
extern float g_shockwave_ring_duration __attribute__((sda));
/* 48 quads of a flat ring of 98 vertices: per corner a vertex index and an
   index into the angle table, which holds an angle and its step. */
extern short g_shockwave_ring_faces[][4][2];
extern RenderVec g_shockwave_ring_vertices[];
extern float g_ring_angle_table[][2];

/* Draws the object's ring facing the camera (D_001B5340), scaled by its
   state's size, with each corner's UV taken from its screen position and
   pushed along a rotating angle; the push weakens as the size nears
   D_001B0954. Then advances every angle. */
void gfx_draw_shockwave_ring(Moby *object)
{
    WorldQuad packet;
    RenderVec matrix[4];
    Vec4 up;
    GfxDraw4Vars *pvars;
    int face, corner, angle_index, vertex_index;
    long long gs_bits;
    float *u_coord, *v_coord, *uv;
    float delta, scale, wave_u, wave_v;

    pvars = object->pvars;
    up.q = 0;
    up.f[2] = 1.0f;
    packet.tex0 = GetEffectTextureDescriptor(g_shockwave_ring_texture_id);
    packet.tex1 = 0xFF9000000260LL;
    gs_bits = (long long)g_shockwave_ring_bits_base;
    gs_bits |= (long long)g_shockwave_ring_bits_mid_a << 2;
    gs_bits |= (long long)g_shockwave_ring_bits_mid_b << 4;
    gs_bits |= (long long)g_shockwave_ring_bits_mid_c << 6;
    gs_bits |= (long long)g_shockwave_ring_bits_high << 32;
    packet.alpha = gs_bits;
    packet.clamp = 0;
    FastVecSub(matrix, &g_camera_eye_state, object->position);
    vec_scale_to_length(matrix, matrix, 1.0f);
    FastVecCross(&matrix[1], matrix, &up);
    vec_scale_to_length(&matrix[1], &matrix[1], 1.0f);
    FastVecCross(&matrix[2], &matrix[1], matrix);
    matrix[3].x = object->position[0];
    matrix[3].y = object->position[1];
    matrix[3].z = object->position[2];
    matrix[3].w = 1.0f;
    packet.colors[3] = g_shockwave_ring_color;
    packet.colors[2] = g_shockwave_ring_color;
    packet.colors[1] = g_shockwave_ring_color;
    packet.colors[0] = g_shockwave_ring_color;
    uv = packet.uv[0];
    for (face = 0; face < 48; face++) {
        v_coord = &packet.uv[0][1];
        u_coord = uv;
        for (corner = 0; corner < 4; corner++) {
            vertex_index = g_shockwave_ring_faces[face][corner][0];
            angle_index = g_shockwave_ring_faces[face][corner][1];
            FastVecScale((RenderVec *)packet.corners[corner], &g_shockwave_ring_vertices[vertex_index], pvars->unk_64 * 2.0f);
            transform_vector((RenderVec *)packet.corners[corner], (RenderVec *)packet.corners[corner], matrix);
            gfx_world_to_screen_unit((RenderVec *)packet.corners[corner], packet.uv[corner], &packet.uv[corner][1]);
            wave_u = FastCos(g_ring_angle_table[angle_index][0]);
            delta = wave_u * math_ease_out_quad((1.0f - pvars->unk_64 / g_shockwave_ring_duration) * 0.0125f);
            *u_coord += delta;
            wave_v = FastSin(g_ring_angle_table[angle_index][0]);
            scale = math_ease_out_quad((1.0f - pvars->unk_64 / g_shockwave_ring_duration) * 0.0125f);
            delta = -wave_v;
            delta *= scale;
            *v_coord += delta;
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
        g_ring_angle_table[face][0] = FastAddRotations(g_ring_angle_table[face][0], g_ring_angle_table[face][1]);
}

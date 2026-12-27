#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/math.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw3Vars {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} GfxDraw3Vars;

/* The 144-byte quad packet draw_world_quad draws: four vertices, their colours,
   their UVs and four GS words. */

extern CameraSystem g_camera;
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
extern Vec4 g_distortion_ring_vertices[];
extern float g_random_angle_pairs[][2];

/* Draws the object's ring facing the camera (g_camera_eye), scaled by its
   state's size, with each corner's UV taken from its screen position and
   pushed along a rotating angle; the push weakens as the size nears
   g_distortion_ring_duration. Then advances every angle. */
void gfx_draw_distortion_ring(Moby *moby)
{
    WorldQuad packet;
    Vec4 matrix[4];
    Vec4 up;
    GfxDraw3Vars *pvars;
    int face, corner, angle_index, vertex_index;
    long long gs_flags;
    float *u_coord, *v_coord, *first_u;
    float uv_shift, strength, wobble_cos, wobble_sin;

    pvars = moby->pvars;
    up.q = 0;
    up.f[2] = 1.0f;
    packet.tex0 = GetEffectTextureDescriptor(g_distortion_ring_texture_id);
    packet.tex1 = GS_TEX1_SMOOTH;
    gs_flags = (long long)g_distortion_ring_bits_base;
    gs_flags |= (long long)g_distortion_ring_bits_mid_a << 2;
    gs_flags |= (long long)g_distortion_ring_bits_mid_b << 4;
    gs_flags |= (long long)g_distortion_ring_bits_mid_c << 6;
    gs_flags |= (long long)g_distortion_ring_bits_high << 32;
    packet.alpha = gs_flags;
    packet.clamp = GS_CLAMP_REPEAT;
    FastVecSub(matrix, g_camera.pos, moby->position);
    vec_scale_to_length(matrix, matrix, 1.0f);
    FastVecCross(&matrix[1], matrix, &up);
    vec_scale_to_length(&matrix[1], &matrix[1], 1.0f);
    FastVecCross(&matrix[2], &matrix[1], matrix);
    matrix[3].f[0] = moby->position[0];
    matrix[3].f[1] = moby->position[1];
    matrix[3].f[2] = moby->position[2];
    matrix[3].f[3] = 1.0f;
    packet.colors[3] = g_distortion_ring_color;
    packet.colors[2] = g_distortion_ring_color;
    packet.colors[1] = g_distortion_ring_color;
    packet.colors[0] = g_distortion_ring_color;
    first_u = packet.uv[0];
    for (face = 0; face < 48; face++) {
        v_coord = &packet.uv[0][1];
        u_coord = first_u;
        for (corner = 0; corner < 4; corner++) {
            vertex_index = g_distortion_ring_faces[face][corner][0];
            angle_index = g_distortion_ring_faces[face][corner][1];
            FastVecScale((Vec4 *)packet.corners[corner], &g_distortion_ring_vertices[vertex_index], pvars->unk_24 * 2.0f);
            transform_vector((Vec4 *)packet.corners[corner], (Vec4 *)packet.corners[corner], matrix);
            gfx_world_to_screen_unit((Vec4 *)packet.corners[corner], packet.uv[corner], &packet.uv[corner][1]);
            wobble_cos = FastCos(g_random_angle_pairs[angle_index][0]);
            uv_shift = wobble_cos * math_ease_out_quad((1.0f - pvars->unk_24 / g_distortion_ring_duration) * 0.0125f);
            *u_coord += uv_shift;
            wobble_sin = FastSin(g_random_angle_pairs[angle_index][0]);
            strength = math_ease_out_quad((1.0f - pvars->unk_24 / g_distortion_ring_duration) * 0.0125f);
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

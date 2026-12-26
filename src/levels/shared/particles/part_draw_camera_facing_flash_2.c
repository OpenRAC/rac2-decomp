#include "structs/camera_view.h"
#include "names.h"
#include "structs/world_quad.h"
#include "vector_math.h"

#define FLASH_TEXTURE 44

extern unsigned long GetEffectTextureDescriptor(int texture);
extern void euler_to_matrix(void *matrix, void *angles);
extern void draw_world_quad(WorldQuad *quad, void *matrix, int);
extern CameraPosition g_camera_target_view;
extern void gfx_l00_init_default_block_2(WorldQuad *quad); /* gives a quad its default corners */

/* Draws a flash at a position, facing the camera and turned at random: three glows over each other, each half as big as
   the one before. They go from faint to white. */
void part_l00_draw_camera_facing_flash_2(void *unused, f32 *position)
{
    WorldQuad quad __attribute__((aligned(16)));
    f32 matrix[4][4] __attribute__((aligned(16)));
    f32 angles[4] __attribute__((aligned(16)));
    f32 to_camera[4] __attribute__((aligned(16)));
    u32 color;
    float size;

    gfx_l00_init_default_block_2(&quad);
    quad.tex0 = GetEffectTextureDescriptor(FLASH_TEXTURE);
    quad.tex1 = TEX1_SMOOTH;
    quad.alpha = ALPHA_ADDS;
    quad.clamp = 0;
    color = ((u32)math_random_int_range(48, 64) << 24) + 0x08183F;
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = color;
    angles[3] = 0;
    angles[2] = fast_arc_tan(g_camera_target_view.position[0] - position[0],
                                  g_camera_target_view.position[1] - position[1]);
    angles[1] = -fast_arc_tan(vec_distance_xy(position, g_camera_target_view.position),
                                   g_camera_target_view.position[2] - position[2]);
    angles[0] = math_random_angle();
    euler_to_matrix(matrix, angles);
    FastVecSub(to_camera, g_camera_target_view.position, position);
    vec_scale_to_length(to_camera, to_camera, 0.25f);
    matrix[3][0] = position[0] + to_camera[0];
    matrix[3][1] = position[1] + to_camera[1];
    matrix[3][2] = position[2] + to_camera[2];
    matrix[3][3] = 1;
    size = math_random_float_range(0.3f, 0.4f);
    FastVecScale(quad.corners[0], quad.corners[0], size);
    FastVecScale(quad.corners[1], quad.corners[1], size);
    FastVecScale(quad.corners[2], quad.corners[2], size);
    FastVecScale(quad.corners[3], quad.corners[3], size);
    draw_world_quad(&quad, matrix, 0);
    FastVecScale(quad.corners[0], quad.corners[0], 0.5f);
    FastVecScale(quad.corners[1], quad.corners[1], 0.5f);
    FastVecScale(quad.corners[2], quad.corners[2], 0.5f);
    FastVecScale(quad.corners[3], quad.corners[3], 0.5f);
    color = ((u32)math_random_int_range(64, 127) << 24) + 0x103080;
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = color;
    draw_world_quad(&quad, matrix, 0);
    FastVecScale(quad.corners[0], quad.corners[0], 0.5f);
    FastVecScale(quad.corners[1], quad.corners[1], 0.5f);
    FastVecScale(quad.corners[2], quad.corners[2], 0.5f);
    FastVecScale(quad.corners[3], quad.corners[3], 0.5f);
    color = ((u32)math_random_int_range(64, 127) << 24) + 0x7F7F7F;
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = color;
    draw_world_quad(&quad, matrix, 0);
}

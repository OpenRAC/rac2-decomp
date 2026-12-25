#include "structs/camera_view.h"
#include "structs/world_quad.h"
#include "vector_math.h"

#define GLOW_TEXTURE 44

extern CameraPosition g_scalar_transition_state[]; /* the camera's state in this level */
extern void gfx_init_quad_packet_state(void *quad, int texture, int adds, int); /* sets clamp, tex0, tex1 and alpha */
extern void euler_to_matrix(void *matrix, void *angles);
extern void draw_world_quad(void *quad, void *matrix, int);

/* Draws a flickering glow at a position, facing the camera, 0.25 units nearer to it and turned at random. It is three
   quads over each other, each half as big as the one before: a faint one, one in the colour, and a white one. */
void part_draw_glow_quad(float *position, int rgb)
{
    WorldQuad quad;
    float matrix[4][4];
    float rotation[4];
    float to_camera[4];
    u32 color, white;
    float scale;
    float delta_x, delta_y;

    quad.corners[0][2] = -2.0f;
    quad.corners[1][2] = 2.0f;
    quad.corners[2][2] = -2.0f;
    quad.corners[3][2] = 2.0f;
    quad.corners[0][1] = -2.0f;
    quad.corners[2][1] = 2.0f;
    quad.corners[1][1] = -2.0f;
    quad.corners[3][1] = 2.0f;
    quad.corners[0][3] = 1.0f;
    quad.corners[1][3] = 1.0f;
    quad.corners[2][3] = 1.0f;
    quad.corners[3][3] = 1.0f;
    quad.corners[0][0] = 0;
    quad.corners[1][0] = 0;
    quad.corners[2][0] = 0;
    quad.corners[3][0] = 0;
    gfx_init_quad_packet_state(&quad, GLOW_TEXTURE, 1, 128);

    /* The first quad has half the brightness of the colour. */
    color = (u32)math_random_int_range(48, 64) << 24;
    delta_x = g_scalar_transition_state[0].position[0] - position[0];
    delta_y = g_scalar_transition_state[0].position[1] - position[1];
    quad.uv[0][0] = 0;
    quad.uv[0][1] = 0;
    color |= (u32)(rgb >> 17) << 16;
    color |= (rgb >> 9) & 0xFF00;
    color |= (rgb >> 1) & 0xFF;
    quad.uv[1][1] = 1;
    quad.uv[2][0] = 1;
    quad.uv[3][0] = 1;
    quad.uv[3][1] = 1;
    quad.colors[3] = color;
    quad.colors[2] = color;
    quad.colors[1] = color;
    quad.colors[0] = color;
    quad.uv[1][0] = 0;
    quad.uv[2][1] = 0;

    rotation[3] = 0;
    rotation[2] = mat_fast_helper_a(delta_x, delta_y);
    rotation[1] = -mat_fast_helper_a(vec_distance_xy(position, g_scalar_transition_state[0].position),
                                     g_scalar_transition_state[0].position[2] - position[2]);
    rotation[0] = math_random_angle();
    euler_to_matrix(matrix, rotation);
    FastVecSub(to_camera, g_scalar_transition_state[0].position, position);
    vec_scale_to_length(to_camera, to_camera, 0.25f);
    matrix[3][0] = position[0] + to_camera[0];
    matrix[3][1] = position[1] + to_camera[1];
    matrix[3][2] = position[2] + to_camera[2];
    matrix[3][3] = 1.0f;
    scale = math_random_float_range(0.3f, 0.4f);
    FastVecScale(quad.corners[0], quad.corners[0], scale);
    FastVecScale(quad.corners[1], quad.corners[1], scale);
    FastVecScale(quad.corners[2], quad.corners[2], scale);
    FastVecScale(quad.corners[3], quad.corners[3], scale);
    draw_world_quad(&quad, matrix, 0);

    FastVecScale(quad.corners[0], quad.corners[0], 0.5f);
    FastVecScale(quad.corners[1], quad.corners[1], 0.5f);
    FastVecScale(quad.corners[2], quad.corners[2], 0.5f);
    FastVecScale(quad.corners[3], quad.corners[3], 0.5f);
    rgb += (u32)math_random_int_range(64, 127) << 24;
    color = rgb;
    quad.colors[3] = color;
    quad.colors[2] = color;
    quad.colors[1] = color;
    quad.colors[0] = color;
    draw_world_quad(&quad, matrix, 0);

    FastVecScale(quad.corners[0], quad.corners[0], 0.5f);
    FastVecScale(quad.corners[1], quad.corners[1], 0.5f);
    FastVecScale(quad.corners[2], quad.corners[2], 0.5f);
    FastVecScale(quad.corners[3], quad.corners[3], 0.5f);
    white = ((u32)math_random_int_range(64, 127) << 24) + 0x7F7F7F;
    quad.colors[3] = white;
    quad.colors[2] = white;
    quad.colors[1] = white;
    quad.colors[0] = white;
    draw_world_quad(&quad, matrix, 0);
}

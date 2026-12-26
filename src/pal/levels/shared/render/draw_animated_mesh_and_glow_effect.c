#include "common.h"
#include "structs/gs_packet.h"
#include "structs/vector.h"
#include "game/render.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "vector_math.h"
#include "structs/camera.h"
#include "structs/world_quad.h"

#include "structs/moby.h"
typedef struct { int index; float scale; int mode; } StateD2618;
extern int g_quad_init_arg __attribute__((sda));
extern int g_blend_mode_c __attribute__((sda));
extern int g_blend_mode_d __attribute__((sda));
extern int g_blend_mode_a __attribute__((sda));
extern int g_blend_mode_b __attribute__((sda));
extern float g_quad_scale __attribute__((sda));
extern float g_effect_slot_state __attribute__((sda));
extern int g_quad_l05_color __attribute__((sda));
extern CameraSystem g_camera_l05_state;
extern int g_emitter_group_timers[][4], g_emitter_group_alphas[][4], g_emitter_group_fade_rates[][4];
extern Vec4A g_emitter_group_positions[][4];
extern float g_emitter_vertex_speeds[][4][137];
extern float g_emitter_vertex_offsets[][4][137][4];
extern float g_glow_quad_offsets[][4];
extern short g_glow_quad_corner_indices[][4][3];
extern float g_glow_quad_vertices[][4];
extern float g_glow_l05_quad_uvs[][2];
extern float g_glow_effect_scales[] MACRO_ADDR;
extern float g_glow_effect_sizes[] MACRO_ADDR;
extern float g_glow_effect_angles_a[] MACRO_ADDR;
extern float g_glow_effect_angles_b[] MACRO_ADDR;
extern int g_glow_effect_alphas[] MACRO_ADDR;
extern int g_glow_effect_blends[] MACRO_ADDR;
extern int g_glow_effect_timers[] MACRO_ADDR;
extern char *g_spawned_effect_mobys[] MACRO_ADDR;
/* Selects the quad's texture and resets its GS tags. */
static inline void InitQuadD2618(WorldQuad *q, int texture)
{
    q->tex0 = GetEffectTextureDescriptor(texture);
    q->tex1 = 0xFF9000000260UL;
    q->clamp = GS_CLAMP_REPEAT;
}
/* One axis of the object's rotation. */
static inline float RotationAxisD2618(char *object, int axis)
{
    return ((float *)(object + 0xF0))[axis];
}
/* One axis of the object's position, which follows four words after the object's start. */
static inline float PositionAxisD2618(char *object, int axis)
{
    return ((float *)object)[4 + axis];
}
/* Turns rotation to face the camera from the object's position. */
static inline void FaceCameraD2618(float *rotation, Moby *object)
{
    float x, y;
    x = g_camera_l05_state.pos[0] - object->position[0];
    y = g_camera_l05_state.pos[1] - PositionAxisD2618(object, 1);
    rotation[0] = RotationAxisD2618(object, 0);
    rotation[1] = RotationAxisD2618(object, 1);
    rotation[2] = RotationAxisD2618(object, 2);
    rotation[3] = 0;
    rotation[2] = fast_arc_tan(x, y);
    x = vec_distance_xy(object->position, g_camera_l05_state.pos);
    rotation[1] = -fast_arc_tan(x, g_camera_l05_state.pos[2] - PositionAxisD2618(object, 2));
}

/* Faces the camera, then draws four layers of a 128-quad mesh, a growing flash quad and, in mode 0,
   two spinning glow quads. Once fast_dec_word_timer reports on g_glow_effect_timers and the alpha at
   g_glow_effect_blends falls below zero, calls DeleteMoby and returns; otherwise calls VU1_addGSregister. */
void DrawAnimatedMeshAndGlowEffect_pal(Moby *object)
{
    WorldQuad quad;
    float matrix[16];
    float rotation[4];
    float temporary[4];
    float scratch[4];
    StateD2618 *state = object->pvars;
    int vertex;
    int corner;
    int inactive;
    InitQuadD2618(&quad, g_quad_init_arg);
    VU1_addGSregister(GS_REG_TEST, GS_TEST_NO_ALPHA(0) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
    FaceCameraD2618(rotation, object);
    {
        /* Declared after the setup: its pseudo number orders the spill slots of gcse's temporaries. */
        int group;
        for (group = 0; group < 4; group++) {
            inactive = 0;
            if (fast_dec_word_timer(&g_emitter_group_timers[state->index][group]) ||
                !g_emitter_group_timers[state->index][group]) {
                inactive = 1;
                g_emitter_group_timers[state->index][group] = 0;
            }
            euler_to_matrix(matrix, rotation);
            matrix[12 + 0] = g_emitter_group_positions[state->index][group].x;
            matrix[12 + 1] = g_emitter_group_positions[state->index][group].y;
            matrix[12 + 2] = g_emitter_group_positions[state->index][group].z;
            matrix[12 + 3] = 1.0f;
            quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = g_quad_l05_color;
            {
                unsigned long blend = (unsigned long)g_blend_mode_a;
                blend |= (unsigned long)g_blend_mode_b << 2;
                blend |= (unsigned long)g_blend_mode_c << 4;
                blend |= (unsigned long)g_blend_mode_d << 6;
                blend |= ((unsigned long)g_emitter_group_alphas[state->index][group] << 32);
                quad.alpha = blend;
            }
            if (inactive == 1) {
                g_emitter_group_alphas[state->index][group] -= g_emitter_group_fade_rates[state->index][group];
                if (g_emitter_group_alphas[state->index][group] < 0)
                    g_emitter_group_alphas[state->index][group] = 0;
            }
            if (inactive == 0) {
                for (vertex = 0; vertex < 137; vertex++) {
                    if (vertex % 5 == 0 && vertex > 5) {
                        FastVecScale(temporary, g_glow_quad_offsets[vertex], g_emitter_vertex_speeds[state->index][group][vertex]);
                        add_vectors(scratch, g_emitter_vertex_offsets[state->index][group][vertex], temporary);
                    }
                }
            } else {
                for (vertex = 0; vertex < 137; vertex++) {
                    if (vertex % 5 == 0 && vertex > 5) {
                        FastVecScale(temporary, g_glow_quad_offsets[vertex], g_emitter_vertex_speeds[state->index][group][vertex] * 0.25f);
                        add_vectors(scratch, g_emitter_vertex_offsets[state->index][group][vertex], temporary);
                    }
                }
            }
            for (vertex = 0; vertex < 128; vertex++) {
                for (corner = 0; corner < 4; corner++) {
                    int vertex_index = g_glow_quad_corner_indices[vertex][corner][0];
                    int uv_index = g_glow_quad_corner_indices[vertex][corner][1];
                    FastVecAdd(temporary, g_glow_quad_vertices[vertex_index], g_emitter_vertex_offsets[state->index][group][vertex_index]);
                    FastVecScale(quad.corners[corner], temporary, g_quad_scale * state->scale);
                    quad.uv[corner][0] = g_glow_l05_quad_uvs[uv_index][0];
                    quad.uv[corner][1] = g_glow_l05_quad_uvs[uv_index][1];
                    g_glow_l05_quad_uvs[uv_index][0] += 0.0001f;
                    if (g_glow_l05_quad_uvs[uv_index][0] > 8.0f)
                        g_glow_l05_quad_uvs[uv_index][0] -= 8.0f;
                }
                if (fast_vec_dist(object->position, g_camera_l05_state.pos) > 10.0f)
                    draw_world_quad(&quad, matrix, 0);
            }
        }
    }
    InitQuadD2618(&quad, 0x43);
    {
        unsigned long blend = (unsigned long)g_blend_mode_a;
        blend |= (unsigned long)g_blend_mode_b << 2;
        blend |= (unsigned long)g_blend_mode_c << 4;
        blend |= (unsigned long)g_blend_mode_d << 6;
        blend |= ((unsigned long)g_glow_effect_alphas[state->index] << 32);
        quad.alpha = blend;
    }
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = 0x7F204080;
    quad.uv[0][0] = 0; quad.uv[0][1] = 0; quad.uv[1][0] = 1; quad.uv[1][1] = 0;
    quad.uv[2][0] = 0; quad.uv[2][1] = 1; quad.uv[3][0] = 1; quad.uv[3][1] = 1;
    quad.corners[0][2] = -2; quad.corners[1][2] = 2; quad.corners[2][2] = -2; quad.corners[3][2] = 2;
    quad.corners[0][1] = -2; quad.corners[1][1] = -2; quad.corners[2][1] = 2; quad.corners[3][1] = 2;
    quad.corners[0][0] = 0; quad.corners[1][0] = 0; quad.corners[2][0] = 0; quad.corners[3][0] = 0;
    euler_to_matrix(matrix, rotation);
    FastVecScale(quad.corners[0], quad.corners[0], g_glow_effect_scales[state->index] * state->scale);
    FastVecScale(quad.corners[1], quad.corners[1], g_glow_effect_scales[state->index] * state->scale);
    FastVecScale(quad.corners[2], quad.corners[2], g_glow_effect_scales[state->index] * state->scale);
    FastVecScale(quad.corners[3], quad.corners[3], g_glow_effect_scales[state->index] * state->scale);
    matrix[12 + 0] = object->position[0];
    matrix[12 + 1] = object->position[1];
    matrix[12 + 2] = object->position[2];
    matrix[12 + 3] = 1;
    draw_world_quad(&quad, matrix, 0);
    g_glow_effect_scales[state->index] += 0.4f;
    g_glow_effect_alphas[state->index] -= 5;
    if (g_glow_effect_alphas[state->index] < 0) g_glow_effect_alphas[state->index] = 0;
    if (state->mode == 0) {
        float *angle_a, *size, *angle_b;
        int color = 0x7F8080FF;
        quad.tex0 = GetEffectTextureDescriptor(0x44);
        angle_a = g_glow_effect_angles_a;
        size = g_glow_effect_sizes;
        angle_b = g_glow_effect_angles_b;
        quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = color;
        {
            unsigned long blend = (unsigned long)g_blend_mode_a;
            blend |= (unsigned long)g_blend_mode_b << 2;
            blend |= (unsigned long)g_blend_mode_c << 4;
            blend |= (unsigned long)g_blend_mode_d << 6;
            blend |= ((unsigned long)g_glow_effect_blends[state->index] << 32);
            quad.alpha = blend;
        }
        quad.uv[0][0] = 0; quad.uv[0][1] = 0; quad.uv[1][0] = 1; quad.uv[1][1] = 0;
        quad.uv[2][0] = 0; quad.uv[2][1] = 1; quad.uv[3][0] = 1; quad.uv[3][1] = 1;
        quad.corners[0][2] = -2; quad.corners[1][2] = 2; quad.corners[2][2] = -2; quad.corners[3][2] = 2;
        quad.corners[0][1] = -2; quad.corners[1][1] = -2; quad.corners[2][1] = 2; quad.corners[3][1] = 2;
        quad.corners[0][0] = 0; quad.corners[1][0] = 0; quad.corners[2][0] = 0; quad.corners[3][0] = 0;
        rotation[0] = angle_a[state->index];
        euler_to_matrix(matrix, rotation);
        FastVecScale(quad.corners[0], quad.corners[0], size[state->index] * state->scale);
        FastVecScale(quad.corners[1], quad.corners[1], size[state->index] * state->scale);
        FastVecScale(quad.corners[2], quad.corners[2], size[state->index] * state->scale);
        FastVecScale(quad.corners[3], quad.corners[3], size[state->index] * state->scale);
        matrix[12 + 2] = FastSin(-rotation[1]);
        matrix[12 + 0] = FastCos(-rotation[2]) * (1.0f - math_fabs(matrix[12 + 2]));
        matrix[12 + 1] = -FastSin(-rotation[2]) * (1.0f - math_fabs(matrix[12 + 2]));
        matrix[12 + 2] *= state->scale;
        matrix[12 + 0] *= state->scale;
        matrix[12 + 1] *= state->scale;
        matrix[12 + 2] += object->position[2];
        matrix[12 + 0] += object->position[0];
        matrix[12 + 1] += object->position[1];
        matrix[12 + 3] = 1;
        draw_world_quad(&quad, matrix, 0);
        quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = color;
        quad.uv[0][0] = 0; quad.uv[0][1] = 0; quad.uv[1][0] = 1; quad.uv[1][1] = 0;
        quad.uv[2][0] = 0; quad.uv[2][1] = 1; quad.uv[3][0] = 1; quad.uv[3][1] = 1;
        quad.corners[0][2] = -2; quad.corners[1][2] = 2; quad.corners[2][2] = -2; quad.corners[3][2] = 2;
        quad.corners[0][1] = -2; quad.corners[1][1] = -2; quad.corners[2][1] = 2; quad.corners[3][1] = 2;
        quad.corners[0][0] = 0; quad.corners[1][0] = 0; quad.corners[2][0] = 0; quad.corners[3][0] = 0;
        rotation[0] = angle_b[state->index];
        euler_to_matrix(matrix, rotation);
        FastVecScale(quad.corners[0], quad.corners[0], size[state->index] * state->scale);
        FastVecScale(quad.corners[1], quad.corners[1], size[state->index] * state->scale);
        FastVecScale(quad.corners[2], quad.corners[2], size[state->index] * state->scale);
        FastVecScale(quad.corners[3], quad.corners[3], size[state->index] * state->scale);
        matrix[12 + 2] = FastSin(-rotation[1]);
        matrix[12 + 0] = FastCos(-rotation[2]) * (1.0f - math_fabs(matrix[12 + 2]));
        matrix[12 + 1] = -FastSin(-rotation[2]) * (1.0f - math_fabs(matrix[12 + 2]));
        matrix[12 + 2] *= state->scale * 2;
        matrix[12 + 0] *= state->scale * 2;
        matrix[12 + 1] *= state->scale * 2;
        matrix[12 + 2] += object->position[2];
        matrix[12 + 0] += object->position[0];
        matrix[12 + 1] += object->position[1];
        matrix[12 + 3] = 1;
        draw_world_quad(&quad, matrix, 0);
        angle_a[state->index] = FastAddRotations(angle_a[state->index], 0.055850547f);
        angle_b[state->index] = fast_subtract_rotations(angle_b[state->index], 0.055850547f);
        size[state->index] += 0.02f;
    }
    if (fast_dec_word_timer(g_glow_effect_timers + state->index)) {
        g_glow_effect_blends[state->index] -= 2;
        if (g_glow_effect_blends[state->index] < 0) {
            g_glow_effect_blends[state->index] = 0;
            g_spawned_effect_mobys[state->index] = 0;
            g_effect_slot_state -= 1.0f;
            DeleteMoby(object);
            return;
        }
    }
    VU1_addGSregister(GS_REG_TEST, GS_TEST_ALPHA(96) | GS_FAIL_COLOUR | GS_DEPTH_CLOSER);
}

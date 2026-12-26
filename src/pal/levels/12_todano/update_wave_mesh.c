#include "names.h"
/* func_PAL_L12_00425F20, the PAL copy of func_L12_00420B78: the same C, where wrap data[5] (({e}) * 8.0f); lit 8.0f becomes 9.6f. */
#include "common.h"
#include "pvars/wave_mesh.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern float g_quad_random_min __attribute__((sda));
extern float g_quad_random_max __attribute__((sda));
extern int g_water_wave_state_id;
extern float g_water_wave_position[4] __attribute__((aligned(16), sda));
extern int g_frame_l12_counter[] __attribute__((sda));

/* 294 vertices, in strips of 21. */
extern float g_barrier_vertex_table[][4];
typedef struct {
    short vertex;
    short uv;
    short pad;
} L12Corner;

/* 223 quads. */
extern L12Corner g_barrier_corner_table[][4];

/* The 144-byte packet func_00281DE8 starts and func_00280B90 submits. */
extern int coll_point_inside_region(void *point, int index);
extern void gfx_add_draw_callback_first(void (*callback)(u8 *), void *object);
extern void gfx_add_draw_callback_third(void (*callback)(u8 *), void *object);
extern float FastSin(float angle);
extern float math_random_float_range(float low, float high);
extern float vec_distance_xy(void *a, void *b);

void DrawScrollingTwoPassQuadMesh(u8 *object);

/* Makes the mesh ripple in waves while the hero is close enough to see it (PAL: 50 Hz timings). */
void UpdateWaveMesh_pal(Moby *object)
{
    WaveMeshVars *data = object->pvars;
    int i;
    float angle;
    float wave0, wave1, wave2, wave3, wave4, wave5, wave6, wave7;

    switch (object->state) {
    case 0:
        data->phase_a = 0.0f;
        data->phase_b = 0.25f;
        data->phase_c = 0.5f;
        data->phase_d = 0.75f;
        data->scale_a = 1.0f;
        data->scale_b = 1.25f;
        data->scale_c = 1.5f;
        data->scale_d = 1.75f;
        object->state = 1;
        object->update_dist = 255;
        if (g_barrier_vertex_table[0][0] > 1000.0f) {
            for (i = 0; i < 294; i++) {
                g_barrier_vertex_table[i][0] *= 0.01f;
                g_barrier_vertex_table[i][1] *= 0.01f;
                g_barrier_vertex_table[i][2] *= 0.01f;
            }
        }
        break;
    case 1:
        if (coll_point_inside_region(&g_hero.motion, data->cuboid))
            return;
        gfx_add_draw_callback_first(DrawScrollingTwoPassQuadMesh, object);
        g_water_wave_state_id = 1;
        qcopy(g_water_wave_position, g_hero.motion.pos);
        g_water_wave_position[3] = 48.0f;
        g_hero.dive_lockout = 5;
        angle = (float)(g_frame_l12_counter[0] % 360) * 0.017444444820284843f - 3.140000104904175f;
        g_water_wave_position[2] = FastSin(angle) * 0.25f + 59.5f;
        data->offset += ((data->step) * 1.2f);
        if (data->offset >= 8.0f)
            data->offset -= 8.0f;
        wave0 = FastSin(data->phase_a * 3.141590118408203f) * 0.001f;
        wave1 = FastSin(data->phase_b * 3.141590118408203f) * 0.001f;
        wave2 = FastSin(data->phase_c * 3.141590118408203f) * 0.001f;
        wave3 = FastSin(data->phase_d * 3.141590118408203f) * 0.001f;
        wave4 = FastSin(data->phase_a * 3.141590118408203f) * 0.001f;
        wave5 = FastSin(data->phase_b * 3.141590118408203f) * 0.001f;
        wave6 = FastSin(data->phase_c * 3.141590118408203f) * 0.001f;
        wave7 = FastSin(data->phase_d * 3.141590118408203f) * 0.001f;
        for (i = 0; i < 21; i++) {
            float *vertex = g_barrier_vertex_table[i];

            vertex[2] += wave0;
        }
        for (i = 21; i < 42; i++) {
            float *vertex = g_barrier_vertex_table[i];

            vertex[2] += wave1;
        }
        for (i = 42; i < 63; i++) {
            float *vertex = g_barrier_vertex_table[i];

            vertex[2] += wave2;
        }
        for (i = 63; i < 84; i++) {
            float *vertex = g_barrier_vertex_table[i];

            vertex[2] += wave3;
        }
        for (i = 84; i < 105; i++) {
            float *vertex = g_barrier_vertex_table[i];

            vertex[2] += wave4;
        }
        for (i = 105; i < 126; i++) {
            float *vertex = g_barrier_vertex_table[i];

            vertex[2] += wave5;
        }
        for (i = 126; i < 147; i++) {
            float *vertex = g_barrier_vertex_table[i];

            vertex[2] += wave6;
        }
        for (i = 147; i < 168; i++) {
            float *vertex = g_barrier_vertex_table[i];

            vertex[2] += wave7;
        }
        data->phase_a += 0.01f;
        data->phase_b += 0.01f;
        data->phase_c += 0.01f;
        data->phase_d += 0.01f;
        data->scale_a += 0.01f;
        data->scale_b += 0.01f;
        data->scale_c += 0.01f;
        data->scale_d += 0.01f;
        if (data->phase_a > 2.0f) data->phase_a = 0;
        if (data->phase_b > 2.0f) data->phase_b = 0;
        if (data->phase_c > 2.0f) data->phase_c = 0;
        if (data->phase_d > 2.0f) data->phase_d = 0;
        data->step = math_random_float_range(g_quad_random_min, g_quad_random_max);
        break;
    case 2:
        if (vec_distance_xy(object->position, g_hero.motion.pos) < 64.0f)
            gfx_add_draw_callback_third(DrawScrollingTwoPassQuadMesh, object);
        break;
    }
}

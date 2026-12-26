#include "names.h"
/*
 * func_L01_003801B8: draw callback of the light-beam moby (RAC1's draw_vendor_effects,
 * func_L00_002A62D0). Draws four scrolling-UV quads of the beam from the corner tables, then
 * a glow quad that grows and fades with D_L01_001AEF24.
 *
 * t0's zero value is written as its initializer: a union initializer expands to a CLOBBER of t0
 * before the zero store. The CLOBBER emits nothing, but sched1 counts it as a memory reference,
 * so the c[3] copy is the first store with more than 32 refs pending and flushes the pending
 * lists (haifa-sched.c sched_analyze_1). That keeps the second camera read below the copies,
 * as retail has it.
 */
#include "common.h"

typedef struct {
    float v[4][4];
    int col[4];
    float uv[4][2];
} BeamQuad;
typedef unsigned int BeamQword __attribute__((mode(TI), aligned(16)));
typedef float BeamVec[4] __attribute__((aligned(16)));
typedef union { BeamVec f; BeamQword q; } BeamGlowCorner;

extern char g_camera_l01_state[];
extern float g_scroll_phase __attribute__((sda));
extern float g_glow_phase __attribute__((sda));
extern int g_quad_vertex_index_a[][4] SDATA(D_L01_001AEEE0);
extern int g_quad_vertex_index_b[][4] __attribute__((sda));
extern int g_quad_vertex_index_c[][4] __attribute__((sda));
extern int g_quad_vertex_index_d[][4] __attribute__((sda));
extern float g_beam_corner_vertices[][4];
extern float g_beam_l01_uv_table[][2];
extern int g_beam_color_table[];

extern void euler_rotation_basis(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern long GetEffectTextureDescriptor(int);
extern void draw_world_quad(void *, int, int);

/* Draw callback of the light-beam moby: draws four quads of the beam with scrolling texture
   coordinates, then a glow quad that grows and fades with a repeating phase. */
void DrawVendorEffects(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    BeamQuad beam_quad;
    long prim_tag[4];
    float corner_points[4][4];
    float euler[4];
    float mtx[3][4];
    char *cam_block, *cam_block_again;
    float scroll;
    int k, vertex0, vertex1, vertex2, vertex3, glow_color;
    float *q0, *q1, *q2, *q3;

    cam_block = g_camera_l01_state;
    euler[2] = *(float *)(cam_block + 0x158);
    euler[0] = 0.0f;
    euler[1] = 0.0f;
    euler_rotation_basis(mtx, euler);

    g_scroll_phase = g_scroll_phase + 0.01f;
    if (1.0f < g_scroll_phase) {
        g_scroll_phase = g_scroll_phase - 1.0f;
    }

    prim_tag[2] = 1;
    prim_tag[3] = 0x4000000044L;
    prim_tag[0] = 0;
    prim_tag[1] = GetEffectTextureDescriptor(0x18);

    q0 = corner_points[0];
    q1 = corner_points[1];
    q2 = corner_points[2];
    q3 = corner_points[3];
    for (k = 0; k < 4; k++) {
        matrix_mul_vec3(q0, g_beam_corner_vertices[g_quad_vertex_index_a[k][0]], mtx);
        matrix_mul_vec3(q1, g_beam_corner_vertices[g_quad_vertex_index_b[k][0]], mtx);
        matrix_mul_vec3(q2, g_beam_corner_vertices[g_quad_vertex_index_c[k][0]], mtx);
        matrix_mul_vec3(q3, g_beam_corner_vertices[g_quad_vertex_index_d[k][0]], mtx);

        beam_quad.v[0][0] = *(float *)(moby + 0x10) + corner_points[0][0] * *(float *)(pvars + 0x90);
        beam_quad.v[0][1] = *(float *)(moby + 0x14) + corner_points[0][1] * *(float *)(pvars + 0x90);
        beam_quad.v[0][2] = *(float *)(moby + 0x18) + corner_points[0][2] - 1.0f;
        beam_quad.v[1][0] = *(float *)(moby + 0x10) + corner_points[1][0] * *(float *)(pvars + 0x90);
        beam_quad.v[1][1] = *(float *)(moby + 0x14) + corner_points[1][1] * *(float *)(pvars + 0x90);
        beam_quad.v[1][2] = *(float *)(moby + 0x18) + corner_points[1][2] - 1.0f;
        beam_quad.v[2][0] = *(float *)(moby + 0x10) + corner_points[2][0] * *(float *)(pvars + 0x90);
        beam_quad.v[2][1] = *(float *)(moby + 0x14) + corner_points[2][1] * *(float *)(pvars + 0x90);
        beam_quad.v[2][2] = *(float *)(moby + 0x18) + corner_points[2][2] - 1.0f;
        beam_quad.v[3][0] = *(float *)(moby + 0x10) + corner_points[3][0] * *(float *)(pvars + 0x90);
        beam_quad.v[3][1] = *(float *)(moby + 0x14) + corner_points[3][1] * *(float *)(pvars + 0x90);
        beam_quad.v[3][2] = *(float *)(moby + 0x18) + corner_points[3][2] - 1.0f;

        vertex0 = g_quad_vertex_index_a[k][0];
        vertex1 = g_quad_vertex_index_b[k][0];
        vertex2 = g_quad_vertex_index_c[k][0];
        vertex3 = g_quad_vertex_index_d[k][0];
        scroll = g_scroll_phase;
        {
            u32 o = vertex0 * 4;

            if (*(int *)(pvars + 0x94) == 2)
                o += 36;
            beam_quad.col[0] = *(int *)((char *)g_beam_color_table + o);
        }
        {
            u32 o = vertex1 * 4;

            if (*(int *)(pvars + 0x94) == 2)
                o += 36;
            beam_quad.col[1] = *(int *)((char *)g_beam_color_table + o);
        }
        {
            u32 o = vertex2 * 4;

            if (*(int *)(pvars + 0x94) == 2)
                o += 36;
            beam_quad.col[2] = *(int *)((char *)g_beam_color_table + o);
        }
        {
            u32 o = vertex3 * 4;

            if (*(int *)(pvars + 0x94) == 2)
                o += 36;
            beam_quad.col[3] = *(int *)((char *)g_beam_color_table + o);
        }
        beam_quad.uv[0][0] = g_beam_l01_uv_table[vertex0][0];
        beam_quad.uv[0][1] = g_beam_l01_uv_table[vertex0][1] + scroll;
        beam_quad.uv[1][0] = g_beam_l01_uv_table[vertex1][0];
        beam_quad.uv[1][1] = g_beam_l01_uv_table[vertex1][1] + scroll;
        beam_quad.uv[2][0] = g_beam_l01_uv_table[vertex2][0];
        beam_quad.uv[2][1] = g_beam_l01_uv_table[vertex2][1] + scroll;
        beam_quad.uv[3][0] = g_beam_l01_uv_table[vertex3][0];
        beam_quad.uv[3][1] = g_beam_l01_uv_table[vertex3][1] + scroll;
        draw_world_quad(&beam_quad, 0, 1);
    }

    prim_tag[1] = GetEffectTextureDescriptor(0x1B);

    g_glow_phase = g_glow_phase + 0.01f;
    if (1.0f < g_glow_phase) {
        g_glow_phase = 0.0f;
    }

    {
        float phase = g_glow_phase;
        float negative_phase = -phase;
        float positive_phase = phase;
        float high_z = phase * 1.4f + 1.1f;
        float low_z = high_z - 0.2f;
        BeamGlowCorner glow_corners[4], t0 = { .q = 0 }, t1, t2, t3;
        float rz;

        t0.f[0] = negative_phase * (*(float *)(pvars + 0x90) * 1.2f);
        t0.f[1] = negative_phase * (*(float *)(pvars + 0x90) * 1.2f);
        t0.f[2] = high_z;
        t1.q = 0;
        t1.f[0] = positive_phase * (*(float *)(pvars + 0x90) * 1.2f);
        t1.f[1] = negative_phase * (*(float *)(pvars + 0x90) * 1.2f);
        t1.f[2] = low_z;
        t2.q = 0;
        t2.f[0] = negative_phase * (*(float *)(pvars + 0x90) * 1.2f);
        t2.f[1] = positive_phase * (*(float *)(pvars + 0x90) * 1.2f);
        t2.f[2] = high_z;
        t3.q = 0;
        t3.f[0] = positive_phase * (*(float *)(pvars + 0x90) * 1.2f);
        t3.f[1] = positive_phase * (*(float *)(pvars + 0x90) * 1.2f);
        t3.f[2] = low_z;
        glow_corners[0].q = t0.q;
        glow_corners[1].q = t1.q;
        glow_corners[2].q = t2.q;
        glow_corners[3].q = t3.q;

        cam_block_again = g_camera_l01_state;
        rz = *(float *)(cam_block_again + 0x158);
        euler[0] = 0.0f;
        euler[2] = rz;
        euler[1] = 0.0f;
        euler_rotation_basis(mtx, euler);
        matrix_mul_vec3(q0, &glow_corners[0], mtx);
        matrix_mul_vec3(q1, &glow_corners[1], mtx);
        matrix_mul_vec3(q2, &glow_corners[2], mtx);
        matrix_mul_vec3(q3, &glow_corners[3], mtx);
    }

    glow_color = ((int)((1.0f - g_glow_phase) * 128.0f) << 24) | 0x808080;
    beam_quad.v[0][0] = *(float *)(moby + 0x10) + corner_points[0][0];
    beam_quad.v[0][1] = *(float *)(moby + 0x14) + corner_points[0][1];
    beam_quad.v[0][2] = *(float *)(moby + 0x18) + corner_points[0][2] - 1.0f;
    beam_quad.v[1][0] = *(float *)(moby + 0x10) + corner_points[1][0];
    beam_quad.v[1][1] = *(float *)(moby + 0x14) + corner_points[1][1];
    beam_quad.v[1][2] = *(float *)(moby + 0x18) + corner_points[1][2] - 1.0f;
    beam_quad.v[2][0] = *(float *)(moby + 0x10) + corner_points[2][0];
    beam_quad.v[2][1] = *(float *)(moby + 0x14) + corner_points[2][1];
    beam_quad.v[2][2] = *(float *)(moby + 0x18) + corner_points[2][2] - 1.0f;
    beam_quad.v[3][0] = *(float *)(moby + 0x10) + corner_points[3][0];
    beam_quad.v[3][1] = *(float *)(moby + 0x14) + corner_points[3][1];
    beam_quad.v[3][2] = *(float *)(moby + 0x18) + corner_points[3][2] - 1.0f;
    beam_quad.col[0] = glow_color;
    beam_quad.col[1] = glow_color;
    beam_quad.col[2] = glow_color;
    beam_quad.col[3] = glow_color;
    beam_quad.uv[0][0] = 0.0f;
    beam_quad.uv[0][1] = 0.0f;
    beam_quad.uv[1][0] = 1.0f;
    beam_quad.uv[1][1] = 0.0f;
    beam_quad.uv[2][0] = 0.0f;
    beam_quad.uv[2][1] = 1.0f;
    beam_quad.uv[3][0] = 1.0f;
    beam_quad.uv[3][1] = 1.0f;
    draw_world_quad(&beam_quad, 0, 1);
}

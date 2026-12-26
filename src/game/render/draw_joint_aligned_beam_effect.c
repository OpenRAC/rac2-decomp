#include "common.h"
#include "structs/moby.h"
/* Adapted from RAC1 visibomb_and_pyrocitor.c (OpenRAC, GPL-3.0). */
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) BeamVec;
typedef int Quadword __attribute__((mode(TI)));
typedef struct { float pos[4][4]; unsigned int col[4]; float uv[4][2]; unsigned long tag[4]; } Quad;
typedef struct { int a, b; } Ids;
typedef struct { float x, y, z; } P3;
typedef struct { float u, v; } UV;
typedef struct Child { char pad0[0xAA]; short cls; } Child;
typedef struct Data { int f0; int f4; Child *child; char padC[0x14]; float f20; char pad24[8]; float f2C; } Data;

extern Child *g_beam_child NOT_SDA;
extern Ids g_beam_ids_a NOT_SDA;
extern Ids g_beam_ids_b NOT_SDA;
extern float g_beam_quad_offsets_a[][4] SDATA(D_001AECF0);
extern UV g_beam_quad_uvs[] SDATA(D_001AED70);
/* Retail constructs the V-component address absolutely, the U base through GP. */
extern UV beam_uv_absolute[] __asm__("D_001AED70") MACRO_ADDR;
extern float g_beam_quad_offsets_b[][4] SDATA(D_001AED30);
extern float g_camera_eye_state[];
extern UV g_beam_uvs[];
extern float g_beam_vectors[][4];
extern P3 g_beam_glint_points[];
extern int g_beam_colors[];
extern char g_hero_state[];
extern void moby_transform_point_list(void *, int, void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern void set_identity_matrix(void *);
extern void multiply_matrix(void *, void *, void *);
extern long GetEffectTextureDescriptor(int);
extern void FastVecScale(void *, void *, float);
extern float math_random_float_range(float, float);
extern void draw_world_quad(void *, void *, int);
extern void FastVecAdd(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern void VU1_addGSregister(int, long);
extern void font_queue_vu_state(void);
extern void part_draw_glint_effect(int, void *, void *, void *, int);

/* Aligns the moby with two joints of the source moby (classes 608 or 2412 only) and draws two
   layers of glow quads, a camera-facing glow near its end and a ribbon of 196 points whose
   texture scrolls each frame. */
void draw_joint_aligned_beam_effect(Moby *moby) {
    Quad quad;
    BeamVec basis[4];
    BeamVec joint_points[2];
    Ids ids;
    BeamVec up;
    BeamVec world_matrix[4];
    BeamVec offset_matrix[4];
    BeamVec glow_forward;
    BeamVec glow_side;
    BeamVec glow_up;
    BeamVec glow_position;
    BeamVec point;
    Child *source = g_beam_child;
    Data *vars = (Data *)moby->pvars;
    int i;
    int j;

    if (source == 0 || (source->cls != 0x260 /* moby class 608 */ && source->cls != 0x96C /* moby class 2412 */)) {
        return;
    }
    quad.tag[2] = 0xFF9000000260;
    quad.tag[3] = 0x8000000048;
    quad.tag[0] = 0;
    if (vars->f4 != 0) {
        ids = g_beam_ids_a;
        moby_transform_point_list(source, 2, &ids, joint_points);
    } else {
        ids = g_beam_ids_b;
        moby_transform_point_list(source, 2, &ids, joint_points);
    }
    *(Quadword *)&up = 0;
    up.y = 1.0f;
    FastVecSub(&basis[2], &joint_points[0], &joint_points[1]);
    vec_scale_to_length(&basis[2], &basis[2], 1.0f);
    basis[2].w = 0.0f;
    FastVecCross(&basis[0], &up, &basis[2]);
    vec_scale_to_length(&basis[0], &basis[0], 1.0f);
    basis[0].w = 0.0f;
    FastVecCross(&basis[1], &basis[2], &basis[0]);
    basis[1].w = 0.0f;
    qcopy(&basis[3], &joint_points[1]);
    basis[3].w = 1.0f;
    qcopy(moby->rot_rows, &basis[0]);
    qcopy(moby->rot_rows[1], &basis[1]);
    qcopy(moby->rot_rows[2], &basis[2]);
    qcopy(moby->position, &basis[3]);
    set_identity_matrix(offset_matrix);
    offset_matrix[3].w = 1.0f;
    offset_matrix[3].z = -0.075f;
    offset_matrix[3].x = 0.0f;
    offset_matrix[3].y = 0.0f;
    multiply_matrix(world_matrix, basis, offset_matrix);
    quad.tag[1] = GetEffectTextureDescriptor(0xC);
    for (i = 0; i < 4; i++) {
        quad.col[i] = 0x80808080;
        if (i == 0 || i == 2) {
            FastVecScale(quad.pos[i], g_beam_quad_offsets_a[i], vars->f2C);
        } else {
            float *corner = quad.pos[i];
            FastVecScale(corner, g_beam_quad_offsets_a[i], vars->f2C);
            corner[2] -= math_random_float_range(0.0f, 0.1f);
        }
        quad.uv[i][0] = g_beam_quad_uvs[i].u;
        quad.uv[i][1] = beam_uv_absolute[i].v;
    }
    draw_world_quad(&quad, world_matrix, 0);
    for (i = 0; i < 4; i++) {
        if (i == 0 || i == 2) {
            FastVecScale(quad.pos[i], g_beam_quad_offsets_b[i], vars->f2C);
        } else {
            float *corner = quad.pos[i];
            FastVecScale(corner, g_beam_quad_offsets_b[i], vars->f2C);
            corner[2] -= math_random_float_range(0.0f, 0.1f);
        }
    }
    draw_world_quad(&quad, world_matrix, 0);
    quad.tag[1] = GetEffectTextureDescriptor(0xB);
    /* The next four vectors are consecutive and serve as one transform matrix for the glow. */
    FastVecScale(&glow_position, &basis[2], -0.13f);
    FastVecAdd(&glow_position, &glow_position, &basis[3]);
    FastVecSub(&glow_forward, g_camera_eye_state, &glow_position);
    vec_scale_to_length(&glow_forward, &glow_forward, 1.0f);
    FastVecCross(&glow_side, &glow_forward, g_hero_state + 0x2C0);
    vec_scale_to_length(&glow_side, &glow_side, -1.0f);
    FastVecCross(&glow_up, &glow_side, &glow_forward);
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = 0x7F2020FF;
    for (j = 0; j < 4; j++) {
        FastVecScale(quad.pos[j], g_beam_quad_offsets_a[j], 0.1f);
        transform_vector(quad.pos[j], quad.pos[j], &glow_forward);
    }
    draw_world_quad(&quad, 0, 0);
    VU1_addGSregister(6, GetEffectTextureDescriptor(0xA));
    VU1_addGSregister(0x42, quad.tag[3]);
    VU1_addGSregister(8, 0);
    VU1_addGSregister(0x14, 0xFF9000000260);
    VU1_addGSregister(0x4A, 0);
    font_queue_vu_state();
    for (i = 0; i < 0xC4; i++) {
        FastVecScale(&point, g_beam_vectors[i], vars->f20);
        transform_vector(&point, &point, basis);
        g_beam_glint_points[i].x = point.x;
        g_beam_glint_points[i].y = point.y;
        g_beam_glint_points[i].z = point.z;
        g_beam_uvs[i].v -= 0.025f;
        if (g_beam_uvs[i].v < -7.0f) {
            g_beam_uvs[i].v += 7.0f;
        }
    }
    part_draw_glint_effect(0x94, g_beam_glint_points, g_beam_colors, g_beam_uvs, 1);
    part_draw_glint_effect(0x32, &g_beam_glint_points[0x92], &g_beam_colors[0x92], &g_beam_uvs[0x92], 1);
}

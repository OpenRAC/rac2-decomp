#include "common.h"
#include "structs/camera.h"
#include "moby_classes.h"
#include "structs/gs_packet.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/text.h"
#include "game/particles.h"
#include "structs/world_quad.h"
typedef struct { int a, b; } Ids;

typedef struct Data { int f0; int f4; Moby *child; char padC[0x14]; float f20; char pad24[8]; float f2C; } Data;

extern Ids g_beam_ids_a NOT_SDA;
extern Ids g_beam_ids_b NOT_SDA;
extern float g_beam_quad_offsets_a[][4] SDATA(D_001AECF0);
extern TexCoord g_beam_quad_uvs[] SDATA(D_001AED70);
/* Retail constructs the V-component address absolutely, the U base through GP. */
extern TexCoord beam_uv_absolute[] __asm__("D_001AED70") MACRO_ADDR;
extern float g_beam_quad_offsets_b[][4] SDATA(D_001AED30);
extern CameraSystem g_camera;
extern TexCoord g_beam_uvs[];
extern float g_beam_vectors[][4];
extern Vec3f g_beam_glint_points[];
extern int g_beam_colors[];
extern void moby_transform_point_list(void *, int, void *, void *);

/* Aligns the moby with two joints of the source moby (classes 608 or 2412 only) and draws two
   layers of glow quads, a camera-facing glow near its end and a ribbon of 196 points whose
   texture scrolls each frame. */
void draw_joint_aligned_beam_effect(Moby *moby) {
    WorldQuad quad;
    Vec4A basis[4];
    Vec4A joint_points[2];
    Ids ids;
    Vec4A up;
    Vec4A world_matrix[4];
    Vec4A offset_matrix[4];
    Vec4A glow_forward;
    Vec4A glow_side;
    Vec4A glow_up;
    Vec4A glow_position;
    Vec4A point;
    Moby *source = *(Moby **)((u8 *)&g_hero + 0x1310);
    Data *vars = (Data *)moby->pvars;
    int i;
    int j;

    if (source == 0 || (source->oclass != MOBY_CLASS_THRUSTER_PACK && source->oclass != 0x96C /* moby class 2412 */)) {
        return;
    }
    quad.tex1 = GS_TEX1_SMOOTH;
    quad.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    quad.clamp = GS_CLAMP_REPEAT;
    if (vars->f4 != 0) {
        ids = g_beam_ids_a;
        moby_transform_point_list(source, 2, &ids, joint_points);
    } else {
        ids = g_beam_ids_b;
        moby_transform_point_list(source, 2, &ids, joint_points);
    }
    *(VecQuad *)&up = 0;
    up.y = 1.0f;
    FastVecSub(&basis[2], joint_points, &joint_points[1]);
    vec_scale_to_length(&basis[2], &basis[2], 1.0f);
    basis[2].w = 0.0f;
    FastVecCross(basis, &up, &basis[2]);
    vec_scale_to_length(basis, basis, 1.0f);
    basis[0].w = 0.0f;
    FastVecCross(&basis[1], &basis[2], basis);
    basis[1].w = 0.0f;
    qcopy(&basis[3], &joint_points[1]);
    basis[3].w = 1.0f;
    qcopy(moby->rot_rows, basis);
    qcopy(moby->rot_rows[1], &basis[1]);
    qcopy(moby->rot_rows[2], &basis[2]);
    qcopy(moby->position, &basis[3]);
    set_identity_matrix(offset_matrix);
    offset_matrix[3].w = 1.0f;
    offset_matrix[3].z = -0.075f;
    offset_matrix[3].x = 0.0f;
    offset_matrix[3].y = 0.0f;
    multiply_matrix(world_matrix, basis, offset_matrix);
    quad.tex0 = GetEffectTextureDescriptor(0xC);
    for (i = 0; i < 4; i++) {
        quad.colors[i] = 0x80808080;
        if (i == 0 || i == 2) {
            FastVecScale(quad.corners[i], g_beam_quad_offsets_a[i], vars->f2C);
        } else {
            float *corner = quad.corners[i];
            FastVecScale(corner, g_beam_quad_offsets_a[i], vars->f2C);
            corner[2] -= math_random_float_range(0.0f, 0.1f);
        }
        quad.uv[i][0] = g_beam_quad_uvs[i].u;
        quad.uv[i][1] = beam_uv_absolute[i].v;
    }
    draw_world_quad(&quad, world_matrix, 0);
    for (i = 0; i < 4; i++) {
        if (i == 0 || i == 2) {
            FastVecScale(quad.corners[i], g_beam_quad_offsets_b[i], vars->f2C);
        } else {
            float *corner = quad.corners[i];
            FastVecScale(corner, g_beam_quad_offsets_b[i], vars->f2C);
            corner[2] -= math_random_float_range(0.0f, 0.1f);
        }
    }
    draw_world_quad(&quad, world_matrix, 0);
    quad.tex0 = GetEffectTextureDescriptor(0xB);
    /* The next four vectors are consecutive and serve as one transform matrix for the glow. */
    FastVecScale(&glow_position, &basis[2], -0.13f);
    FastVecAdd(&glow_position, &glow_position, &basis[3]);
    FastVecSub(&glow_forward, g_camera.pos, &glow_position);
    vec_scale_to_length(&glow_forward, &glow_forward, 1.0f);
    FastVecCross(&glow_side, &glow_forward, g_hero.gravity_dir);
    vec_scale_to_length(&glow_side, &glow_side, -1.0f);
    FastVecCross(&glow_up, &glow_side, &glow_forward);
    quad.colors[0] = quad.colors[1] = quad.colors[2] = quad.colors[3] = 0x7F2020FF;
    for (j = 0; j < 4; j++) {
        FastVecScale(quad.corners[j], g_beam_quad_offsets_a[j], 0.1f);
        transform_vector(quad.corners[j], quad.corners[j], &glow_forward);
    }
    draw_world_quad(&quad, 0, 0);
    VU1_addGSregister(GS_REG_TEX0, GetEffectTextureDescriptor(0xA));
    VU1_addGSregister(GS_REG_ALPHA, quad.alpha);
    VU1_addGSregister(GS_REG_CLAMP, GS_CLAMP_REPEAT);
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    VU1_addGSregister(GS_REG_FBA, 0);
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

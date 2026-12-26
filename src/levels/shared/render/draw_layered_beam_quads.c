#include "common.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawLayeredBeamQuadsVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x20];
    /* 0x50 */ f32 unk_50;
} DrawLayeredBeamQuadsVars;


typedef struct {
    float x, y, z, w;
} BeamVector __attribute__((aligned(16)));


extern long long GetEffectTextureDescriptor(int);
extern int func_001163B0(void);
extern float math_random_float_range(float, float);
extern void sprite_reset_large_record(void *);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(char *, char *, float);
extern void FastVecCross(char *, char *, char *);
extern void FastVecScale(char *, char *, float);
extern void transform_vector(void *, void *, void *);
extern void draw_world_quad(char *, char *, int);
extern char g_camera_l09_position[];

/* Draws three textured strips between the two stored endpoints, facing the camera. */
void DrawLayeredBeamQuads(Moby *object)
{
    WorldQuad beam, glow, core;
    BeamVector matrix[4];
    BeamVector beamWidth, glowWidth, coreWidth;
    DrawLayeredBeamQuadsVars *state = object->pvars;

    beam.tex0 = GetEffectTextureDescriptor(16);
    beam.tex1 = 0x0000FF9000000260ULL;
    beam.clamp = 0;
    beam.alpha = 0x8000000040ULL | ((unsigned long long)(func_001163B0() % 2 + 1) << 2);
    beam.colors[1] = 0x7F081840;
    beam.colors[0] = 0x7F081840;
    beam.colors[3] = 0x7F081840;
    beam.colors[2] = 0x7F081840;

    glow.tex0 = GetEffectTextureDescriptor(16);
    glow.tex1 = 0x0000FF9000000260ULL;
    glow.alpha = 0x8000000048ULL;
    glow.colors[1] = 0x1F030B1F;
    glow.colors[0] = 0x1F030B1F;
    glow.colors[3] = 0x1F030B1F;
    glow.colors[2] = 0x1F030B1F;
    glow.clamp = 0;

    core.tex0 = GetEffectTextureDescriptor(16);
    core.tex1 = 0x0000FF9000000260ULL;
    core.alpha = 0x8000000048ULL;
    core.clamp = 0;
    core.colors[1] = 0x7F7F7F7F;
    core.colors[0] = 0x7F7F7F7F;
    core.colors[3] = 0x7F7F7F7F;
    core.colors[2] = 0x7F7F7F7F;

    *(VecQuad *)&beamWidth = 0;
    *(VecQuad *)&glowWidth = 0;
    *(VecQuad *)&coreWidth = 0;
    beamWidth.w = 1.0f;
    glowWidth.w = 1.0f;
    coreWidth.w = 1.0f;
    coreWidth.z = math_random_float_range(0.2f, 0.25f);
    beamWidth.z = math_random_float_range(0.3f, 0.4f);
    glowWidth.z = beamWidth.z + beamWidth.z;
    coreWidth.z *= state->unk_50;
    glowWidth.z *= state->unk_50;
    beamWidth.z *= state->unk_50;

    sprite_reset_large_record(&beam);
    sprite_reset_large_record(&glow);
    sprite_reset_large_record(&core);
    beam.uv[0][0] = 0;
    beam.uv[0][1] = 0;
    beam.uv[1][0] = 0;
    beam.uv[1][1] = 1;
    beam.uv[2][0] = 1;
    beam.uv[2][1] = 0;
    beam.uv[3][0] = 1;
    beam.uv[3][1] = 1;
    glow.uv[0][0] = 0;
    glow.uv[0][1] = 0;
    glow.uv[1][0] = 0;
    glow.uv[1][1] = 1;
    glow.uv[2][0] = 1;
    glow.uv[2][1] = 0;
    glow.uv[3][0] = 1;
    glow.uv[3][1] = 1;
    core.uv[0][0] = 0;
    core.uv[0][1] = 0;
    core.uv[1][0] = 0;
    core.uv[1][1] = 1;
    core.uv[2][0] = 1;
    core.uv[2][1] = 0;
    core.uv[3][0] = 1;
    core.uv[3][1] = 1;

    FastVecSub(matrix, state->unk_20, state->unk_10);
    vec_scale_to_length((char *)matrix, (char *)matrix, 1.0f);
    FastVecSub(&matrix[1], g_camera_l09_position, state->unk_10);
    FastVecCross((char *)&matrix[2], (char *)&matrix[1], (char *)matrix);
    vec_scale_to_length((char *)&matrix[2], (char *)&matrix[2], 1.0f);
    FastVecCross((char *)&matrix[1], (char *)matrix, (char *)&matrix[2]);

    qcopy(&matrix[3], state->unk_10);
    qcopy((BeamVector *)beam.corners[0], &beamWidth);
    qcopy((BeamVector *)glow.corners[0], &glowWidth);
    qcopy((BeamVector *)core.corners[0], &coreWidth);
    FastVecScale((char *)(BeamVector *)beam.corners[1], (char *)(BeamVector *)beam.corners[0], -1.0f);
    FastVecScale((char *)(BeamVector *)glow.corners[1], (char *)(BeamVector *)glow.corners[0], -1.0f);
    FastVecScale((char *)(BeamVector *)core.corners[1], (char *)(BeamVector *)core.corners[0], -1.0f);
    transform_vector((BeamVector *)beam.corners[0], (BeamVector *)beam.corners[0], matrix);
    transform_vector((BeamVector *)beam.corners[1], (BeamVector *)beam.corners[1], matrix);
    transform_vector((BeamVector *)glow.corners[0], (BeamVector *)glow.corners[0], matrix);
    transform_vector((BeamVector *)glow.corners[1], (BeamVector *)glow.corners[1], matrix);
    transform_vector((BeamVector *)core.corners[0], (BeamVector *)core.corners[0], matrix);
    transform_vector((BeamVector *)core.corners[1], (BeamVector *)core.corners[1], matrix);

    qcopy(&matrix[3], state->unk_20);
    qcopy((BeamVector *)beam.corners[2], &beamWidth);
    qcopy((BeamVector *)glow.corners[2], &glowWidth);
    qcopy((BeamVector *)core.corners[2], &coreWidth);
    FastVecScale((char *)(BeamVector *)beam.corners[3], (char *)(BeamVector *)beam.corners[2], -1.0f);
    FastVecScale((char *)(BeamVector *)glow.corners[3], (char *)(BeamVector *)glow.corners[2], -1.0f);
    FastVecScale((char *)(BeamVector *)core.corners[3], (char *)(BeamVector *)core.corners[2], -1.0f);
    transform_vector((BeamVector *)beam.corners[2], (BeamVector *)beam.corners[2], matrix);
    transform_vector((BeamVector *)beam.corners[3], (BeamVector *)beam.corners[3], matrix);
    transform_vector((BeamVector *)glow.corners[2], (BeamVector *)glow.corners[2], matrix);
    transform_vector((BeamVector *)glow.corners[3], (BeamVector *)glow.corners[3], matrix);
    transform_vector((BeamVector *)core.corners[2], (BeamVector *)core.corners[2], matrix);
    transform_vector((BeamVector *)core.corners[3], (BeamVector *)core.corners[3], matrix);

    draw_world_quad((char *)&beam, 0, 0);
    draw_world_quad((char *)&glow, 0, 0);
    draw_world_quad((char *)&core, 0, 0);
}

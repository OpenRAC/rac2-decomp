#include "common.h"
#include "structs/camera.h"
#include "structs/moby.h"
#include "structs/world_quad.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/math.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DrawLayeredBeamQuadsVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ f32 unk_20[4];
    /* 0x30 */ u8 pad_30[0x20];
    /* 0x50 */ f32 unk_50;
} DrawLayeredBeamQuadsVars;

extern CameraSystem g_camera_l09;

/* Draws three textured strips between the two stored endpoints, facing the camera. */
void DrawLayeredBeamQuads(Moby *object)
{
    WorldQuad beam, glow, core;
    Vec4A matrix[4];
    Vec4A beamWidth, glowWidth, coreWidth;
    DrawLayeredBeamQuadsVars *state = object->pvars;

    beam.tex0 = GetEffectTextureDescriptor(16);
    beam.tex1 = GS_TEX1_SMOOTH;
    beam.clamp = GS_CLAMP_REPEAT;
    beam.alpha = 0x8000000040ULL | ((unsigned long long)(rand() % 2 + 1) << 2);
    beam.colors[1] = 0x7F081840;
    beam.colors[0] = 0x7F081840;
    beam.colors[3] = 0x7F081840;
    beam.colors[2] = 0x7F081840;

    glow.tex0 = GetEffectTextureDescriptor(16);
    glow.tex1 = GS_TEX1_SMOOTH;
    glow.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    glow.colors[1] = 0x1F030B1F;
    glow.colors[0] = 0x1F030B1F;
    glow.colors[3] = 0x1F030B1F;
    glow.colors[2] = 0x1F030B1F;
    glow.clamp = GS_CLAMP_REPEAT;

    core.tex0 = GetEffectTextureDescriptor(16);
    core.tex1 = GS_TEX1_SMOOTH;
    core.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    core.clamp = GS_CLAMP_REPEAT;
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
    vec_scale_to_length(matrix, matrix, 1.0f);
    FastVecSub(&matrix[1], g_camera_l09.pos, state->unk_10);
    FastVecCross((char *)&matrix[2], (char *)&matrix[1], matrix);
    vec_scale_to_length((char *)&matrix[2], (char *)&matrix[2], 1.0f);
    FastVecCross((char *)&matrix[1], matrix, (char *)&matrix[2]);

    qcopy(&matrix[3], state->unk_10);
    qcopy((Vec4A *)beam.corners[0], &beamWidth);
    qcopy((Vec4A *)glow.corners[0], &glowWidth);
    qcopy((Vec4A *)core.corners[0], &coreWidth);
    FastVecScale((char *)(Vec4A *)beam.corners[1], (char *)(Vec4A *)beam.corners[0], -1.0f);
    FastVecScale((char *)(Vec4A *)glow.corners[1], (char *)(Vec4A *)glow.corners[0], -1.0f);
    FastVecScale((char *)(Vec4A *)core.corners[1], (char *)(Vec4A *)core.corners[0], -1.0f);
    transform_vector((Vec4A *)beam.corners[0], (Vec4A *)beam.corners[0], matrix);
    transform_vector((Vec4A *)beam.corners[1], (Vec4A *)beam.corners[1], matrix);
    transform_vector((Vec4A *)glow.corners[0], (Vec4A *)glow.corners[0], matrix);
    transform_vector((Vec4A *)glow.corners[1], (Vec4A *)glow.corners[1], matrix);
    transform_vector((Vec4A *)core.corners[0], (Vec4A *)core.corners[0], matrix);
    transform_vector((Vec4A *)core.corners[1], (Vec4A *)core.corners[1], matrix);

    qcopy(&matrix[3], state->unk_20);
    qcopy((Vec4A *)beam.corners[2], &beamWidth);
    qcopy((Vec4A *)glow.corners[2], &glowWidth);
    qcopy((Vec4A *)core.corners[2], &coreWidth);
    FastVecScale((char *)(Vec4A *)beam.corners[3], (char *)(Vec4A *)beam.corners[2], -1.0f);
    FastVecScale((char *)(Vec4A *)glow.corners[3], (char *)(Vec4A *)glow.corners[2], -1.0f);
    FastVecScale((char *)(Vec4A *)core.corners[3], (char *)(Vec4A *)core.corners[2], -1.0f);
    transform_vector((Vec4A *)beam.corners[2], (Vec4A *)beam.corners[2], matrix);
    transform_vector((Vec4A *)beam.corners[3], (Vec4A *)beam.corners[3], matrix);
    transform_vector((Vec4A *)glow.corners[2], (Vec4A *)glow.corners[2], matrix);
    transform_vector((Vec4A *)glow.corners[3], (Vec4A *)glow.corners[3], matrix);
    transform_vector((Vec4A *)core.corners[2], (Vec4A *)core.corners[2], matrix);
    transform_vector((Vec4A *)core.corners[3], (Vec4A *)core.corners[3], matrix);

    draw_world_quad((char *)&beam, 0, 0);
    draw_world_quad((char *)&glow, 0, 0);
    draw_world_quad((char *)&core, 0, 0);
}

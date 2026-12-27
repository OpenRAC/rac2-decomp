#include "common.h"
#include "structs/vector.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/particles.h"
#include "game/math.h"
#include "structs/camera.h"
#include "structs/world_quad.h"



extern CameraSystem g_twin_beam_camera_view;

/* Construct two camera-facing ribbons with independently sized end caps. */
void gfx_draw_twin_beam_ribbons_l00(Moby *owner)
{
    WorldQuad narrow, wide;
    Vec4A basis[4];
    Vec4A startPoint, endPoint;
    Vec4A joint;
    Vec4A thinWidth, wideWidth;
    char *state = owner->pvars;
    moby_transform_joint_to_world(owner, 1, (char *)&joint);
    *(VecQuad *)(&startPoint) = *(VecQuad *)(&joint);
    vec_scale_to_length(&endPoint, state + 0x30, math_random_float_range(2.0f, 4.0f));
    matrix_mul_vec3(&endPoint, &endPoint, owner->rot_rows);
    FastVecAdd(&endPoint, &endPoint, &joint);
    part_draw_camera_facing_flash_l00(owner, (float *)&startPoint);
    narrow.tex0 = GetEffectTextureDescriptor(23);
    narrow.tex1 = GS_TEX1_SMOOTH;
    narrow.clamp = GS_CLAMP_REPEAT;
    narrow.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    narrow.colors[0] = narrow.colors[1] = 0x7f103080;
    narrow.colors[2] = narrow.colors[3] = 0x00103080;
    wide.tex0 = GetEffectTextureDescriptor(23);
    wide.tex1 = GS_TEX1_SMOOTH;
    wide.clamp = GS_CLAMP_REPEAT;
    wide.alpha = GS_BLEND_ADD | GS_BLEND_FIXED(128);
    wide.colors[2] = wide.colors[3] = 0x00103080;
    wide.colors[0] = wide.colors[1] = 0x3f103080;
    *(VecQuad *)&thinWidth = 0;
    *(VecQuad *)&wideWidth = 0;
    thinWidth.w = 1.0f;
    wideWidth.w = 1.0f;
    thinWidth.z = math_random_float_range(0.1f, 0.3f);
    wideWidth.z = thinWidth.z + thinWidth.z;
    gfx_init_default_block_l00((char *)&narrow);
    gfx_init_default_block_l00((char *)&wide);
    if (!(rand() & 1)) {
        narrow.uv[0][0] = 0;
        narrow.uv[0][1] = 0;
        narrow.uv[1][0] = 0;
        narrow.uv[1][1] = 1.0f;
        narrow.uv[2][0] = 1.0f;
        narrow.uv[2][1] = 0;
        narrow.uv[3][0] = 1.0f;
        narrow.uv[3][1] = 1.0f;
        wide.uv[0][0] = 0;
        wide.uv[0][1] = 0;
        wide.uv[1][0] = 0;
        wide.uv[1][1] = 1.0f;
        wide.uv[2][0] = 1.0f;
        wide.uv[2][1] = 0;
        wide.uv[3][0] = 1.0f;
        wide.uv[3][1] = 1.0f;
    } else {
        narrow.uv[0][0] = 0;
        narrow.uv[0][1] = 1.0f;
        narrow.uv[1][0] = 0;
        narrow.uv[1][1] = 0;
        narrow.uv[2][0] = 1.0f;
        narrow.uv[2][1] = 1.0f;
        narrow.uv[3][0] = 1.0f;
        narrow.uv[3][1] = 0;
        wide.uv[0][0] = 0;
        wide.uv[0][1] = 1.0f;
        wide.uv[1][0] = 0;
        wide.uv[1][1] = 0;
        wide.uv[2][0] = 1.0f;
        wide.uv[2][1] = 1.0f;
        wide.uv[3][0] = 1.0f;
        wide.uv[3][1] = 0;
    }
    FastVecSub(basis, &endPoint, &startPoint);
    vec_scale_to_length(basis, basis, 1.0f);
    FastVecSub(&basis[1], &g_twin_beam_camera_view.pos, &startPoint);
    FastVecCross(&basis[2], &basis[1], basis);
    vec_scale_to_length(&basis[2], &basis[2], 1.0f);
    FastVecCross(&basis[1], basis, &basis[2]);
    *(VecQuad *)(&basis[3]) = *(VecQuad *)(&startPoint);
    *(VecQuad *)(narrow.corners[0]) = *(VecQuad *)(&thinWidth);
    *(VecQuad *)(wide.corners[0]) = *(VecQuad *)(&wideWidth);
    FastVecScale(narrow.corners[1], narrow.corners[0], -1.0f);
    FastVecScale(wide.corners[1], wide.corners[0], -1.0f);
    transform_vector(narrow.corners[0], narrow.corners[0], basis);
    transform_vector(narrow.corners[1], narrow.corners[1], basis);
    transform_vector(wide.corners[0], wide.corners[0], basis);
    transform_vector(wide.corners[1], wide.corners[1], basis);
    *(VecQuad *)(&basis[3]) = *(VecQuad *)(&endPoint);
    thinWidth.z *= 0.15f;
    wideWidth.z = thinWidth.z + thinWidth.z;
    *(VecQuad *)(narrow.corners[2]) = *(VecQuad *)(&thinWidth);
    *(VecQuad *)(wide.corners[2]) = *(VecQuad *)(&wideWidth);
    FastVecScale(narrow.corners[3], narrow.corners[2], -1.0f);
    FastVecScale(wide.corners[3], wide.corners[2], -1.0f);
    transform_vector(narrow.corners[2], narrow.corners[2], basis);
    transform_vector(narrow.corners[3], narrow.corners[3], basis);
    transform_vector(wide.corners[2], wide.corners[2], basis);
    transform_vector(wide.corners[3], wide.corners[3], basis);
    draw_world_quad(&narrow, 0, 0);
    draw_world_quad(&wide, 0, 0);
}

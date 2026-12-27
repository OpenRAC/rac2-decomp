#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"


extern char g_camera_eye[];


/* cam_advance_blend_pal, the PAL copy of cam_advance_blend: the same C, where both
   weight rates are scaled by 1.2f for 50 Hz. */
/* Advances the two blend weights of a transition and refreshes its eased
   position; returns 1 when both are already complete. */
int cam_advance_blend_pal(char *target, char *blend)
{
    float *weights = (float *)blend;
    float posEase, rotEase;
    float x, y, z;
    struct { VecQuad vec; VecQuad mat[4]; } frame;

    if (weights[3] == 1.0f && weights[0] == 1.0f)
        return 1;
    posEase = math_cosine_blend(0.0f, 1.0f, weights[3]);
    FastVecAdd(blend + 0x30, g_hero.motion.platform_carry, blend + 0x30);
    x = *(float *)(blend + 0x30);
    y = *(float *)(blend + 0x34);
    z = *(float *)(blend + 0x38);
    *(float *)(blend + 0x40) = x + (*(float *)(target + 0x30) - x) * posEase;
    *(float *)(blend + 0x44) = y + (*(float *)(target + 0x34) - y) * posEase;
    *(float *)(blend + 0x48) = z + (*(float *)(target + 0x38) - z) * posEase;
    vec_copy(g_camera_eye, blend + 0x40);
    mat_transform_via_copy(&frame.vec, target);
    rotEase = math_cosine_blend(0.0f, 1.0f, weights[0]);
    quaternion_nlerp(blend + 0x50, blend + 0x20, &frame.vec, rotEase);
    quaternion_to_matrix(blend + 0x50, frame.mat);
    copy_matrix3x4(g_camera_eye + 0x230, frame.mat);
    weights[3] = weights[3] + weights[4] * 1.2f;
    if (weights[3] > 1.0f)
        weights[3] = 1.0f;
    weights[0] = weights[0] + weights[1] * 1.2f;
    if (weights[0] > 1.0f)
        weights[0] = 1.0f;
    return 0;
}

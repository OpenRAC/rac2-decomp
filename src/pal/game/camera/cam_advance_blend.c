#include "common.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"


extern char g_camera_eye[];


typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ u8 pad_3C[0x4];
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
} CamAdvanceBlend;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
} CamAdvanceBlendTarget;

/* cam_advance_blend_pal, the PAL copy of cam_advance_blend: the same C, where both
   weight rates are scaled by 1.2f for 50 Hz. */
/* Advances the two blend weights of a transition and refreshes its eased
   position; returns 1 when both are already complete. */
int cam_advance_blend_pal(CamAdvanceBlendTarget *target, CamAdvanceBlend *blend)
{
    float *weights = (float *)blend;
    float posEase, rotEase;
    float x, y, z;
    struct { VecQuad vec; VecQuad mat[4]; } frame;

    if (weights[3] == 1.0f && weights[0] == 1.0f)
        return 1;
    posEase = math_cosine_blend(0.0f, 1.0f, weights[3]);
    FastVecAdd(&blend->unk_30, g_hero.motion.platform_carry, &blend->unk_30);
    x = blend->unk_30;
    y = blend->unk_34;
    z = blend->unk_38;
    blend->unk_40 = x + (target->unk_30 - x) * posEase;
    blend->unk_44 = y + (target->unk_34 - y) * posEase;
    blend->unk_48 = z + (target->unk_38 - z) * posEase;
    vec_copy(g_camera_eye, &blend->unk_40);
    mat_transform_via_copy(&frame.vec, target);
    rotEase = math_cosine_blend(0.0f, 1.0f, weights[0]);
    quaternion_nlerp((u8 *)blend + 0x50, (u8 *)blend + 0x20, &frame.vec, rotEase);
    quaternion_to_matrix((u8 *)blend + 0x50, frame.mat);
    copy_matrix3x4(g_camera_eye + 0x230, frame.mat);
    weights[3] = weights[3] + weights[4] * 1.2f;
    if (weights[3] > 1.0f)
        weights[3] = 1.0f;
    weights[0] = weights[0] + weights[1] * 1.2f;
    if (weights[0] > 1.0f)
        weights[0] = 1.0f;
    return 0;
}

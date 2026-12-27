#include "common.h"
#include "pal_frames.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/camera.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "game/moby.h"
extern CameraSystem g_camera;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
} CamBeginModeChangeBlend;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 count;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ s32 unk_14;
} CamBeginModeChangeTrans;

/* Applies a new camera matrix to the active camera for its current mode and starts the mode change
   (PAL copy of cam_begin_mode_change). */
void cam_begin_mode_change_pal(char *from)
{
    unsigned char *cam = (unsigned char *)&g_camera.blend.phase;
    float row_a[4] __attribute__((aligned(16)));
    float row_b[4] __attribute__((aligned(16)));
    float row_c[4] __attribute__((aligned(16)));
    unsigned char sub_mode;

    if (*(short *)cam == 1) {
        sub_mode = cam[3];
        if (sub_mode == 0) {
            qcopy(cam + 0x50, from + 0x30);
            mat_transform_via_copy(cam + 0x60, from);
        } else if (sub_mode == 2) {
            qcopy(cam + 0xC0, from + 0x30);
            mat_transform_via_copy(cam + 0xD0, from);
            cam_rebuild_look_at_from_hero();
        } else {

            vec_scale_to_length(row_a, g_hero.moby->rot_rows, 1.0f);
            vec_scale_to_length(row_b, g_hero.moby->rot_rows[1], 1.0f);
            vec_scale_to_length(row_c, g_hero.moby->rot_rows[2], 1.0f);
            cam_compute_aim_angles((float *)(cam + 0x70), (float *)(from + 0x30),
                          (float *)(*(char **)(cam - 0x100) + 0x30), row_a, row_b, row_c);
            mat_transform_via_copy(cam + 0xB0, from);
            qcopy(cam + 0xD0, cam + 0xB0);
        }
    } else {
        sub_mode = cam[3];
        if (sub_mode == 2) {
            moby_save_vectors();
            cam_rebuild_look_at_from_hero();
        } else if (sub_mode == 1) {
            moby_save_vectors();
            qcopy(cam + 0xB0, cam + 0xD0);
        } else if (sub_mode == 0) {
            moby_restore_vectors();
        }
    }
    g_camera.blend.phase = 3;
    cam[2] = cam[3];
    if (cam[2] == 0) {
        CamBeginModeChangeBlend *blend = cam + 0x10;

        blend->unk_10 = blend->unk_14;
        blend->unk_0C = 0;
        qcopy(cam + 0x40, cam + 0x50);
        *(int *)(cam + 0x10) = 0;
        blend->unk_04 = blend->unk_08;
        qcopy(cam + 0x30, cam + 0x60);
    } else {
        CamBeginModeChangeTrans *trans = cam + 0x70;
        int count = PAL_FRAMES(++trans->unk_14);

        trans->count = count;
        trans->unk_10 = 1.0f / IntToFloat(count);
    }
}

#include "common.h"
#include "units.h"
#include "pvars/visibomb_missile172.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern float g_cam_target_offset[];
extern CameraSystem g_camera_l00;

extern void cam_set_target_and_weight(char *, void *, float, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x88];
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0x44];
    /* 0xF4 */ u8 *target;
} CamFollowUpdateTargetCam;

/* Camera follow step for a target object: aims at a point offset from the target and
   adjusts the orbit by the hero's distance; returns 0 on the easing path, else 1. */
int cam_follow_update_target(Camera *self, Moby *target)
{
    Vec4 offset, pos;
    CamFollowUpdateTargetCam *cam = self->state_buf;
    float *orbit = (float *)((u8 *)cam + 0x64);
    VisibombMissile172Vars *info;
    float angle;
    float d;

    cam->target = target;
    if (target != 0) {
        offset.q = 0;
        offset.f[0] = g_cam_target_offset[0];
        offset.f[2] = 0.12f;
        info = target->pvars;
        matrix_mul_vec3(&offset, &offset, target->rot_rows);
        FastVecAdd(&pos, target->position, &offset);
        if (info->life == -1) {
            vec_copy5_blend_first(orbit, &self->type_data[16], 0.0f);
            orbit[2] = 6.0f;
            orbit[1] = orbit[3];
            orbit[3] = 0.0f;
            cam_set_target_and_weight(self, orbit, 0.0f, &pos);
        }
        if (info->life <= 0) {
            cam->unk_AC = FastAddRotations(cam->unk_AC, info->camera_roll);
            info->camera_roll *= 0.97f;
            angle = FastDiffRots(fast_arc_tan(g_camera_l00.pos[0] - g_hero.motion.pos[0],
                                                g_camera_l00.pos[1] - g_hero.motion.pos[1]),
                                  g_camera_l00.rot[2]);
            d = vec_distance_xy(g_hero.motion.pos, (CameraSystem *)&g_camera_l00.pos) <
                        vec_distance_xy(g_hero.items[0].moby->position, (CameraSystem *)&g_camera_l00.pos)
                    ? vec_distance_xy(g_hero.motion.pos, (CameraSystem *)&g_camera_l00.pos)
                    : vec_distance_xy(g_hero.items[0].moby->position, (CameraSystem *)&g_camera_l00.pos);
            if (d < 0.77f) {
                if (angle < DEG(90)) {
                    cam->unk_1C -= 0.7f - d;
                    info->camera_shake = 0;
                } else {
                    cam->unk_1C += 0.7f - d;
                }
            } else {
                cam->unk_1C += info->camera_shake;
                info->camera_shake *= 0.97f;
            }
            qcopy((u8 *)cam + 0x80, &pos);
            vec_transform_or_copy((u8 *)cam + 0x80, (u8 *)cam + 0x80);
            return 0;
        }
        cam->unk_AC = target->rot[0] * 0.5f;
        cam->unk_20 += (target->rot[1] - cam->unk_20) * 0.05f;
        qcopy((u8 *)cam + 0x80, &pos);
        qcopy((u8 *)cam + 0xC0, target->rot);
    }
    return 1;
}

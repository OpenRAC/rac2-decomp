#include "common.h"
#include "structs/camera.h"
#include "pvars/visibomb_missile172.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"

extern float g_cam_target_offset[];
typedef struct { u8 pad[0x140]; Vec4 pos; u8 pad150[8]; float yaw; } CamView;
extern CameraSystem g_camera_l00_state;

extern void cam_set_target_and_weight(char *, void *, float, void *);

/* cam_follow_update_target_us2, the USA v2.00 copy of cam_follow_update_target: the same C, where the smaller of
   the hero's and the partner's distances to the camera becomes the hero's distance alone. */
/* Camera follow step for a target object: aims at a point offset from the target and
   adjusts the orbit by the hero's distance; returns 0 on the easing path, else 1. */
int cam_follow_update_target_us2(Camera *camera_moby, Moby *target)
{
    Vec4 offset, pos;
    char *camera = camera_moby->state_buf;
    float *orbit = (float *)(camera + 0x64);
    VisibombMissile172Vars *follow_info;
    float angle;
    float distance;

    *(char **)(camera + 0xF4) = target;
    if (target != 0) {
        offset.q = 0;
        offset.f[0] = g_cam_target_offset[0];
        offset.f[2] = 0.12f;
        follow_info = target->pvars;
        matrix_mul_vec3(&offset, &offset, target->rot_rows);
        FastVecAdd(&pos, target->position, &offset);
        if (follow_info->life == -1) {
            vec_copy5_blend_first(orbit, &camera_moby->type_data[16], 0.0f);
            orbit[2] = 6.0f;
            orbit[1] = orbit[3];
            orbit[3] = 0.0f;
            cam_set_target_and_weight(camera_moby, orbit, 0.0f, &pos);
        }
        if (follow_info->life <= 0) {
            *(float *)(camera + 0xAC) = FastAddRotations(*(float *)(camera + 0xAC), follow_info->camera_roll);
            follow_info->camera_roll *= 0.97f;
            angle = FastDiffRots(fast_arc_tan(g_camera_l00_state.pos[0] - g_hero.motion.pos[0],
                                                g_camera_l00_state.pos[1] - g_hero.motion.pos[1]),
                                  g_camera_l00_state.rot[2]);
            distance = vec_distance_xy((Vec4 *)g_hero.motion.pos, (CamView *)&g_camera_l00_state.pos);
            if (distance < 0.77f) {
                if (angle < 1.5707965f) {
                    *(float *)(camera + 0x1C) -= 0.7f - distance;
                    *(int *)&follow_info->camera_shake = 0;
                } else {
                    *(float *)(camera + 0x1C) += 0.7f - distance;
                }
            } else {
                *(float *)(camera + 0x1C) += follow_info->camera_shake;
                follow_info->camera_shake *= 0.97f;
            }
            qcopy(camera + 0x80, &pos);
            vec_transform_or_copy(camera + 0x80, camera + 0x80);
            return 0;
        }
        *(float *)(camera + 0xAC) = target->rot[0] * 0.5f;
        *(float *)(camera + 0x20) += (target->rot[1] - *(float *)(camera + 0x20)) * 0.05f;
        qcopy(camera + 0x80, &pos);
        qcopy(camera + 0xC0, target->rot);
    }
    return 1;
}

#include "common.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/camera.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/animation.h"
#include "vector_math.h"
#include "globals/path_entry_entry.h"

#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/camera_trigger_area.h"
extern f32 g_fan_float_table[] SDATA(g_fan_float_table);
extern s32  g_camera_trigger_active __attribute__((sda));
extern CameraSystem g_camera_l03;
extern LevelPath *g_paths_l03[];
extern void cam_compute_aim_and_angles(char *a0, f32 *a1, f32 *a2);
extern f32 math_approach_target_with_direction_mode(char *a0, f32 *a1, f32 a3, f32 a4, f32 a5, f32 a6, s32 a2);

void camera_trigger_area_update_pal(Moby *moby)
{
    CameraTriggerAreaVars *vars = moby->pvars;
    f32 target_pos[4] __attribute__((aligned(16)));
    f32 target_angles[4] __attribute__((aligned(16)));
    f32 offset[4] __attribute__((aligned(16)));
    f32 speed;
    f32 distance;
    f32 blend;
    f32 angle_speed;

    if (g_camera_trigger_active != 0) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        if (vars->index == -1) {
            DeleteMoby(moby);
        }
        break;
    case 1:
        if (point_in_path_xy(g_hero.motion.pos, ((unsigned char *)g_paths_l03[vars->index]->points), (u32)g_paths_l03[vars->index]->count) != 0) {
            SetCamera5Pose((char *)g_camera_l03.pos, g_camera_l03.rot, 1, 0, 0);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        speed = 0.004f;
        cam_compute_aim_and_angles(moby, target_pos, target_angles);
        blend = 1.0f;
        FastVecSub(offset, target_pos, g_camera_l03.pos);
        angle_speed = PAL_ACCEL(DEG_PER_SEC(3));
        distance = FastVecLength(offset);
        math_approach_target_with_braking(&vars->unk_18, distance, speed, speed, blend);
        vec_scale_to_length(offset, offset, vars->unk_18);
        FastVecAdd((char *)g_camera_l03.pos, offset, g_camera_l03.pos);
        object_copy_vector_to_selected((char *)g_camera_l03.pos);
        math_approach_target_with_direction_mode((char *)&g_camera_l03.rot[1], &vars->unk_1C, target_angles[1], angle_speed, angle_speed, blend, 0);
        math_approach_target_with_direction_mode((char *)&g_camera_l03.rot[2], &vars->unk_20, target_angles[2], angle_speed, angle_speed, blend, 0);
        cam_set_state_rotation((char *)g_camera_l03.rot);
        if (point_in_path_xy(g_hero.motion.pos, ((unsigned char *)g_paths_l03[vars->index]->points), (u32)g_paths_l03[vars->index]->count) == 0) {
            cam_set_mode_state(1);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}

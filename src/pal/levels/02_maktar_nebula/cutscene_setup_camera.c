#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/camera.h"
/* cutscene_setup_camera_pal, the PAL copy of cutscene_setup_camera: the same C, where the wait is scaled to 50 Hz. */


extern char g_cutscene_camera_position[8] __attribute__((sda));
extern char g_cutscene_camera_rotation_l02[8] __attribute__((sda));
extern char g_cutscene_camera_pose_start[8] __attribute__((sda));
extern char g_cutscene_camera_pose_end[8] __attribute__((sda));
extern int g_cutscene_camera_mode_arg __attribute__((sda));

extern void SetCamera5Mode(int, int);

/* Sets up the cutscene camera: pose, mode (its timing scaled for 50 Hz), position and rotation. */
void cutscene_setup_camera_pal(char *moby) {
    char buf[16];
    vec_clear_128(buf);
    SetCamera5Pose(g_cutscene_camera_pose_start, g_cutscene_camera_pose_end, 1, 0, 0);
    SetCamera5Mode(2, PAL_FRAMES(g_cutscene_camera_mode_arg));
    object_copy_vector_to_selected(g_cutscene_camera_position);
    cam_set_state_rotation(g_cutscene_camera_rotation_l02);
}

#include "structs/timed_sequence.h"

#define HERO_STATE_WATCHES 0x6F /* the hero stands still while the scene is shown (assumed) */

typedef f32 Vec4[4];

/* One entry for each scene. KEPT: declared with one word, the size that the object notes. */
extern f32 g_camera_pose_table[1] __attribute__((sda));
extern f32 g_camera_pose_target_table[1] __attribute__((sda));
extern f32 g_selected_object_vec_table[1] __attribute__((sda));
extern f32 g_camera_rotation_table[1] __attribute__((sda));
extern s32 g_camera_mode_table[1] __attribute__((sda));

extern void SetCamera5Pose(void *position, void *target, s32, s32, s32);
extern void SetCamera5Mode(s32, s32 mode);
extern void object_copy_vector_to_selected(void *vector);
extern void cam_set_state_rotation(void *rotation);
extern s32 hero_l18_set_move_state(s32 state, s32);

/* Starts the scene that the moby has chosen: it places the camera and stops the hero. */
void part_start_timed_sequence(Moby *moby)
{
    TimedSequence *sequence = moby->pvars;

    SetCamera5Pose(((Vec4 *)g_camera_pose_table)[sequence->scene],
                   ((Vec4 *)g_camera_pose_target_table)[sequence->scene], 1, 0, 0);
    SetCamera5Mode(2, g_camera_mode_table[sequence->scene]);
    object_copy_vector_to_selected(((Vec4 *)g_selected_object_vec_table)[sequence->scene]);
    cam_set_state_rotation(((Vec4 *)g_camera_rotation_table)[sequence->scene]);
    hero_l18_set_move_state(HERO_STATE_WATCHES, 1);
    sequence->frame = 1;
}

#include "common.h"
#include "pal_frames.h"
#include "pvars/damosel_group_trigger.h"
#include "structs/moby.h"
#include "enums/hero_state.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/camera.h"

/* part_start_timed_sequence_pal, the PAL copy of part_start_timed_sequence: the same C, where rename hero_l18_set_move_state becomes hero_l18_set_move_state_pal; scale *(s32 *)((char *)&g_camera_mode_table + (*(s16 *)(state + 0xAE) << 2)). */

extern s32 g_camera_pose_table __attribute__((sda));
extern s32 g_camera_pose_target_table __attribute__((sda));
extern s32 g_selected_object_vec_table __attribute__((sda));
extern s32 g_camera_rotation_table __attribute__((sda));
extern s32 g_camera_mode_table __attribute__((sda));

extern void SetCamera5Mode(s32 a0, s32 a1);
extern s32 hero_l18_set_move_state_pal(s32 a0, s32 a1);

/* Points the camera at a stored pose for the object and starts a timed camera mode (PAL: 50 Hz timings). */
void part_start_timed_sequence_pal(Moby *object) {
    DamoselGroupTriggerVars *state = object->pvars;

    SetCamera5Pose((char *)&g_camera_pose_table + (state->chosen << 4),
                (char *)&g_camera_pose_target_table + (state->chosen << 4), 1, 0, 0);
    SetCamera5Mode(2, PAL_FRAMES(*(s32 *)((char *)&g_camera_mode_table + (state->chosen << 2))));
    object_copy_vector_to_selected((char *)&g_selected_object_vec_table + (state->chosen << 4));
    cam_set_state_rotation((char *)&g_camera_rotation_table + (state->chosen << 4));
    hero_l18_set_move_state_pal(HERO_STATE_STAND_STILL, 1);
    state->is_active = 1;
}

#include "common.h"
#include "structs/moby.h"
#include "enums/hero_state.h"

/* The private data of the object, as far as this file uses it. */
typedef struct PartStartTimedSequenceVars {
    /* 0x00 */ u8 pad_00[0xAC];
    /* 0xAC */ s16 unk_AC;
    /* 0xAE */ s16 unk_AE;
} PartStartTimedSequenceVars;

/* func_PAL_L18_003FDF30, the PAL copy of func_L18_003F9E50: the same C, where rename func_L18_002E0070 becomes func_PAL_L18_002E01E0; scale *(s32 *)((char *)&D_L18_001B04E0 + (*(s16 *)(state + 0xAE) << 2)). */

extern s32 g_camera_pose_table __attribute__((sda));
extern s32 g_camera_pose_target_table __attribute__((sda));
extern s32 g_selected_object_vec_table __attribute__((sda));
extern s32 g_camera_rotation_table __attribute__((sda));
extern s32 g_camera_mode_table __attribute__((sda));

extern void SetCamera5Pose(char *a0, char *a1, s32 a2, s32 a3, s32 t0);
extern void SetCamera5Mode(s32 a0, s32 a1);
extern void object_copy_vector_to_selected(char *a0);
extern void cam_set_state_rotation(char *a0);
extern s32 hero_l18_set_move_state_pal(s32 a0, s32 a1);

/* Points the camera at a stored pose for the object and starts a timed camera mode (PAL: 50 Hz timings). */
void part_start_timed_sequence_pal(Moby *object) {
    PartStartTimedSequenceVars *state = object->pvars;

    SetCamera5Pose((char *)&g_camera_pose_table + (state->unk_AE << 4),
                (char *)&g_camera_pose_target_table + (state->unk_AE << 4), 1, 0, 0);
    SetCamera5Mode(2, (((int)(*(s32 *)((char *)&g_camera_mode_table + (state->unk_AE << 2))) * 5 + 2) / 6));
    object_copy_vector_to_selected((char *)&g_selected_object_vec_table + (state->unk_AE << 4));
    cam_set_state_rotation((char *)&g_camera_rotation_table + (state->unk_AE << 4));
    hero_l18_set_move_state_pal(HERO_STATE_STAND_STILL, 1);
    state->unk_AC = 1;
}

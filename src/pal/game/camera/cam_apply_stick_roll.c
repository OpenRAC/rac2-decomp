#include "common.h"
#include "structs/camera.h"
#include "game/math.h"
#include "vector_math.h"

extern CameraSystem g_camera_l00;
extern float g_camera_roll_scale __attribute__((sda));

/* Rolls the camera by an amount taken from the stick roll value (PAL: scaled for 50 Hz). */
void cam_apply_stick_roll_pal(float *roll) { char rotation[0x40]; float angle = *roll * 0.0003490659f * g_camera_roll_scale; vec_set_direction_with_complement(rotation, g_camera_l00.matrix[0], angle); quaternion_to_rotation_basis(rotation, rotation + 0x10); multiply_matrix3x3((char *)g_camera_l00.matrix[0], rotation + 0x10, g_camera_l00.matrix[0]); }

typedef struct { char pad[48]; } CamStickRollBlock2;
typedef struct { char pad[16]; } CamStickRollBlock;
extern char g_spherical_world_center_l00[] __attribute__((sda));
extern char g_camera_euler_angles __attribute__((sda));

/* Turns the camera to follow the player: builds a rotation from the current view and eases it, then folds it into the camera matrix (PAL: 50 Hz easing constants). */
void cam_update_follow_rotation_pal(char *ease_state, int use_fixed_angle)
{
    CamStickRollBlock2 new_rotation;
    CamStickRollBlock2 relative_basis;
    CamStickRollBlock2 euler_basis;
    CamStickRollBlock axis;
    CamStickRollBlock view_dir;
    float axis_length;

    FastVecSub((char *)&view_dir, g_camera_l00.pos, g_spherical_world_center_l00);
    vec_scale_to_length((char *)&view_dir, (char *)&view_dir, 1.0f);
    euler_rotation_basis((char *)&euler_basis, &g_camera_euler_angles);
    multiply_matrix3x3((char *)&relative_basis, g_camera_l00.matrix[0], (char *)&euler_basis);
    FastVecCross((char *)&axis, (char *)&relative_basis, (char *)&view_dir);
    axis_length = FastVecLength((char *)&axis) * 0.5f;
    if (use_fixed_angle != 0) {
        vec_set_direction_with_complement((char *)&axis, (char *)&axis, -axis_length);
    } else {
        math_approach_target_with_braking(ease_state, axis_length, 0.0008377582f,
                0.0008377582f,
                0.062831864f);
        vec_set_direction_with_complement((char *)&axis, (char *)&axis, -*(float *)ease_state);
    }
    quaternion_to_rotation_basis((char *)&axis, (char *)&new_rotation);
    multiply_matrix3x3((char *)g_camera_l00.matrix[0], (char *)&new_rotation, g_camera_l00.matrix[0]);
}

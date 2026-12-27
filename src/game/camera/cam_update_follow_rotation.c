#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "vector_math.h"
#include "game/math.h"

/* Family 8c659bbcffcd2ad3 -- 324 bytes, 27 level placements. */

typedef struct { char pad[48]; } CamFollowRotationBlock2;

typedef struct { char pad[16]; } CamFollowRotationBlock;

extern char g_spherical_world_center_l00[] __attribute__((sda));

extern CameraSystem g_camera_l00;

extern char g_camera_euler_angles __attribute__((sda));

/* Turns the camera to follow the player: builds a rotation from the current view and eases it, then folds it into the camera matrix. */
void cam_update_follow_rotation(char *easeState, int useFixedAngle)
{
    CamFollowRotationBlock2 finalRotation;
    CamFollowRotationBlock2 combined;
    CamFollowRotationBlock2 lookMatrix;
    CamFollowRotationBlock axis;
    CamFollowRotationBlock direction;
    float halfAngle;

    FastVecSub((char *)&direction, g_camera_l00.pos, g_spherical_world_center_l00);
    vec_scale_to_length((char *)&direction, (char *)&direction, 1.0f);
    euler_rotation_basis((char *)&lookMatrix, &g_camera_euler_angles);
    multiply_matrix3x3((char *)&combined, g_camera_l00.matrix[0], (char *)&lookMatrix);
    FastVecCross((char *)&axis, (char *)&combined, (char *)&direction);
    halfAngle = FastVecLength((char *)&axis) * 0.5f;
    if (useFixedAngle != 0) {
        vec_set_direction_with_complement((char *)&axis, (char *)&axis, -halfAngle);
    } else {
        math_approach_target_with_braking(easeState, halfAngle, DEG_PER_SEC(2),
                DEG_PER_SEC(2),
                PER_SEC(DEG(180)));
        vec_set_direction_with_complement((char *)&axis, (char *)&axis, -*(float *)easeState);
    }
    quaternion_to_rotation_basis((char *)&axis, (char *)&finalRotation);
    multiply_matrix3x3((char *)g_camera_l00.matrix[0], (char *)&finalRotation, g_camera_l00.matrix[0]);
}

extern float g_camera_roll_scale __attribute__((sda));
/* Rolls the camera by an amount taken from the stick roll value. */
void cam_apply_roll(float *roll) { char rotation[0x40]; float angle = *roll * DEG_PER_SEC(1) * g_camera_roll_scale; vec_set_direction_with_complement(rotation, g_camera_l00.matrix[0], angle); quaternion_to_rotation_basis(rotation, rotation + 0x10); multiply_matrix3x3((char *)g_camera_l00.matrix[0], rotation + 0x10, g_camera_l00.matrix[0]); }

extern int g_modal_distance_l00 __attribute__((sda));

/* Moves the camera direction by the given offset and re-normalizes it. */
void cam_offset_direction(char *offset)
{
    FastVecSub((char *)g_camera_l00.pos, g_camera_l00.pos, g_spherical_world_center_l00);
    FastVecAdd((char *)g_camera_l00.pos, g_camera_l00.pos, offset);
    vec_scale_to_length((char *)g_camera_l00.pos, g_camera_l00.pos, (float)g_modal_distance_l00);
    FastVecAdd((char *)g_camera_l00.pos, g_camera_l00.pos, g_spherical_world_center_l00);
}

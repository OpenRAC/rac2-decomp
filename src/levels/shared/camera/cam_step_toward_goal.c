#include "common.h"
#include "units.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

/* cam_step_toward_goal reads its tuning floats through $gp, so it needs the small-data
   profile (-G8, from this file's name); the gate word is read with an absolute
   address, hence its incomplete-array declaration. */

extern void vec_spherical_to_vector(char *, char *, char *);
extern int g_spherical_world_l00[] MACRO_ADDR;
extern float g_cam_step_scale_a __attribute__((sda));
extern float g_cam_step_scale_b __attribute__((sda));
extern float g_cam_step_rotation_degrees __attribute__((sda));

/* Steps the object's five parameters at +0x50..+0x60 towards the state's targets through
   two per-parameter helpers (the first target adjusted by the focus block's +0x18), then
   steps the focus block's three floats unless the state's flag at +0x9C asks for a
   straight 16-byte copy. When the gate word is set and the focus has an attached owner
   (+0x44), the object's position at +0x30 is built from the owner's position and two
   scaled rows of its basis, the owner's basis rows (+0xC0..+0xE0) are copied into the
   object and its first and third rows are turned about the second by the tuning angle
   (degrees); otherwise the position comes from a helper and the orientation from three
   angles through a matrix. */
/* Moves the camera a little each frame towards its goal values, then works out its position and facing. */
void cam_step_toward_goal(char *object)
{
    char scaled0[16] __attribute__((aligned(16)));
    char scaled1[16] __attribute__((aligned(16)));
    char rotation[16] __attribute__((aligned(16)));
    char matrix[64] __attribute__((aligned(16)));
    OrbitCameraState *state = *(char **)(object + 0x70);
    OrbitCameraOrigin *focus = &state->origin;

    *(float *)(object + 0x50) = math_step_spring_damper_stored(state, *(float *)(object + 0x50),
        FastAddRotations(focus->rot[2], state->goal[0]),
        state->stiffness[0], state->damping[0], state->max_speed[0]);
    *(float *)(object + 0x54) = math_step_spring_damper_stored(&state->vel[1], *(float *)(object + 0x54),
        state->goal[1], state->stiffness[1], state->damping[1],
        state->max_speed[1]);
    *(float *)(object + 0x58) = math_step_spring_damper_clamped(&state->vel[2], *(float *)(object + 0x58),
        state->goal[2], state->stiffness[2], state->damping[2],
        state->max_speed[2]);
    *(float *)(object + 0x5C) = math_step_spring_damper_stored(&state->vel[3], *(float *)(object + 0x5C),
        state->goal[3], state->stiffness[3], state->damping[3],
        state->max_speed[3]);
    *(float *)(object + 0x60) = math_step_spring_damper_stored(&state->vel[4], *(float *)(object + 0x60),
        state->goal[4], state->stiffness[4], state->damping[4],
        state->max_speed[4]);
    if (state->origin_snap == 0) {
        state->origin.pos[0] = math_step_spring_damper_clamped(state->origin_vel, state->origin.pos[0],
            state->origin_goal[0], state->origin_stiffness, state->origin_damping,
            state->origin_max_speed);
        focus->pos[1] = math_step_spring_damper_clamped(&state->origin_vel[1], focus->pos[1],
            state->origin_goal[1], state->origin_stiffness, state->origin_damping,
            state->origin_max_speed);
        focus->pos[2] = math_step_spring_damper_clamped(&state->origin_vel[2], focus->pos[2],
            state->origin_goal[2], state->origin_stiffness, state->origin_damping,
            state->origin_max_speed);
    } else {
        qcopy_nc(focus, state->origin_goal);
    }
    if (g_spherical_world_l00[0] && *(char **)((u8 *)focus + 0x44)) {
        char *owner;

        FastVecScale(scaled0, *(char **)((u8 *)focus + 0x44) + 0xE0, g_cam_step_scale_a);
        FastVecAdd(object + 0x30, *(char **)((u8 *)focus + 0x44) + 0x10, scaled0);
        FastVecScale(scaled1, *(char **)((u8 *)focus + 0x44) + 0xC0, g_cam_step_scale_b);
        FastVecAdd(object + 0x30, object + 0x30, scaled1);
        owner = *(char **)((u8 *)focus + 0x44);
        qcopy(object, owner + 0xC0);
        qcopy(object + 0x10, owner + 0xD0);
        qcopy(object + 0x20, owner + 0xE0);
        math_build_axis_angle_quat(rotation, object + 0x10, g_cam_step_rotation_degrees * DEG(1));
        vec_rotate_by_quaternion(object, object, rotation);
        vec_rotate_by_quaternion(object + 0x20, object + 0x20, rotation);
    } else {
        vec_spherical_to_vector(object + 0x30, object + 0x50, focus);
        *(float *)(object + 0x40) = state->roll;
        *(float *)(object + 0x44) = FastAddRotations(*(float *)(object + 0x54),
                                                  *(float *)(object + 0x5C));
        *(float *)(object + 0x48) = FastAddRotations(3.1415927f, *(float *)(object + 0x50));
        *(float *)(object + 0x48) = FastAddRotations(*(float *)(object + 0x48),
                                                  *(float *)(object + 0x60));
        euler_to_matrix(matrix, object + 0x40);
        copy_matrix3x4(object, matrix);
    }
}

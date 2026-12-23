#include "common.h"
typedef struct {float v[4];} Vec;
typedef struct {Vec basis[3]; Vec pos;} Camera;
typedef struct {float yaw,pitch,dist; int frames_left; float inv_frames; int frames; char pad[8]; Vec fwd,up,rot,pos,saved_rot;} CamBlendOrbit;
extern unsigned char g_camera_mode_state[];
extern char g_hero_state[];
extern Vec g_hero_position[], g_camera_eye_state[], g_camera_basis_vectors[], g_hero_state_block[];
extern float math_cosine_blend(float,float,float);
extern void FastVecCross(void*,void*,void*);
extern void cam_compute_aim_angles(float*,void*,void*,void*,void*,void*);
extern void vec_scale_to_length(void*,void*,float);
extern float fast_subtract_rotations(float,float), FastAddRotations(float,float);
extern void math_apply_axis_rotation_to_quat(void*,void*,void*,float);
extern void FastVecScale(void*,void*,float), FastVecSub(void*,void*,void*);
extern float FastVecDot(void*,void*), FastVecLength(void*), math_fast_angle_helper(float), math_fabs(float);
extern void math_build_axis_angle_quat(void*,void*,float), vec_rotate_by_quaternion(void*,void*,void*);
extern int math_fast_float_d(void*);
extern void quaternion_to_rotation_basis(void*,void*), mat_transform_via_copy(void*,void*), FastVecAdd(void*,void*,void*);
/* Adapted from RAC1 advance_alternate_camera_transition, GPL-3.0. */
/* Moves the camera around an orbit toward its goal each frame; returns 1 when the move is finished. */
int cam_advance_orbit_transition(Camera *goal, CamBlendOrbit *orbit) {
    Vec goal_orbit;
    Vec fwd;
    Vec side;
    Vec up;
    Vec target;
    Vec pos;
    Vec diff;
    Vec proj;
    Vec axes[3];
    Vec new_x_axis;
    Vec new_y_axis;
    Vec tmp_quat;
    Vec temp_rot;
    float blend;
    float dyaw;
    float dpitch;
    float yaw;
    float yaw_step;
    float sign;
    float pitch_sign;
    float dot;
    char *hero;

    if (orbit->frames_left <= 0) {
        return 1;
    }
    blend = 1.0f / math_cosine_blend(1.0f, (float)orbit->frames, (float)orbit->frames_left * orbit->inv_frames);
    if (g_camera_mode_state[2] == 2) {
        qcopy(&target, g_hero_position);
        qcopy(&fwd, &orbit->fwd);
        qcopy(&up, &orbit->up);
        FastVecCross(&side, &fwd, &up);
        cam_compute_aim_angles(goal_orbit.v, &goal->pos, &target, &fwd, &side, &up);
    } else {
        qcopy(&target, &goal->pos);
        hero = g_hero_state;
        vec_scale_to_length(&fwd, *(char **)(hero + 0x2290) + 0xC0, 1.0f);
        vec_scale_to_length(&up, *(char **)(hero + 0x2290) + 0xE0, 1.0f);
        goal_orbit.v[2] = 0.0f;
        goal_orbit.v[1] = 0.0f;
        goal_orbit.v[0] = 3.1415927f;
    }
    dyaw = fast_subtract_rotations(goal_orbit.v[0], orbit->yaw);
    orbit->yaw = FastAddRotations(orbit->yaw, dyaw * blend);
    dpitch = fast_subtract_rotations(goal_orbit.v[1], orbit->pitch);
    orbit->pitch = FastAddRotations(orbit->pitch, dpitch * blend);
    orbit->dist = orbit->dist + (goal_orbit.v[2] - orbit->dist) * blend;
    vec_scale_to_length(&pos, &fwd, orbit->dist);
    math_apply_axis_rotation_to_quat(&pos, &pos, &up, orbit->yaw);
    FastVecCross(&side, &pos, &up);
    vec_scale_to_length(&side, &side, 1.0f);
    math_apply_axis_rotation_to_quat(&pos, &pos, &side, orbit->pitch);
    FastVecAdd(&orbit->pos, &target, &pos);
    qcopy(g_camera_eye_state, &orbit->pos);
    quaternion_to_rotation_basis(&orbit->rot, axes);
    dot = FastVecDot(&axes[2], goal);
    FastVecScale(&proj, &axes[2], dot);
    FastVecSub(&diff, goal, &proj);
    yaw = 1.57079637f - math_fast_angle_helper(FastVecDot(&axes[0], &diff) / FastVecLength(&diff));
    sign = -1.0f;
    if (FastVecDot(&diff, &axes[1]) >= 0.0f) {
        sign = 1.0f;
    }
    yaw = yaw * sign;
    if (math_fabs(dyaw) > 1.5707965f
        && ((dyaw >= 0.0f && sign < 0.0f) || (dyaw < 0.0f && sign >= 0.0f))) {
        if (yaw < 0.0f) {
            yaw += 6.283186f;
        } else {
            yaw -= 6.283186f;
        }
    }
    yaw_step = yaw * blend;
    if (math_fabs(yaw_step) < 1e-5f) {
        qcopy(&new_x_axis, &axes[0]);
        qcopy(&new_y_axis, &axes[1]);
    } else {
        math_build_axis_angle_quat(&tmp_quat, &axes[2], yaw_step);
        vec_rotate_by_quaternion(&new_x_axis, &axes[0], &tmp_quat);
        vec_rotate_by_quaternion(&new_y_axis, &axes[1], &tmp_quat);
    }
    if (math_fabs(yaw) < 1e-5f) {
        qcopy(&tmp_quat, &axes[0]);
    } else {
        math_build_axis_angle_quat(&temp_rot, &axes[2], yaw);
        vec_rotate_by_quaternion(&tmp_quat, &axes[0], &temp_rot);
    }
    yaw = 1.57079637f - math_fast_angle_helper(FastVecDot(&tmp_quat, goal));
    dot = FastVecDot(&tmp_quat, &goal->basis[2]);
    pitch_sign = -1.0f;
    if (dot >= 0.0f) {
        pitch_sign = 1.0f;
    }
    yaw *= pitch_sign;
    math_apply_axis_rotation_to_quat(&new_x_axis, &new_x_axis, &new_y_axis, yaw * blend);
    vec_scale_to_length(&g_camera_basis_vectors[0], &new_x_axis, 1.0f);
    FastVecCross(&g_camera_basis_vectors[1], &g_camera_basis_vectors[0], g_hero_state_block);
    vec_scale_to_length(&g_camera_basis_vectors[1], &g_camera_basis_vectors[1], -1.0f);
    FastVecCross(&g_camera_basis_vectors[2], &g_camera_basis_vectors[1], &g_camera_basis_vectors[0]);
    mat_transform_via_copy(&orbit->saved_rot, g_camera_basis_vectors);
    mat_transform_via_copy(&orbit->rot, g_camera_basis_vectors);
    math_fast_float_d(&orbit->frames_left);
    return 0;
}

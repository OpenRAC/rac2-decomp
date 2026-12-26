#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "structs/pad.h"

typedef struct { float f[4]; } __attribute__((aligned(16))) V;
extern PadState g_pad_state;
typedef struct { u8 pad[0x290]; short phase; } CamGlobal;
extern CamGlobal D_L00_001B8C80_1;
extern char *g_camera_def_table;
extern int g_effects_volume[] __attribute__((sda));
extern int g_hero_height_zone_active __attribute__((sda));
extern float g_cam_aligned_speed_min __attribute__((sda));
extern float g_zoom_fov_value_a __attribute__((sda));
extern float g_zoom_fov_value_b __attribute__((sda));
extern float g_zoom_fov_value_c __attribute__((sda));
extern float g_zoom_fov_value_d __attribute__((sda));
void cam_build_aim_from_hero(void *);
void vec_scale_to_length(void *,void *,float);
void FastVecCross(void *,void *,void *);
void FastVecAdd(void *,void *,void *);
float IntToFloat(int);
float math_fabs(float);
float math_step_spring_damper_clamped(float,float,float,float,float,float *);
void math_apply_axis_rotation_to_quat(void *,void *,void *,float);
float FastAddRotations(float,float);
float fast_subtract_rotations(float,float);
int coll_test_point(void *,int,void *,float);

/* Adapted from RAC1 update_hero_aligned_camera_from_input, camera_modes_and_scripts.c. */
/* Turns the aligned camera left, right, up and down from the control stick and keeps it from tilting too far. */
void cam_aligned_update_from_input(Camera *camera) {
    V up;
    V side;
    V d;
    FirstPersonCameraState *state;
    float stick, turn, speed;
    char *params = *(char **)(g_camera_def_table + camera->def_index * 0x20 + 0x1C);
    state = camera->state_buf;
    cam_build_aim_from_hero(camera);
    vec_scale_to_length(&up, g_hero.moby->rot_rows[2], 1.0f);
    if (D_L00_001B8C80_1.phase == 0 && g_hero.hide_hero == 0) g_hero.hide_hero = 1;
    stick = -g_pad_state.analog[2];
    if (stick == 0.0f) stick = -g_pad_state.analog[0];
    if (stick == 0.0f) stick = IntToFloat((g_pad_state.held >> 15) & 1);
    if (stick == 0.0f) stick = -IntToFloat((g_pad_state.held >> 13) & 1);
    if (*(short *)(params + 0x26)) stick = 0.0f;
    turn = math_fabs(state->yaw_input);
    speed = g_cam_aligned_speed_min + (g_zoom_fov_value_a - g_cam_aligned_speed_min) * turn;
    state->yaw_input = turn = math_step_spring_damper_clamped(state->yaw_input, stick, g_zoom_fov_value_b, g_zoom_fov_value_c, g_zoom_fov_value_d, &state->yaw_vel);
    if (turn != 0.0f) math_apply_axis_rotation_to_quat(camera, camera, &up, speed * turn);
    if (g_hero.motion.platform_carry[3] != 0.0f && g_hero.magnet_mode == 0 && g_hero_height_zone_active == 0)
        math_apply_axis_rotation_to_quat(camera, camera, &up, g_hero.motion.platform_carry[3]);
    stick = -g_pad_state.analog[3];
    if (stick == 0.0f) stick = -g_pad_state.analog[1];
    if (stick == 0.0f) stick = IntToFloat((g_pad_state.held >> 12) & 1);
    if (stick == 0.0f) stick = -IntToFloat((g_pad_state.held >> 14) & 1);
    if (D_L00_001B8C80_1.phase != 0 && g_hero.state.prev == HERO_STATE_RUN) stick = 0.0f;
    if (*(short *)(params + 0x26)) stick = 0.0f;
    if (g_effects_volume[1] == 0) stick = -stick;
    turn = math_fabs(state->pitch_input);
    speed = g_cam_aligned_speed_min + (g_zoom_fov_value_a - g_cam_aligned_speed_min) * turn;
    state->pitch_input = math_step_spring_damper_clamped(state->pitch_input, stick, g_zoom_fov_value_b, g_zoom_fov_value_c, g_zoom_fov_value_d, &state->pitch_vel);
    if (state->pitch_input != 0.0f) {
        float step, tilt, zero;
        FastVecCross(&side, camera, &up);
        step = speed * state->pitch_input;
        tilt = math_fabs(FastAddRotations(state->pitch, step));
        if (1.1170108318328857f < tilt && math_fabs(state->pitch) < tilt)
            step += -step * (fast_subtract_rotations(tilt, 1.1170108318328857f) * 2.86478853225708f);
        if (tilt >= 1.1152654886245728f && state->pitch > 0.0f)
            state->push = math_step_spring_damper_clamped(state->push, 0.5f, 0.005f, 0.2f, 0.0f, &state->push_vel);
        else
            state->push = math_step_spring_damper_clamped(state->push, 0.0f, 0.005f, 0.2f, 0.0f, &state->push_vel);
        zero = 0.0f;
        d.f[0] = camera->basis[0][0];
        d.f[1] = camera->basis[0][1];
        d.f[3] = zero;
        d.f[2] = zero;
        vec_scale_to_length(&d, &d, state->push);
        FastVecAdd(camera->pos, camera->pos, &d);
        if (coll_test_point(camera->pos, 0x12, g_hero.moby, 0.3f))
            state->push = math_step_spring_damper_clamped(state->push, zero, 0.005f, 0.2f, zero, &state->push_vel);
        tilt = FastAddRotations(state->pitch, step);
        if (math_fabs(tilt) > 1.4660767316818237f)
            { float limit = 1.4660767316818237f; if (!(zero < tilt)) limit = -1.4660767316818237f; step = fast_subtract_rotations(limit, state->pitch); }
        math_apply_axis_rotation_to_quat(camera, camera, &side, step);
        state->pitch = FastAddRotations(state->pitch, step);
    }
    vec_scale_to_length(camera, camera, 1.0f);
    FastVecCross(camera->basis[1], camera, &up);
    vec_scale_to_length(camera->basis[1], camera->basis[1], 1.0f);
    FastVecCross(camera->basis[2], camera->basis[1], camera);
    *(short *)(params + 0x26) = 0;
}

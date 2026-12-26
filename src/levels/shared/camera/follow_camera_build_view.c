#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"

extern char g_camera_move_state[] NOT_SDA;
extern float g_cam_vehicle_turn_divisor __attribute__((sda));

extern int FastDecTimer(void *timer);
extern void FastVecSub(void *out, void *a, void *b);
extern void lerp_vector(void *out, void *a, void *b, float t);
extern void FastVecScale(void *out, void *v, float k);
extern float FastVecDot(void *a, void *b);
extern void FastVecCross(void *out, void *a, void *b);
extern float FastVecLength(void *v);
extern void vec_scale_to_length(void *out, void *v, float length);
extern void math_apply_axis_rotation_to_quat(void *out, void *v, void *axis, float angle);
extern float math_step_spring_damper_clamped(void *state, float current, float goal, float a, float b, float c);
extern float math_step_spring_damper_stored(void *state, float current, float goal, float a, float b, float c);
extern float FastArcSin(float x);
extern float fast_arc_tan(float y, float x);
extern float fast_subtract_rotations(float a, float b);
extern float IntToFloat(int n);


/* Final placement of follow camera CAM's basis for the frame (RAC1: follow_camera_build_view).
   In target mode 0xB it looks along the hero; otherwise it builds the forward row from the
   target-to-eye direction with the view axis at +0x20 projected off, eases the orbit and eye
   heights, pitches by the smoothed look angle clamped to +-70 degrees, blends out the start-up
   timer and re-orthogonalises the right and up rows. */
void follow_camera_build_view(Camera *cam)
{
    CameraFollow *view;
    FollowCameraState *vars;
    FollowCameraTarget *follow;
    FollowCameraView *look_state;
    FollowCameraState *owner;
    FollowCameraOrbit *rates;
    char *right, *up, *work;
    float dot, flat_length, eye_height, height_drop, length, pitch, pitch_target, ratio, smoothed_pitch, up_speed, speed;
    float v0[4], v1[4], v2[4], v3[4], v4[4];

    view = g_camera_move_state;
    vars = cam->state_buf;
    follow = &vars->target;
    look_state = &vars->view;
    if (follow->mode == FOLLOW_CAMERA_FATAL_FALL) {
        FastVecSub(cam, g_hero.motion.body_center, cam->pos);
        right = cam->basis[1];
        vec_scale_to_length(cam, cam, 1.0f);
        up = cam->basis[2];
        FastDecTimer(look_state);
    } else {
        dot = FastVecDot(vars->target.look, view->up);
        FastVecScale(v0, view->up, dot);
        FastVecSub(v1, vars->target.look, v0);
        owner = cam->state_buf;
        rates = &owner->orbit;
        dot = FastVecDot(cam->pos, view->up);
        FastVecScale(v0, view->up, dot);
        FastVecSub(v2, cam->pos, v0);
        FastVecSub(v3, v1, v2);
        if (look_state->yaw_offset != 0.0f) {
            math_apply_axis_rotation_to_quat(v3, v3, view->up, look_state->yaw_offset);
        }
        flat_length = FastVecLength(v3);
        if (0.05f <= flat_length) {
            FastVecScale(cam, v3, 1.0f / flat_length);
        } else {
            dot = FastVecDot(cam, view->up);
            FastVecScale(v4, view->up, dot);
            FastVecSub(cam, cam, v4);
        }
        work = cam->basis[1];
        FastVecCross(work, cam, view->up);
        vec_scale_to_length(work, work, 1.0f);
        right = work;
        pitch_target = 0.0f;
        look_state->height = math_step_spring_damper_clamped(&look_state->height_vel, look_state->height, rates->height, 0.004f, 0.2f, 0.0f);
        up = cam->basis[2];
        eye_height = math_step_spring_damper_clamped(&look_state->look_height_vel, look_state->look_height, follow->look_height, 0.004f, 0.2f, 0.0f);
        height_drop = look_state->height - eye_height;
        look_state->look_height = eye_height;
        FastVecScale(v0, view->up, -FastVecDot(rates->eased_offset, view->up));
        FastVecSub(v0, v0, v3);
        work = (char *)v4;
        FastVecSub(work, cam->pos, v0);
        FastVecScale(v0, view->up, -height_drop);
        FastVecSub(work, work, v0);
        FastVecSub(v3, work, cam->pos);
        length = FastVecLength(v3);
        if (length != 0.0f) {
            pitch = FastVecDot(cam, v3);
            pitch = 1.5707964f - FastArcSin(pitch / length);
            FastVecCross(up, right, cam);
            if (FastVecDot(up, v3) < 0.0f) {
                pitch = -pitch;
            }
            up_speed = FastVecDot(rates, view->up);
            speed = FastVecLength(rates);
            if (g_hero.grounded_frames) {
                ratio = fast_arc_tan(speed, up_speed) / g_cam_vehicle_turn_divisor;
                if (ratio < -0.1f) {
                    ratio = -ratio;
                    if (0.5f < ratio) {
                        ratio = 1.0f - ratio;
                    }
                    ratio = ratio + ratio;
                    pitch_target = ratio * 0.2617994248867035f;
                }
            }
            smoothed_pitch = math_step_spring_damper_stored(&look_state->tilt_vel, look_state->tilt, pitch_target, look_state->tilt_stiffness, look_state->tilt_damping, 0.0f);
            look_state->tilt = smoothed_pitch;
            pitch = fast_subtract_rotations(pitch, smoothed_pitch);
            if (1.2217305898666382f < pitch) {
                pitch = 1.2217305898666382f;
            } else if (pitch < -1.2217305898666382f) {
                pitch = -1.2217305898666382f;
            }
            math_apply_axis_rotation_to_quat(cam, cam, right, pitch);
            vec_scale_to_length(cam, cam, 1.0f);
        }
    }
    if (*(short *)look_state != 0) {
        FastDecTimer(look_state);
        ratio = IntToFloat(*(short *)look_state);
        lerp_vector(cam, cam, cam->type_data, ratio * look_state->blend_rate);
        vec_scale_to_length(cam, cam, 1.0f);
    }
    FastVecCross(right, cam, view->up);
    vec_scale_to_length(right, right, 1.0f);
    FastVecCross(up, right, cam);
}

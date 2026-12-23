#include "common.h"

extern char g_camera_move_state[] NOT_SDA;
extern char g_hero_target_point[];
extern int g_controller_active NOT_SDA;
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
extern float math_fast_angle_helper(float x);
extern float mat_fast_helper_a(float y, float x);
extern float fast_subtract_rotations(float a, float b);
extern float IntToFloat(int n);

#define F(p, n) (*(float *)((char *)(p) + (n)))

/* Final placement of follow camera CAM's basis for the frame (RAC1: follow_camera_build_view).
   In target mode 0xB it looks along the hero; otherwise it builds the forward row from the
   target-to-eye direction with the view axis at +0x20 projected off, eases the orbit and eye
   heights, pitches by the smoothed look angle clamped to +-70 degrees, blends out the start-up
   timer and re-orthogonalises the right and up rows. */
void follow_camera_build_view(char *cam)
{
    char *view, *vars, *follow, *look_state, *owner, *rates, *right, *up, *work;
    float dot, flat_length, eye_height, height_drop, length, pitch, pitch_target, ratio, smoothed_pitch, up_speed, speed;
    float v0[4], v1[4], v2[4], v3[4], v4[4];

    view = g_camera_move_state;
    vars = *(char **)(cam + 0x70);
    follow = vars + 0x60;
    look_state = vars + 0x20;
    if (*(unsigned char *)(follow + 0xC4) == 0xB) {
        FastVecSub(cam, g_hero_target_point, cam + 0x30);
        right = cam + 0x10;
        vec_scale_to_length(cam, cam, 1.0f);
        up = cam + 0x20;
        FastDecTimer(look_state);
    } else {
        dot = FastVecDot(vars + 0xA0, view + 0x20);
        FastVecScale(v0, view + 0x20, dot);
        FastVecSub(v1, vars + 0xA0, v0);
        owner = *(char **)(cam + 0x70);
        rates = owner + 0x160;
        dot = FastVecDot(cam + 0x30, view + 0x20);
        FastVecScale(v0, view + 0x20, dot);
        FastVecSub(v2, cam + 0x30, v0);
        FastVecSub(v3, v1, v2);
        if (F(look_state, 0x28) != 0.0f) {
            math_apply_axis_rotation_to_quat(v3, v3, view + 0x20, F(look_state, 0x28));
        }
        flat_length = FastVecLength(v3);
        if (0.05f <= flat_length) {
            FastVecScale(cam, v3, 1.0f / flat_length);
        } else {
            dot = FastVecDot(cam, view + 0x20);
            FastVecScale(v4, view + 0x20, dot);
            FastVecSub(cam, cam, v4);
        }
        work = cam + 0x10;
        FastVecCross(work, cam, view + 0x20);
        vec_scale_to_length(work, work, 1.0f);
        right = work;
        pitch_target = 0.0f;
        F(look_state, 0x8) = math_step_spring_damper_clamped(look_state + 0x10, F(look_state, 0x8), F(rates, 0x30), 0.004f, 0.2f, 0.0f);
        up = cam + 0x20;
        eye_height = math_step_spring_damper_clamped(look_state + 0xC, F(look_state, 0x4), F(follow, 0xB0), 0.004f, 0.2f, 0.0f);
        height_drop = F(look_state, 0x8) - eye_height;
        F(look_state, 0x4) = eye_height;
        FastVecScale(v0, view + 0x20, -FastVecDot(rates + 0x10, view + 0x20));
        FastVecSub(v0, v0, v3);
        work = (char *)v4;
        FastVecSub(work, cam + 0x30, v0);
        FastVecScale(v0, view + 0x20, -height_drop);
        FastVecSub(work, work, v0);
        FastVecSub(v3, work, cam + 0x30);
        length = FastVecLength(v3);
        if (length != 0.0f) {
            pitch = FastVecDot(cam, v3);
            pitch = 1.5707964f - math_fast_angle_helper(pitch / length);
            FastVecCross(up, right, cam);
            if (FastVecDot(up, v3) < 0.0f) {
                pitch = -pitch;
            }
            up_speed = FastVecDot(rates, view + 0x20);
            speed = FastVecLength(rates);
            if (g_controller_active) {
                ratio = mat_fast_helper_a(speed, up_speed) / g_cam_vehicle_turn_divisor;
                if (ratio < -0.1f) {
                    ratio = -ratio;
                    if (0.5f < ratio) {
                        ratio = 1.0f - ratio;
                    }
                    ratio = ratio + ratio;
                    pitch_target = ratio * 0.2617994248867035f;
                }
            }
            smoothed_pitch = math_step_spring_damper_stored(look_state + 0x18, F(look_state, 0x14), pitch_target, F(look_state, 0x1C), F(look_state, 0x20), 0.0f);
            F(look_state, 0x14) = smoothed_pitch;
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
        lerp_vector(cam, cam, cam + 0x40, ratio * F(look_state, 0x24));
        vec_scale_to_length(cam, cam, 1.0f);
    }
    FastVecCross(right, cam, view + 0x20);
    vec_scale_to_length(right, right, 1.0f);
    FastVecCross(up, right, cam);
}

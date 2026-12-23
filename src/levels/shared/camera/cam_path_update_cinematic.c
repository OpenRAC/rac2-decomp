#include "common.h"

struct CamK_72D8 { int unused[4]; float vals[9]; };
struct CamKeys { char pad[0x60]; float vals[8]; int ids[8]; };
extern char *g_camera_def_table MACRO_ADDR;
extern float g_hero_scalar_transition_value MACRO_ADDR;
extern char *g_moby_array_base MACRO_ADDR;
extern char *g_launch_path_table[];
extern int g_cam_path_cinematic_flag MACRO_ADDR;
extern int g_cinematic_phase_flag MACRO_ADDR;
extern float g_fast_math_ratio;
extern char g_hud_float_params[];
extern char g_cam_follow_matrix[];
extern char g_hero_state_block[];
extern void func_L00_002D99A0(float);
extern int FloatToInt(float);
void matrix_mul_vec3(void *,void *,void *);
void FastVecAdd(void *,void *,void *);
void FastVecSub(void *,void *,void *);
void FastVecScale(void *,void *,float);
void vec_scale_to_length(void *,void *,float);
void FastVecCross(void *,void *,void *);
float math_fast_sin_or_cos_b(float);
float math_fast_sin_or_cos_a(float);
void UpdateViewContext(void);
s32 hero_l00_set_move_state(int,int);
int Spline_AdvanceByDistance(void *,void *,int *,float *,float,int);
int FastDecTimer(void *);
float math_cosine_blend(float,float,float);
float fast_vec_dist(void *,void *);

/* Adapted from RAC1 Camera19_Update, rocket_and_path_camera.c. */
/* Runs a cinematic camera that moves along a path, fades in and out and changes zoom. When the path ends it hands the camera back. */
void cam_path_update_cinematic(char *camera) {
    float va[4];
    float v1[4];
    float v2[4];
    float v3[4];
    int aim_segment;
    float aim_progress;
    char *vars;
    char *follow;
    struct CamK_72D8 *k;
    char *settings;
    char *path;
    short phase;
    float t;

    vars = *(char **)(camera + 0x70);
    follow = vars + 0x40;
    k = (struct CamK_72D8 *)(vars + 0x58);
    settings = *(char **)(g_camera_def_table + *(short *)(camera + 0x84) * 0x20 + 0x1C);
    g_cinematic_phase_flag = 1;
    phase = *(short *)(follow + 0x14);

    /* Phases: 0 raises the fade (probably a screen fade) and then places the camera; 1 lowers it
       while following the path; 2 raises it again and hands control back; 3 is finished. */
    if (phase == 0) {
        char *path_points;
        char *aim_points;
        char *position;
        char *target_moby;
        float *offset;
        g_hero_scalar_transition_value += 0.05f;
        if (1.0f <= g_hero_scalar_transition_value) {
            path_points = g_launch_path_table[*(int *)(settings + 0x20)];
            aim_points = g_launch_path_table[*(int *)(settings + 0x24)];
            position = camera + 0x30;
            g_hero_scalar_transition_value = 1.0f;
            path_points = path_points + 0x10;
            g_cam_path_cinematic_flag = 1;
            *(short *)(follow + 0x14) = 1;
            qcopy(position, path_points);
            if (*(int *)(settings + 0x28) >= 0) {
                target_moby = g_moby_array_base + (*(int *)(settings + 0x28) << 8);
                offset = (float *)(settings + 0x2C);
                v1[0] = offset[0];
                v1[1] = offset[1];
                v1[2] = offset[2];
                v1[3] = 0.0f;
                matrix_mul_vec3(v1, v1, g_cam_follow_matrix);
                FastVecAdd(v2, target_moby + 0x10, v1);
                FastVecSub(va, v2, position);
            } else {
                FastVecSub(va, aim_points + 0x10, position);
            }
            FastVecScale(v1, g_hero_state_block, -1.0f);
            vec_scale_to_length(camera, va, 1.0f);
            FastVecCross(camera + 0x10, camera, v1);
            vec_scale_to_length(camera + 0x10, camera + 0x10, 1.0f);
            FastVecCross(camera + 0x20, camera + 0x10, camera);
        }
        return;
    }
    if (phase == 2) {
        float x;
        float sine;
        float cosine;
        g_hero_scalar_transition_value += 0.05f;
        if (1.0f <= g_hero_scalar_transition_value) {
            *(short *)(follow + 0x14) = 3;
            g_hero_scalar_transition_value = 1.0f;
            x = k->vals[8] * 0.5f;
            sine = math_fast_sin_or_cos_b(x);
            cosine = math_fast_sin_or_cos_a(x); g_fast_math_ratio = sine / cosine;
            UpdateViewContext();
            *(unsigned char *)(settings + 0x39) = 1;
            func_L00_002D99A0(15.0f);
            *(short *)(camera + 0x7E) = 4;
            g_cam_path_cinematic_flag = 0;
            if (*(int *)(settings + 0x4C) == 0) {
                hero_l00_set_move_state(0, 1);
            }
        }
        if (*(int *)(settings + 0x40) == 0) {
            return;
        }
    } else if (phase == 3) {
        return;
    } else {
        g_hero_scalar_transition_value -= 0.05f;
        if (g_hero_scalar_transition_value < 0.0f) {
            g_hero_scalar_transition_value = 0.0f;
        }
    }

    {
        float step;
        float travelled;
        int path_done;
        int i;
        struct CamKeys *fov_keys;

        path = g_launch_path_table[*(int *)(settings + 0x20)];
        qcopy(va, (camera + 0x30));
        path_done = Spline_AdvanceByDistance(path, (camera + 0x30), (int *)follow, (float *)(follow + 4), *(float *)(settings + 0x3C) * 0.01666666753590107f, 0);
        if (*(short *)(follow + 0x16) != 0) {
            if (FastDecTimer(follow + 0x16) != 0) {
                path_done = 1;
            } else if (*(int *)(settings + 0x40) != 0) {
                short frames_left = *(short *)(follow + 0x16);
                if (frames_left < FloatToInt(20.0f)) {
                    path_done = 1;
                }
            }
        }
        if (*(unsigned char *)(settings + 0x39) != 0) {
            path_done = 1;
        }
        if (path_done != 0) {
            *(short *)(follow + 0x14) = 2;
            if (*(int *)(settings + 0x40) == 0) {
                return;
            }
        }
        fov_keys = (struct CamKeys *)settings;
        i = 0;
        while (i < 7 && fov_keys->ids[i] >= 0 && fov_keys->ids[i + 1] >= 0) {
            if (*(int *)follow >= fov_keys->ids[i] && *(int *)follow < fov_keys->ids[i + 1]) {
                char *view_params;
                float distance_into_span = 0.0f;
                float segment_progress = *(float *)(follow + 4);
                float span_length;
                float fov_degrees;
                float half_fov;
                float sine;
                float cosine;
                int j;
                int j2;
                for (j = fov_keys->ids[i]; j < *(int *)follow; j++) {
                    distance_into_span = distance_into_span + *(float *)(path + j * 16 + 0x1C);
                }
                span_length = distance_into_span;
                distance_into_span = distance_into_span + segment_progress;
                for (j2 = *(int *)follow; j2 < fov_keys->ids[i + 1]; j2++) {
                    span_length = span_length + *(float *)(path + j2 * 16 + 0x1C);
                }
                fov_degrees = math_cosine_blend(fov_keys->vals[i], fov_keys->vals[i + 1], distance_into_span / span_length);
                half_fov = fov_degrees * 0.00872664712369442f;
                sine = math_fast_sin_or_cos_b(half_fov);
                cosine = math_fast_sin_or_cos_a(half_fov); view_params = g_hud_float_params; *(float *)(view_params + 0xB0) = sine / cosine;
                UpdateViewContext();
            }
            i++;
        }
        step = fast_vec_dist(va, (camera + 0x30));
        travelled = *(float *)(follow + 0x10) + step;
        *(float *)(follow + 0x10) = travelled;
        if (*(int *)(settings + 0x28) >= 0) {
            char *followed_moby = g_moby_array_base + (*(int *)(settings + 0x28) << 8);
            float *offset = (float *)(settings + 0x2C);
            v2[0] = offset[0];
            v2[1] = offset[1];
            v2[2] = offset[2];
            v2[3] = 0.0f;
            matrix_mul_vec3(v2, v2, g_cam_follow_matrix);
            FastVecAdd(v3, followed_moby + 0x10, v2);
            FastVecSub(v1, v3, (camera + 0x30));
        } else {
            char *aim_path;
            step = (travelled / *(float *)(follow + 8)) * *(float *)(follow + 0xC);
            aim_path = g_launch_path_table[*(int *)(settings + 0x24)];
            aim_segment = 0;
            aim_progress = 0.0f;
            Spline_AdvanceByDistance(aim_path, v2, &aim_segment, &aim_progress, step, 0);
            FastVecSub(v1, v2, (camera + 0x30));
        }
        FastVecScale(v2, g_hero_state_block, -1.0f);
        vec_scale_to_length(camera, v1, 1.0f);
        FastVecCross(camera + 0x10, camera, v2);
        vec_scale_to_length(camera + 0x10, camera + 0x10, 1.0f);
        FastVecCross(camera + 0x20, camera + 0x10, camera);
    }
}

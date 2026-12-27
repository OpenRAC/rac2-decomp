#include "common.h"
#include "structs/moby.h"
#include "structs/path.h"
#include "globals/view_params.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/camera.h"
#include "game/camera.h"
#include "vector_math.h"
/* cam_path_update_cinematic_pal, the PAL copy of cam_path_update_cinematic: the same C, where rename hero_set_move_state_l00 becomes hero_set_move_state_l00_pal; scale FloatToInt(20.0f); rename func_L00_002D99A0 becomes cam_set_transition_frames. */
#include "structs/hero.h"

typedef struct CamKeys { char pad[0x60]; float vals[8]; int ids[8]; } CamKeys;

extern CameraDef *g_camera_defs_l00 MACRO_ADDR;
extern float g_black_fade_l00 MACRO_ADDR;
extern Moby *g_moby_pool_start_l00 MACRO_ADDR;
extern LevelPath *g_paths_l00[];
extern int g_cutscene_active_flag_l00 MACRO_ADDR;
extern int g_cinematic_phase_flag MACRO_ADDR;
extern float g_fov_tangent_l00;
extern ViewParams g_view_params_l00;
extern CameraSystem g_camera_l00;
void matrix_mul_vec3(void *,void *,void *);
void FastVecAdd(void *,void *,void *);
void FastVecSub(void *,void *,void *);
void FastVecScale(void *,void *,float);
void vec_scale_to_length(void *,void *,float);
void FastVecCross(void *,void *,void *);
float FastSin(float);
float FastCos(float);
void UpdateViewContext(void);
s32 hero_set_move_state_l00_pal(int,int);
int Spline_AdvanceByDistance(void *,void *,int *,float *,float,int);
int FastDecTimer(void *);
float math_cosine_blend(float,float,float);
float fast_vec_dist(void *,void *);

/* Adapted from RAC1 Camera19_Update, rocket_and_path_camera.c. Runs the path camera with zoom: blends in,
   follows the spline with the zoom keys and aims at the look-at path or moby, then blends out. */
void cam_path_update_cinematic_pal(Camera *camera) {
    float va[4];
    float v1[4];
    float v2[4];
    float v3[4];
    int aim_segment;
    float aim_progress;
    char *vars;
    char *motion;
    PathCameraZoom *k;
    PathCameraInfo *settings;
    LevelPath *path;
    short phase;

    vars = camera->state_buf;
    motion = vars + 0x40;
    k = (PathCameraZoom *)(vars + 0x58);
    settings = g_camera_defs_l00[camera->def_index].info;
    g_cinematic_phase_flag = 1;
    phase = *(short *)(motion + 0x14);

    /* Phases: 0 raises the fade (probably a screen fade) and then places the camera; 1 lowers it
       while following the path; 2 raises it again and hands control back; 3 is finished. */
    if (phase == 0) {
        char *path_points;
        LevelPath *aim_points;
        char *position;
        Moby *target_moby;
        float *offset;
        g_black_fade_l00 += 0.05f;
        if (1.0f <= g_black_fade_l00) {
            path_points = g_paths_l00[settings->path];
            aim_points = g_paths_l00[settings->look_path];
            position = camera->pos;
            g_black_fade_l00 = 1.0f;
            path_points = path_points + 0x10;
            g_cutscene_active_flag_l00 = 1;
            *(short *)(motion + 0x14) = PATH_CAMERA_FLY;
            qcopy(position, path_points);
            if (settings->look_moby >= 0) {
                target_moby = &g_moby_pool_start_l00[settings->look_moby];
                offset = settings->look_offset;
                v1[0] = offset[0];
                v1[1] = offset[1];
                v1[2] = offset[2];
                v1[3] = 0.0f;
                matrix_mul_vec3(v1, v1, g_camera_l00.matrix[0]);
                FastVecAdd(v2, target_moby->position, v1);
                FastVecSub(va, v2, position);
            } else {
                FastVecSub(va, aim_points->points, position);
            }
            FastVecScale(v1, g_hero.gravity_dir, -1.0f);
            vec_scale_to_length(camera, va, 1.0f);
            FastVecCross(camera->basis[1], camera, v1);
            vec_scale_to_length(camera->basis[1], camera->basis[1], 1.0f);
            FastVecCross(camera->basis[2], camera->basis[1], camera);
        }
        return;
    }
    if (phase == 2) {
        float x;
        float sine;
        float cosine;
        g_black_fade_l00 += 0.05f;
        if (1.0f <= g_black_fade_l00) {
            *(short *)(motion + 0x14) = PATH_CAMERA_DONE;
            g_black_fade_l00 = 1.0f;
            x = k->fov[8] * 0.5f;
            sine = FastSin(x);
            cosine = FastCos(x); g_fov_tangent_l00 = sine / cosine;
            UpdateViewContext();
            settings->finished = 1;
            cam_set_transition_frames(12.0f);
            camera->transition_state = CAMERA_TRANSITION_CUT;
            g_cutscene_active_flag_l00 = 0;
            if (settings->keep_hero_state == 0) {
                hero_set_move_state_l00_pal(HERO_STATE_IDLE, 1);
            }
        }
        if (settings->move_in_fade == 0) {
            return;
        }
    } else if (phase == 3) {
        return;
    } else {
        g_black_fade_l00 -= 0.05f;
        if (g_black_fade_l00 < 0.0f) {
            g_black_fade_l00 = 0.0f;
        }
    }

    {
        float step;
        float travelled;
        int path_done;
        int i;
        CamKeys *fov_keys;

        path = (char *)g_paths_l00[settings->path];
        qcopy(va, ((char *)camera->pos));
        path_done = Spline_AdvanceByDistance(path, ((char *)camera->pos), (int *)motion, (float *)(motion + 4), settings->speed * PAL_SPEED(PER_SEC(1)), 0);
        if (*(short *)(motion + 0x16) != 0) {
            if (FastDecTimer(motion + 0x16) != 0) {
                path_done = 1;
            } else if (settings->move_in_fade != 0) {
                short s16 = *(short *)(motion + 0x16);
                if (s16 < PAL_FRAMES(FloatToInt(20.0f))) {
                    path_done = 1;
                }
            }
        }
        if (settings->finished != 0) {
            path_done = 1;
        }
        if (path_done != 0) {
            *(short *)(motion + 0x14) = PATH_CAMERA_FADE;
            if (settings->move_in_fade == 0) {
                return;
            }
        }
        fov_keys = (PathCameraInfo *)settings;
        i = 0;
        while (i < 7 && fov_keys->ids[i] >= 0 && fov_keys->ids[i + 1] >= 0) {
            if (*(int *)motion >= fov_keys->ids[i] && *(int *)motion < fov_keys->ids[i + 1]) {
                ViewParams *view_params;
                float distance_into_span = 0.0f;
                float segment_progress = *(float *)(motion + 4);
                float span_length;
                float fov_degrees;
                float half_fov;
                float sine;
                float cosine;
                int j;
                int j2;
                for (j = fov_keys->ids[i]; j < *(int *)motion; j++) {
                    distance_into_span = distance_into_span + path->points[j].w;
                }
                span_length = distance_into_span;
                distance_into_span = distance_into_span + segment_progress;
                for (j2 = *(int *)motion; j2 < fov_keys->ids[i + 1]; j2++) {
                    span_length = span_length + path->points[j2].w;
                }
                fov_degrees = math_cosine_blend(fov_keys->vals[i], fov_keys->vals[i + 1], distance_into_span / span_length);
                half_fov = fov_degrees * DEG_PER_SEC(30);
                sine = FastSin(half_fov);
                cosine = FastCos(half_fov); view_params = &g_view_params_l00; view_params->fov = sine / cosine;
                UpdateViewContext();
            }
            i++;
        }
        step = fast_vec_dist(va, ((char *)camera->pos));
        travelled = *(float *)(motion + 0x10) + step;
        *(float *)(motion + 0x10) = travelled;
        if (settings->look_moby >= 0) {
            Moby *target_moby = &g_moby_pool_start_l00[settings->look_moby];
            float *offset = settings->look_offset;
            v2[0] = offset[0];
            v2[1] = offset[1];
            v2[2] = offset[2];
            v2[3] = 0.0f;
            matrix_mul_vec3(v2, v2, g_camera_l00.matrix[0]);
            FastVecAdd(v3, target_moby->position, v2);
            FastVecSub(v1, v3, ((char *)camera->pos));
        } else {
            LevelPath *aim_path;
            step = (travelled / *(float *)(motion + 8)) * *(float *)(motion + 0xC);
            aim_path = (char *)g_paths_l00[settings->look_path];
            aim_segment = 0;
            aim_progress = 0.0f;
            Spline_AdvanceByDistance(aim_path, v2, &aim_segment, &aim_progress, step, 0);
            FastVecSub(v1, v2, camera->pos);
        }
        FastVecScale(v2, g_hero.gravity_dir, -1.0f);
        vec_scale_to_length(camera, v1, 1.0f);
        FastVecCross(camera->basis[1], camera, v2);
        vec_scale_to_length(camera->basis[1], camera->basis[1], 1.0f);
        FastVecCross(camera->basis[2], camera->basis[1], camera);
    }
}

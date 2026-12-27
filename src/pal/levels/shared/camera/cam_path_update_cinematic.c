#include "common.h"
#include "structs/moby.h"
#include "structs/path.h"
#include "globals/view_params.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/camera.h"
#include "game/camera.h"
#include "vector_math.h"
/* cam_path_update_cinematic_pal, the PAL copy of cam_path_update_cinematic: the same C, where rename hero_l00_set_move_state becomes hero_l00_set_move_state_pal; scale FloatToInt(20.0f); rename func_L00_002D99A0 becomes cam_set_transition_frames. */
#include "structs/hero.h"

typedef struct CamKeys { char pad[0x60]; float vals[8]; int ids[8]; } CamKeys;
extern char *g_camera_defs_l00 MACRO_ADDR;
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
s32 hero_l00_set_move_state_pal(int,int);
int Spline_AdvanceByDistance(void *,void *,int *,float *,float,int);
int FastDecTimer(void *);
float math_cosine_blend(float,float,float);
float fast_vec_dist(void *,void *);

/* Adapted from RAC1 Camera19_Update, rocket_and_path_camera.c. Runs the path camera with zoom: blends in,
   follows the spline with the zoom keys and aims at the look-at path or moby, then blends out. */
void cam_path_update_cinematic_pal(char *moby) {
    float va[4];
    float v1[4];
    float v2[4];
    float v3[4];
    int ia;
    float ib;
    char *vars;
    char *motion;
    PathCameraZoom *k;
    char *cam_def;
    LevelPath *path;
    short phase;
    float t;

    vars = *(char **)(moby + 0x70);
    motion = vars + 0x40;
    k = (PathCameraZoom *)(vars + 0x58);
    cam_def = *(char **)(g_camera_defs_l00 + *(short *)(moby + 0x84) * 0x20 + 0x1C);
    g_cinematic_phase_flag = 1;
    phase = *(short *)(motion + 0x14);

    if (phase == 0) {
        char *a;
        LevelPath *b;
        char *position;
        Moby *target_moby;
        float *look_offset;
        g_black_fade_l00 += 0.05f;
        if (1.0f <= g_black_fade_l00) {
            a = (char *)g_paths_l00[*(int *)(cam_def + 0x20)];
            b = (char *)g_paths_l00[*(int *)(cam_def + 0x24)];
            position = moby + 0x30;
            g_black_fade_l00 = 1.0f;
            a = a + 0x10;
            g_cutscene_active_flag_l00 = 1;
            *(short *)(motion + 0x14) = 1;
            qcopy(position, a);
            if (*(int *)(cam_def + 0x28) >= 0) {
                target_moby = &g_moby_pool_start_l00[*(int *)(cam_def + 0x28)];
                look_offset = (float *)(cam_def + 0x2C);
                v1[0] = look_offset[0];
                v1[1] = look_offset[1];
                v1[2] = look_offset[2];
                v1[3] = 0.0f;
                matrix_mul_vec3(v1, v1, g_camera_l00.matrix[0]);
                FastVecAdd(v2, target_moby->position, v1);
                FastVecSub(va, v2, position);
            } else {
                FastVecSub(va, b->points, position);
            }
            FastVecScale(v1, g_hero.gravity_dir, -1.0f);
            vec_scale_to_length(moby, va, 1.0f);
            FastVecCross(moby + 0x10, moby, v1);
            vec_scale_to_length(moby + 0x10, moby + 0x10, 1.0f);
            FastVecCross(moby + 0x20, moby + 0x10, moby);
        }
        return;
    }
    if (phase == 2) {
        float x;
        float aa;
        float bb;
        g_black_fade_l00 += 0.05f;
        if (1.0f <= g_black_fade_l00) {
            *(short *)(motion + 0x14) = 3;
            g_black_fade_l00 = 1.0f;
            x = k->fov[8] * 0.5f;
            aa = FastSin(x);
            bb = FastCos(x); g_fov_tangent_l00 = aa / bb;
            UpdateViewContext();
            *(unsigned char *)(cam_def + 0x39) = 1;
            cam_set_transition_frames(12.0f);
            *(short *)(moby + 0x7E) = 4;
            g_cutscene_active_flag_l00 = 0;
            if (*(int *)(cam_def + 0x4C) == 0) {
                hero_l00_set_move_state_pal(HERO_STATE_IDLE, 1);
            }
        }
        if (*(int *)(cam_def + 0x40) == 0) {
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
        float d;
        float travelled;
        int finished;
        int i;
        CamKeys *keys;

        path = (char *)g_paths_l00[*(int *)(cam_def + 0x20)];
        qcopy(va, (moby + 0x30));
        finished = Spline_AdvanceByDistance(path, (moby + 0x30), (int *)motion, (float *)(motion + 4), *(float *)(cam_def + 0x3C) * PAL_SPEED(PER_SEC(1)), 0);
        if (*(short *)(motion + 0x16) != 0) {
            if (FastDecTimer(motion + 0x16) != 0) {
                finished = 1;
            } else if (*(int *)(cam_def + 0x40) != 0) {
                short s16 = *(short *)(motion + 0x16);
                if (s16 < PAL_FRAMES(FloatToInt(20.0f))) {
                    finished = 1;
                }
            }
        }
        if (*(unsigned char *)(cam_def + 0x39) != 0) {
            finished = 1;
        }
        if (finished != 0) {
            *(short *)(motion + 0x14) = 2;
            if (*(int *)(cam_def + 0x40) == 0) {
                return;
            }
        }
        keys = (CamKeys *)cam_def;
        i = 0;
        while (i < 7 && keys->ids[i] >= 0 && keys->ids[i + 1] >= 0) {
            if (*(int *)motion >= keys->ids[i] && *(int *)motion < keys->ids[i + 1]) {
                ViewParams *cam;
                float sum = 0.0f;
                float fv = *(float *)(motion + 4);
                float total;
                float r;
                float m;
                float aa;
                float bb;
                int j;
                int j2;
                for (j = keys->ids[i]; j < *(int *)motion; j++) {
                    sum = sum + path->points[j].w;
                }
                total = sum;
                sum = sum + fv;
                for (j2 = *(int *)motion; j2 < keys->ids[i + 1]; j2++) {
                    total = total + path->points[j2].w;
                }
                r = math_cosine_blend(keys->vals[i], keys->vals[i + 1], sum / total);
                m = r * DEG_PER_SEC(30);
                aa = FastSin(m);
                bb = FastCos(m); cam = &g_view_params_l00; cam->fov = aa / bb;
                UpdateViewContext();
            }
            i++;
        }
        d = fast_vec_dist(va, (moby + 0x30));
        travelled = *(float *)(motion + 0x10) + d;
        *(float *)(motion + 0x10) = travelled;
        if (*(int *)(cam_def + 0x28) >= 0) {
            Moby *target_moby = &g_moby_pool_start_l00[*(int *)(cam_def + 0x28)];
            float *look_offset = (float *)(cam_def + 0x2C);
            v2[0] = look_offset[0];
            v2[1] = look_offset[1];
            v2[2] = look_offset[2];
            v2[3] = 0.0f;
            matrix_mul_vec3(v2, v2, g_camera_l00.matrix[0]);
            FastVecAdd(v3, target_moby->position, v2);
            FastVecSub(v1, v3, (moby + 0x30));
        } else {
            LevelPath *h;
            d = (travelled / *(float *)(motion + 8)) * *(float *)(motion + 0xC);
            h = (char *)g_paths_l00[*(int *)(cam_def + 0x24)];
            ia = 0;
            ib = 0.0f;
            Spline_AdvanceByDistance(h, v2, &ia, &ib, d, 0);
            FastVecSub(v1, v2, (moby + 0x30));
        }
        FastVecScale(v2, g_hero.gravity_dir, -1.0f);
        vec_scale_to_length(moby, v1, 1.0f);
        FastVecCross(moby + 0x10, moby, v2);
        vec_scale_to_length(moby + 0x10, moby + 0x10, 1.0f);
        FastVecCross(moby + 0x20, moby + 0x10, moby);
    }
}

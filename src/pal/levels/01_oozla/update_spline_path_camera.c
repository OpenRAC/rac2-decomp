/* UpdateSplinePathCamera_pal, the PAL copy of UpdateSplinePathCamera: the same C, where 0.016666668f becomes
   0.020000001f; SetHeroMoveState becomes SetHeroMoveState_pal. */
#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/camera.h"
#include "game/math.h"
typedef float RouteVector[4] __attribute__((aligned(16)));
typedef struct { int segment; float distance; float length; float scale; float travelled; short started; short stop; } PathMotion;
extern CameraDef *g_camera_defs_l01;
extern LevelPath *g_paths_l01[];
extern Moby *g_moby_pool_start_l01;
extern CameraSystem g_camera_l01;
extern int g_cutscene_active_flag_l01;
extern int g_camera_lock_flag_gp SDATA(D_L01_001B1FA8);
extern s32 SetHeroMoveState_pal(int, int);

/* Moves a spline-path camera along its path each frame, steering it at a target or a look path, and ends the shot when the path is done (PAL: 50 Hz speed). */
void UpdateSplinePathCamera_pal(Camera *camera)
{
    RouteVector old, up, direction, target;
    unsigned char *camera_vars = camera->state_buf;
    PathCameraInfo *config = g_camera_defs_l01[camera->def_index].info;
    PathMotion *motion = (PathMotion *)(camera_vars + 0x40);
    LevelPath *path;
    PathCameraZoom *keys = (PathCameraZoom *)(camera_vars + 0x58);
    int done, i, j, k, target_index, local_segment;
    float span_travelled, span_length, local_distance;
    if (!motion->started) {
        LevelPath *start = g_paths_l01[config->path];
        LevelPath *look = g_paths_l01[config->look_path];
        if (config->is_cutscene) g_cutscene_active_flag_l01 = 1;
        motion->started = 1;
        qcopy(camera->pos, start->points);
        target_index = config->look_moby;
        if (target_index >= 0) {
            float *src = config->look_offset;
            Moby *entity = &g_moby_pool_start_l01[target_index];
            up[0] = src[0]; up[1] = src[1]; up[2] = src[2];
            up[3] = 0;
            matrix_mul_vec3(up, up, g_camera_l01.matrix[0]);
            FastVecAdd(direction, entity->position, up);
            FastVecSub(old, direction, camera->pos);
        } else FastVecSub(old, look->points, camera->pos);
        FastVecScale(up, g_hero.gravity_dir, -1.0f);
        vec_scale_to_length(camera, old, 1.0f);
        FastVecCross(camera->basis[1], camera, up);
        vec_scale_to_length(camera->basis[1], camera->basis[1], 1.0f);
        FastVecCross(camera->basis[2], camera->basis[1], camera);
        return;
    }
    path = g_paths_l01[config->path];
    qcopy(old, camera->pos);
    done = Spline_AdvanceByDistance(path, camera->pos, &motion->segment, camera_vars + 0x44, 0, config->speed * PAL_SPEED(PER_SEC(1)));
    if (motion->stop && FastDecTimer(camera_vars + 0x56)) done = 1;
    if (config->finished) done = 1;
    if (done) {
        config->finished = 1;
        cam_set_fov(0, CAM_FOV_SPRING, keys->old_fov, 0.005f, 0.2f, 0.0f);
        cam_set_transition_frames(4.0f);
        camera->transition_state = CAMERA_TRANSITION_CUT;
        if (config->is_cutscene) g_camera_lock_flag_gp = 0;
        SetHeroMoveState_pal(0, 1);
        return;
    }
    for (i = 0; i < 7 && keys->point[i] >= 0 && keys->point[i + 1] >= 0; ++i) {
        if (motion->segment >= keys->point[i] && motion->segment < keys->point[i + 1]) {
            span_travelled = 0;
            for (j = keys->point[i]; j < motion->segment; ++j) span_travelled += path->points[j].w;
            span_length = span_travelled;
            span_travelled += motion->distance;
            for (k = motion->segment; k < keys->point[i + 1]; ++k) span_length += path->points[k].w;
            cam_set_fov(0, CAM_FOV_SPRING, math_cosine_blend(keys->fov[i],
                keys->fov[i + 1], span_travelled / span_length) * DEG(1), 0.005f, 0.2f, 0);
        }
    }
    motion->travelled += fast_vec_dist(old, camera->pos);
    target_index = config->look_moby;
    if (target_index >= 0) {
        float *src = config->look_offset;
        Moby *entity = &g_moby_pool_start_l01[target_index];
        direction[0] = src[0]; direction[1] = src[1]; direction[2] = src[2];
        direction[3] = 0;
        matrix_mul_vec3(direction, direction, g_camera_l01.matrix[0]);
        FastVecAdd(target, entity->position, direction);
        FastVecSub(up, target, camera->pos);
    } else {
        float progress = motion->travelled / motion->length * motion->scale;
        local_segment = 0; local_distance = 0;
        Spline_AdvanceByDistance(g_paths_l01[config->look_path], direction, &local_segment, &local_distance, 0, progress);
        FastVecSub(up, direction, camera->pos);
    }
    FastVecScale(direction, g_hero.gravity_dir, -1.0f);
    vec_scale_to_length(camera, up, 1.0f);
    FastVecCross(camera->basis[1], camera, direction);
    vec_scale_to_length(camera->basis[1], camera->basis[1], 1.0f);
    FastVecCross(camera->basis[2], camera->basis[1], camera);
}

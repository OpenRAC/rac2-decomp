#include "common.h"
#include "structs/path.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/camera.h"
#include "game/camera.h"

/* Plays the resident message for the sub-object's state; states 2..4 and the
   out-of-range case repeat the default message in their own block. */

extern CameraDef *g_camera_defs_l13[] __attribute__((sda));
extern CameraSystem g_camera_l13;
extern LevelPath *g_paths_l13[];

/* Starts the path camera: copies the current camera view, measures the path segments and checks which way the player faces along the path. */
void cam_path_start(Camera *camera) {
    float projected[4] __attribute__((aligned(16)));
    float tangent[4] __attribute__((aligned(16)));
    float difference[4] __attribute__((aligned(16)));
    int segment;
    float fraction;
    Camera *source;
    RailCameraInfo *settings = g_camera_defs_l13[0][camera->def_index].info;
    source = g_camera_l13.previous;
    qcopy(camera->pos, source->pos);
    qcopy(camera, source);
    qcopy(camera->basis[1], source->basis[1]);
    qcopy(camera->basis[2], source->basis[2]);
    qcopy(camera->type_data, camera);
    if (settings->path >= 0) {
        LevelPath *path = g_paths_l13[settings->path];
        int i;
        for (i = 0; i < path->count; i++) {
            path->points[i].w = fast_vec_dist(&path->points[i], (Vec4A *)&path->points[(i + 1) % path->count]);
        }
    }
    settings->ahead = 0;
    if (settings->kind == 3) {
        LevelPath *path = g_paths_l13[settings->path];
        segment = 0;
        fraction = 0.0f;
        if (find_nearest_path_point(path, g_hero.motion.pos, projected, &segment, &fraction, 0, 20.0f, 1.0f, 0.0f)) {
            int count = path->count;
            int next = segment + 1;
            if (next >= count) next = count - 1;
            FastVecSub(tangent, &path->points[next], &path->points[segment]);
            if (FastVecLength(tangent) != 0.0f && next != segment) {
                vec_scale_to_length(tangent, tangent, 1.0f);
                FastVecSub(difference, camera->pos, g_hero.motion.pos);
                if (FastVecDot(difference, tangent) > 0.0f)
                    settings->ahead = 1;
            }
        }
    }
    cam_path_init(camera);
}

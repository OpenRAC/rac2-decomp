#include "common.h"
#include "structs/camera.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/explosion.h"
#include "structs/moby.h"
extern CameraSystem g_camera_l05;
extern void part_spawn_large_explosion_pal(void *, void *);

/* Creates a camera-facing burst, sets its lifetime and colors, and shakes
   the camera when a visible burst is nearby. */
char *moby_spawn_large_explosion_pal(void *pos, int shake, int c20, int c24, int c28,
                         int c2c, int c30, int unused, int c34, int mode,
                         int c38, float scale)
{
    float toward[4], up[4], sphere[4], camera_dir[4];
    Moby *moby = CreateMoby(MOBY_CLASS_EXPLOSION_2);
    ExplosionVars *state;

    if (moby) {
        state = moby->pvars;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->state = 0;
        qcopy(moby->position, pos);
        moby->position[3] = 1.0f;
        FastVecSub(toward, g_camera_l05.pos, moby->position);
        vec_scale_to_length(toward, toward, 1.0f);
        gravity_get_up_direction(moby->position, up, 1);
        qcopy(moby->rot_rows, toward);
        FastVecCross(moby->rot_rows[1], moby->rot_rows, up);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        state->life = 50;
        state->timer = 50;
        state->double_scale = scale + scale;
        state->quadruple_scale = scale * 4.0f;
        state->moon_rocks = c20;
        state->silvers = c24;
        state->molten_rocks = c28;
        state->clouds = c2c;
        state->lines = c30;
        state->has_shell = c34;
        state->has_flash = mode;
        state->extra = c38;
        state->scale = scale;
        state->has_distortion = 0;
        qcopy(sphere, moby->position);
        sphere[3] = scale * 3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            state->flash_frames = 8;
            state->flash_step = 0.125f;
            if (fast_vec_dist(pos, g_camera_l05.pos) < 48.0f && shake) {
                CameraSystem *mgr = &g_camera_l05;

                mgr->shake[0].frames_max = 0;
                mgr->shake[0].frames = 33;
                mgr->shake[0].amplitude = 0.075f;
            }
            if (state->has_distortion) {
                FastVecSub(camera_dir, moby->position, g_camera_l05.pos);
                vec_scale_to_length(camera_dir, camera_dir, 1.0f);
                if (1.5707964f - FastArcSin(FastVecDot(camera_dir, g_camera_l05.matrix[0])) < 0.45378566f)
                    state->has_distortion = 1;
                else
                    state->has_distortion = 0;
            }
        } else {
            state->flash_frames = 0;
            state->has_distortion = 0;
        }
        part_spawn_large_explosion_pal(moby, up);
    }
    return moby;
}

#include "common.h"
#include "units.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/explosion.h"
#include "structs/vector.h"
#include "structs/camera.h"
#include "pal_frames.h"

extern void part_spawn_explosion_burst_2_l00_pal(char *, char *);
extern CameraSystem g_camera_l00;

/* Creates an explosion effect (moby class 5021). It sets up the sizes and timers and shakes the camera when close (PAL: 50 Hz timings). */
char *explosion_spawn_pal(float scale, char *position, int shake_camera, int moon_rocks, int silvers, int molten_rocks, int clouds, int lines, int has_distortion, int has_shell, int control)
{
    VecQuad direction[1], up[1], sphere[1], difference[1];
    Moby *object = CreateMoby(MOBY_CLASS_EXPLOSION_3);
    ExplosionVars *state;
    Moby *self;
    char *camera;
    float angle;
    if (object != 0) {
        self = (Moby *)object;
        state = self->pvars;
        object->update_dist = 0xff;
        object->draw_dist = 0xff;
        object->state = 0;
        qcopy(object->position, position);
        object->position[3] = 1.0f;
        camera = (char *)g_camera_l00.pos;
        FastVecSub(direction, camera, object->position);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(object->position, up, 1);
        qcopy(object->rot_rows, direction);
        FastVecCross(object->rot_rows[1], object->rot_rows, up);
        vec_scale_to_length(object->rot_rows[1], object->rot_rows[1], 1.0f);
        FastVecCross(object->rot_rows[2], object->rot_rows[1], object->rot_rows);
        self->rot_rows[0][3] = self->rot_rows[1][3] = self->rot_rows[2][3] = 0.0f;
        /* Both countdowns start together. */
        state->timer = state->life = 50;
        state->double_scale = scale + scale;
        state->quadruple_scale = scale*4.0f;
        state->moon_rocks = moon_rocks;
        state->silvers = silvers;
        state->molten_rocks = molten_rocks;
        state->clouds = clouds;
        state->lines = lines;
        state->has_shell = has_shell;
        state->has_flash = control;
        state->has_distortion = has_distortion;
        state->scale = scale;
        qcopy(sphere, object->position);
        ((float *)sphere)[3] = scale*3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            state->flash_frames = 8;
            state->flash_step = 0.125f;
            if (fast_vec_dist(position, camera) < 48.0f && shake_camera != 0) {
                CameraSystem *manager = (CameraSystem *)(camera - 0x140);
                manager->shake[0].frames_max = 0;
                manager->shake[0].frames = PAL_FRAMES(40);
                manager->shake[0].amplitude = 0.075f;
            }
            if (state->has_distortion != 0) {
                FastVecSub(difference, object->position, g_camera_l00.pos);
                vec_scale_to_length(difference, difference, 1.0f);
                angle = FastArcSin(FastVecDot(difference, g_camera_l00.matrix[0]));
                if ((PI / 2) - angle < DEG(26))
                    state->has_distortion = 1;
                else
                    state->has_distortion = 0;
            }
        } else {
            state->flash_frames = 0;
            state->has_distortion = 0;
        }
        part_spawn_explosion_burst_2_l00_pal(object, (char *)up);
    }
    return object;
}

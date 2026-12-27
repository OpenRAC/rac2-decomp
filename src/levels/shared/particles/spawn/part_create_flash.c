#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/explosion.h"
#include "structs/camera_view.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "structs/camera.h"

/* Whether a sphere is in view, not further than a distance. */
/* An angle from a sine (assumed). */
extern void part_l16_spawn_explosion_burst(Moby *moby, void *unused);

extern CameraSystem g_camera_l16;

/* Makes a green explosion with the given counts, turned towards the camera, and shakes the camera when it is close.
   Returns its moby, or 0. */
Moby *part_create_flash(float size, void *position, int shake_camera, int puff_count, int puff_count_2,
                        int puff_count_3, int glow_count, int trail_count, int has_flash, int has_shockwave,
                        int unk_1C)
{
    VecQuad direction[1], view[1], sphere[1], difference[1];
    Moby *moby = CreateMoby(MOBY_CLASS_TIMED_EFFECT);
    ExplosionVars *vars;
    char *camera;
    float angle;

    if (moby != 0) {
        vars = moby->pvars;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->state = 0;
        qcopy(moby->position, position);
        moby->position[3] = 1.0f;
        camera = (char *)g_camera_l16.pos;
        FastVecSub(direction, camera, moby->position);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(moby->position, view, 1);
        qcopy(moby->rot_rows[0], direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows[0], view);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows[0]);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        vars->timer = vars->life = 60;
        vars->double_scale = size + size;
        vars->quadruple_scale = size * 4.0f;
        vars->puff_count = puff_count;
        vars->puff_count_2 = puff_count_2;
        vars->puff_count_3 = puff_count_3;
        vars->glow_count = glow_count;
        vars->trail_count = trail_count;
        vars->has_shockwave = has_shockwave;
        vars->unk_1C = unk_1C;
        vars->has_flash = has_flash;
        vars->scale = size;
        qcopy(sphere, moby->position);
        ((float *)sphere)[3] = size * 3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            vars->flash_frames = 10;
            vars->flash_step = 0.1f;
            if ((fast_vec_dist(position, camera) < 48.0f) && (shake_camera != 0)) {
                CameraSystem *manager = camera - 0x140; /* back to the start of the camera */

                manager->shake[0].frames_max = 0;
                /* KEPT: volatile holds these two stores in this order. */
                *(volatile float *)&manager->shake[0].amplitude = 0.075f;
                *(volatile int *)&manager->shake[0].frames = 40;
            }
            if (vars->has_flash != 0) {
                /* Only within 26 degrees of where the camera looks. */
                FastVecSub(difference, moby->position, g_camera_l16.pos);
                vec_scale_to_length(difference, difference, 1.0f);
                angle = FastArcSin(FastVecDot(difference,
                                                          g_camera_l16.matrix[0]));
                if ((PI / 2) - angle < DEG(26)) {
                    vars->has_flash = 1;
                } else {
                    vars->has_flash = 0;
                }
            }
        } else {
            vars->flash_frames = 0;
            vars->has_flash = 0;
        }
        part_l16_spawn_explosion_burst(moby, view);
    }
    return moby;
}

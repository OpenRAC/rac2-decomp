#include "structs/explosion.h"
#include "structs/camera_view.h"
#include "structs/moby.h"
#include "vector_math.h"

typedef int Vector128 __attribute__((mode(TI)));

extern void cam_compute_view_direction(float *position, void *out, int unk_mode);
/* Whether a sphere is in view, not further than a distance. */
extern int math_fast_helper_a(void *sphere, float distance);
/* An angle from a sine (assumed). */
extern float math_fast_angle_helper(float value);
extern void part_l16_spawn_explosion_burst(Moby *moby, void *unused);

extern CameraView g_snivelak_hero_state; /* the camera */

/* Makes a green explosion with the given counts, turned towards the camera, and shakes the camera when it is close.
   Returns its moby, or 0. */
Moby *part_create_flash(float size, void *position, int shake_camera, int puff_count, int puff_count_2,
                        int puff_count_3, int glow_count, int trail_count, int has_flash, int has_shockwave,
                        int unk_1C)
{
    Vector128 direction[1], view[1], sphere[1], difference[1];
    Moby *moby = CreateMoby(3777);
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
        camera = (char *)g_snivelak_hero_state.position;
        FastVecSub(direction, camera, moby->position);
        vec_scale_to_length(direction, direction, 1.0f);
        cam_compute_view_direction(moby->position, view, 1);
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
        if (math_fast_helper_a(sphere, 128.0f) == 1) {
            vars->flash_frames = 10;
            vars->flash_step = 0.1f;
            if ((fast_vec_dist(position, camera) < 48.0f) && (shake_camera != 0)) {
                char *manager = camera - 0x140; /* back to the start of the camera */

                ((CameraView *)manager)->shake_timer = 0;
                /* KEPT: volatile holds these two stores in this order. */
                *(volatile float *)&((CameraView *)manager)->shake = 0.075f;
                *(volatile int *)&((CameraView *)manager)->shake_duration = 40;
            }
            if (vars->has_flash != 0) {
                /* Only within 26 degrees of where the camera looks. */
                FastVecSub(difference, moby->position, g_snivelak_hero_state.position);
                vec_scale_to_length(difference, difference, 1.0f);
                angle = math_fast_angle_helper(FastVecDot(difference,
                                                          ((CameraState *)&g_snivelak_hero_state)->forward));
                if (1.5707963705f - angle < 0.4537856579f) {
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

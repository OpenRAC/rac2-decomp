#include "common.h"
#include "game/math.h"
#include "game/collision.h"
#include "vector_math.h"

#include "structs/moby.h"
#include "structs/camera.h"
typedef struct EffectState98 {
    short timer, duration, delay, pad6;
    float scale2, scale4, fade, scale;
    int visible, pad1c, a2, a3, a4, a5, a6, pad34, pad38, a7;
} EffectState98;
extern CameraSystem g_camera_l05;
extern void emit_scaled_particle_burst_pal(void *, void *);

/* Spawns an explosion effect at the position, with a camera shake when the hero is near, and starts
   its particles (PAL). */
char *moby_spawn_explosion_effect_pal(void *position, int shake, int a2, int a3, int a4, int a5, int a6, int a7, float scale)
{
    float direction[4], normal[4], sphere[4], delta[4];
    Moby *moby;
    EffectState98 *state;
    moby = CreateMoby(0x12e8);
    if (moby) {
        state = moby->pvars;
        moby->update_dist = 0xff;
        moby->draw_dist = 0xff;
        moby->state = 0;
        qcopy(moby->position, position);
        moby->position[3] = 1.0f;
        FastVecSub(direction, g_camera_l05.pos, moby->position);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(moby->position, normal, 1);
        qcopy(moby->rot_rows, direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows, normal);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        state->duration = state->timer = 50;
        state->scale2 = scale * 2.0f;
        state->scale4 = scale * 4.0f;
        state->a2 = a2;
        state->a3 = a3;
        state->a4 = a4;
        state->a5 = a5;
        state->a6 = a6;
        state->a7 = a7;
        state->scale = scale;
        qcopy(sphere, moby->position);
        sphere[3] = scale * 3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            state->delay = 8;
            state->fade = 0.125f;
            if (fast_vec_dist(position, g_camera_l05.pos) < 48.0f && shake) {
                CameraSystem *camera = &g_camera_l05;
                camera->shake[0].frames_max = 0;
                camera->shake[0].frames = 33;
                camera->shake[0].amplitude = 0.075f;
            }
            if (state->visible) {
                FastVecSub(delta, moby->position, g_camera_l05.pos);
                vec_scale_to_length(delta, delta, 1.0f);
                if (1.5707964f - FastArcSin(FastVecDot(delta, g_camera_l05.matrix[0])) < 0.45378566f)
                    state->visible = 1;
                else
                    state->visible = 0;
            }
        } else {
            state->delay = 0;
            state->visible = 0;
        }
        emit_scaled_particle_burst_pal(moby, normal);
    }
    return moby;
}

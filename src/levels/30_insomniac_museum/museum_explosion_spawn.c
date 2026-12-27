#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/explosion.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
extern void EmitMuseumExplosionParticles(void *, void *);
extern struct Player153 {
    char pad[0x140];
    float position[4];
    char pad2[0x10];
    float shakeStrength;
    int pad3;
    int shakeDuration, shakeTimer;
    char pad4[0x200];
    float forward[4];
} D_L30_001B9C80;

/* Spawns an explosion object at a position, aims it at the player, shakes the screen if close, then starts the particle burst. */
char *museum_explosion_spawn(void *pos, float scale, int shake_camera, int moon_rocks, int silvers, int molten_rocks, int clouds, int lines, int has_distortion, int has_shell, int flash, int color) {
    float direction[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    float sphere[4] __attribute__((aligned(16)));
    float towardPlayer[4] __attribute__((aligned(16)));
    Moby *moby = CreateMoby(0x11E5 /* moby class 4581 */);
    ExplosionVars *state;
    if (moby) {
        state = moby->pvars;
        moby->update_dist = 255;
        moby->draw_dist = 255;
        moby->state = 0;
        qcopy(moby->position, pos);
        moby->position[3] = 1.0f;
        FastVecSub(direction, g_camera_l30.position, moby->position);
        vec_scale_to_length(direction, direction, 1.0f);
        gravity_get_up_direction(moby->position, normal, 1);
        qcopy(moby->rot_rows, direction);
        FastVecCross(moby->rot_rows[1], moby->rot_rows, normal);
        vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], 1.0f);
        FastVecCross(moby->rot_rows[2], moby->rot_rows[1], moby->rot_rows);
        moby->rot_rows[0][3] = moby->rot_rows[1][3] = moby->rot_rows[2][3] = 0.0f;
        state->timer = state->life = 60;
        state->double_scale = scale + scale;
        state->quadruple_scale = scale * 4.0f;
        state->moon_rocks = moon_rocks;
        state->silvers = silvers;
        state->molten_rocks = molten_rocks;
        state->clouds = clouds;
        state->lines = lines;
        state->has_shell = has_shell;
        state->has_flash = flash;
        state->has_distortion = has_distortion;
        state->extra = color;
        state->scale = scale;
        qcopy(sphere, moby->position);
        sphere[3] = scale * 3.0f;
        if (fast_bsphere_check(sphere, 128.0f) == 1) {
            state->flash_frames = 10;
            state->flash_step = 0.1f;
            if (fast_vec_dist(pos, g_camera_l30.position) < 48.0f && shake_camera) {
                g_camera_l30.shakeTimer = 0;
                g_camera_l30.shakeDuration = 40;
                g_camera_l30.shakeStrength = 0.075f;
            }
            if (state->has_distortion) {
                FastVecSub(towardPlayer, moby->position, g_camera_l30.position);
                vec_scale_to_length(towardPlayer, towardPlayer, 1.0f);
                if ((PI / 2) - FastArcSin(FastVecDot(towardPlayer, g_camera_l30.forward)) < DEG(26))
                    state->has_distortion = 1;
                else
                    state->has_distortion = 0;
            }
        } else {
            state->flash_frames = 0;
            state->has_distortion = 0;
        }
        EmitMuseumExplosionParticles(moby, normal);
    }
    return moby;
}

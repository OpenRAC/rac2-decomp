/* KEPT: built with -g, in a file of its own. */
#include "common.h"
#include "structs/camera.h"
#include "structs/particle.h"
#include "vector_math.h"


/* The type's own data, at Particle.data. */
typedef struct {
    s32 *is_on; /* the glow lives while this is set, and clears it when it goes */
    f32 angle;
    f32 dark_below; /* it is dark while the wave is below this */
    s32 color;
    f32 anchor[3];
    f32 turn; /* added to the angle each frame */
} PulsingGlow;

extern CameraSystem g_camera;

extern int color_tween(int, int, float);

/* Updates a pulsing glow: it sits at a fixed point, a little towards the camera, and its brightness follows a wave.
   It goes when it is switched off, or after its time as soon as it is dark. */
void part_update_pulsing_light(Particle *particle)
{
    float to_camera[4] __attribute__((aligned(16)));
    PulsingGlow *glow;
    float wave;
    float above_dark;
    float range;
    float brightness;

    glow = (PulsingGlow *)particle->data;
    FastVecSub(to_camera, g_camera.pos, glow->anchor);
    if (FastVecLength(to_camera) > 1.0f) {
        vec_scale_to_length(to_camera, to_camera, 0.25f);
    } else {
        FastVecScale(to_camera, to_camera, 0.25f);
    }
    FastVecAdd(particle->position, glow->anchor, to_camera);
    glow->angle = FastAddRotations(glow->angle, glow->turn);
    wave = FastSin(glow->angle);
    if ((FastDecTimer(&particle->timer) && ((wave < glow->dark_below) || (wave < -0.9f))) || (*glow->is_on == 0)) {
        *glow->is_on = 0;
        part_kill(particle);
        return;
    }
    if (glow->dark_below < wave) {
        above_dark = wave - glow->dark_below;
        range = 1.0f - glow->dark_below;
        brightness = above_dark / range;
        particle->color = color_tween(0, glow->color, brightness);
    } else {
        particle->color = 0;
    }
}

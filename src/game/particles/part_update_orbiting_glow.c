#include "include_asm.h"
#include "names.h"

/* func_002BFE80 under its parent unit's profile (-g); its own file keeps its
   prototypes apart from 002BF6F0.c's per-caller spellings. */

typedef struct {
    int *owner;
    float angle;
    float minimum;
    int colour;
    float target[3];
    float rate;
} Orbit;

extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float FastAddRotations(float, float);
extern float math_fast_sin_or_cos_b(float);
extern int FastDecTimer(void *);
extern void part_kill(void *);
extern int moby_forward_two_values_and_amount(float, int, int);
extern char g_camera_eye_state[];

/* Updates a pulsing glow: it sits a quarter of the way (at most 0.25 units) from its anchor
   point toward the camera, and its brightness follows the cosine of an advancing angle. It is
   removed when its owner is gone, or after its timer once the cosine drops low enough. */
void part_update_orbiting_glow(char *effect)
{
    float to_camera[4] __attribute__((aligned(16)));
    Orbit *glow;
    float wave;
    float num;
    float den;
    float brightness;

    FastVecSub(to_camera, g_camera_eye_state, effect + 0x30);
    glow = (Orbit *)(effect + 0x20);
    if (FastVecLength(to_camera) > 1.0f)
        vec_scale_to_length(to_camera, to_camera, 0.25f);
    else
        FastVecScale(to_camera, to_camera, 0.25f);
    FastVecAdd(effect + 0x10, glow->target, to_camera);
    glow->angle = FastAddRotations(glow->angle, glow->rate);
    wave = math_fast_sin_or_cos_b(glow->angle);
    if ((FastDecTimer(effect + 0xA) != 0 && (wave < glow->minimum || wave < -0.9f)) || *glow->owner == 0) {
        *glow->owner = 0;
        part_kill(effect);
        return;
    }
    if (glow->minimum < wave) {
        num = wave - glow->minimum;
        den = 1.0f - glow->minimum;
        brightness = num / den;
        *(int *)(effect + 4) = moby_forward_two_values_and_amount(brightness, 0, glow->colour);
    }
    else
        *(int *)(effect + 4) = 0;
}

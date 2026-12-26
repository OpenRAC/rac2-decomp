#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/gameplay.h"
/* func_L00_003D5358 in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections). */
extern char g_drift_particle_desc_a __attribute__((sda));
extern char g_drift_particle_desc_b __attribute__((sda));
extern char g_drift_particle_desc_c __attribute__((sda));


extern float math_approach_with_velocity(float *position, float target, float *velocity, float acceleration, float damping, float limit, int direction);


extern float g_unused_level_float_a __attribute__((sda));
extern float g_unused_level_float_b __attribute__((sda));
extern float g_unused_level_float_c __attribute__((sda));
extern float g_direction_step_scale __attribute__((sda));
extern void CalculateAimedLaunchVelocity(void *velocity, void *position, int handle, int mode, float a, float b, float c, float d);

/* Turns the object toward a target point, easing its angle with the given speed, damping and limit. */
void moby_l00_turn_toward_target(char *object, void *target, float *velocity, float acceleration, float damping, float limit)
{
    Vec4 difference, projection;
    Hero *base;
    float angle, magnitude;
    float zero;
    FastVecSub(&difference, target, object + 0x10);
    base = &g_hero;
    zero = 0.0f;
    angle = FastVecDot(&difference, base->moby->rot_rows[2]);
    FastVecScale(&projection, base->moby->rot_rows[2], angle);
    FastVecSub(&difference, &difference, &projection);
    angle = FastVecDot(&difference, base->moby->rot_rows);
    magnitude = FastVecLength(&difference);
    if (magnitude != zero) {
        angle = FastArcSin(angle / magnitude);
        angle = 1.5707964f - angle;
        if (FastVecDot(&difference, base->moby->rot_rows[1]) < zero)
            angle = -angle;
        math_approach_with_velocity((float *)(object + 0xf8), angle, velocity, acceleration, damping, limit, 0);
    }
}

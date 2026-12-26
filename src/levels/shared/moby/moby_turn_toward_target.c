#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/gameplay.h"
/* moby_l00_turn_toward_target in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections). */
extern char g_drift_particle_desc_a __attribute__((sda));
extern char g_drift_particle_desc_b __attribute__((sda));
extern char g_drift_particle_desc_c __attribute__((sda));


extern float g_unused_level_float_a __attribute__((sda));
extern float g_unused_level_float_b __attribute__((sda));
extern float g_unused_level_float_c __attribute__((sda));
extern float g_direction_step_scale __attribute__((sda));
extern void CalculateAimedLaunchVelocity(void *velocity, void *position, int handle, float a, float b, float c, float d, int mode);

/* Turns the object toward a target point, easing its angle with the given speed, damping and limit. */
void moby_l00_turn_toward_target(char *object, void *target, float *velocity, float acceleration, float damping, float limit)
{
    Vec4 difference, projection;
    float angle, magnitude;
    FastVecSub(&difference, target, object + 0x10);
    angle = FastVecDot(&difference, g_hero.moby->rot_rows[2]);
    FastVecScale(&projection, g_hero.moby->rot_rows[2], angle);
    FastVecSub(&difference, &difference, &projection);
    angle = FastVecDot(&difference, g_hero.moby->rot_rows);
    magnitude = FastVecLength(&difference);
    if (magnitude != 0.0f) {
        angle = FastArcSin(angle / magnitude);
        angle = (PI / 2) - angle;
        if (FastVecDot(&difference, g_hero.moby->rot_rows[1]) < 0.0f)
            angle = -angle;
        math_approach_with_velocity((float *)(object + 0xf8), angle, velocity, acceleration, damping, limit, 0);
    }
}

#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/gameplay.h"
/* moby_turn_toward_target_l00 in its own unit (flags in config/cflags.txt: -O2 -G0 -ffunction-sections). */

/* Turns the object toward a target point, easing its angle with the given speed, damping and limit. */
void moby_turn_toward_target_l00(Moby *object, void *target, float *velocity, float acceleration, float damping, float limit)
{
    Vec4 difference, projection;
    float angle, magnitude;
    FastVecSub(&difference, target, object->position);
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
        math_approach_with_velocity((float *)(&object->rot[2]), angle, velocity, acceleration, damping, limit, 0);
    }
}

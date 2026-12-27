#include "common.h"
#include "units.h"
#include "structs/vector.h"
#include "structs/hero.h"
#include "vector_math.h"


/* Works out the direction the hero is pushed in from an angle and the hero speed, and saves it. */
void hero_compute_push_direction(float angle)
{
    Vec4A result;
    float direction[4];
    float useAngle;
    float length;
    useAngle = g_hero.motion.rot[2];
    if (angle <= PI)
        useAngle = angle;
    length = g_hero.ground_speed;
    if (g_hero.gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
        direction[0] = FastCos(0.0f) * length;
        direction[1] = FastSin(0.0f) * length;
        direction[2] = 0.0f;
        transform_vector(direction, direction, &g_hero);
        vec_copy(&result, direction);
    } else {
        vec_build_spherical_offset(&result, length, useAngle, g_hero.ground_pitch);
    }
    vec_copy(g_hero.motion.velocity, &result);
}

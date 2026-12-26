#include "structs/hero.h"
#include "include_asm.h"
#include "names.h"
typedef int V4 __attribute__((mode(TI)));


typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;
extern float FastCos(float);
extern float FastSin(float);
extern void transform_vector(void *, void *, void *);
extern void vec_build_spherical_offset(void *, float, float, float);
/* Works out the direction the hero is pushed in from an angle and the hero speed, and saves it. */
void hero_compute_push_direction(float angle)
{
    Vec4 result;
    float direction[4];
    float useAngle;
    float length;
    float zero;
    Hero *hero = &g_hero;
    useAngle = hero->motion.rot[2];
    if (angle <= 3.1415927f)
        useAngle = angle;
    length = hero->ground_speed;
    if (hero->gravity_mode != HERO_GRAVITY_WORLD_DOWN) {
        zero = 0.0f;
        direction[0] = FastCos(zero) * length;
        direction[1] = FastSin(zero) * length;
        direction[2] = zero;
        transform_vector(direction, direction, hero);
        *(V4 *)&result = *(V4 *)direction;
    } else {
        vec_build_spherical_offset(&result, length, useAngle, hero->ground_pitch);
    }
    *(V4 *)g_hero.motion.velocity = *(V4 *)&result;
}

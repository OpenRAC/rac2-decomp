#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "structs/impact.h"

/* Emit the collision burst and six fragments, then retire the triggering object. */
extern void part_spawn_masked_debris(char *, int, float *, float, float, float, float, int);

extern char g_effect_vector[] __attribute__((sda));
/* When hit, bursts the object into a flash and six flying fragments, then removes it. */
void fragments_burst_on_hit(Moby *obj)
{
    float fragmentVel[4];
    Impact *hit = moby_get_hit(obj, 0x4010000, 0);
    if (hit && *(short *)(*(char **)(&hit->source) + 0xAA) != 0xFE5 /* moby class 4069 */) {
        PlayMobySound(0, 0, obj);
        SpawnExplosionEffects(obj, obj->position, 0, 0.0f, 0.0f, 10, 3, 9,
                      4.0f, 2.0f, 9.0f, 0.0f, -1, 15.0f, 1, 1, -1, 0, 0x810001);
        vec_random_direction(fragmentVel, 0.06666667014360428f, 0.10000000894069672f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd((char *)fragmentVel, (char *)fragmentVel, g_effect_vector);
        part_spawn_masked_debris(obj, 1, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, 0.06666667014360428f, 0.10000000894069672f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd((char *)fragmentVel, (char *)fragmentVel, g_effect_vector);
        part_spawn_masked_debris(obj, 4, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, 0.06666667014360428f, 0.10000000894069672f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd((char *)fragmentVel, (char *)fragmentVel, g_effect_vector);
        part_spawn_masked_debris(obj, 8, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, 0.06666667014360428f, 0.10000000894069672f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd((char *)fragmentVel, (char *)fragmentVel, g_effect_vector);
        part_spawn_masked_debris(obj, 16, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, 0.06666667014360428f, 0.10000000894069672f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd((char *)fragmentVel, (char *)fragmentVel, g_effect_vector);
        part_spawn_masked_debris(obj, 32, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, 0.06666667014360428f, 0.10000000894069672f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd((char *)fragmentVel, (char *)fragmentVel, g_effect_vector);
        part_spawn_masked_debris(obj, 64, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        DeleteMoby(obj);
    }
    obj->hit_slot = MOBY_NO_HIT;
}

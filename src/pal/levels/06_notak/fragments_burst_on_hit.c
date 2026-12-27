#include "common.h"
#include "moby_classes.h"
#include "structs/vector.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "structs/impact.h"


extern void SpawnExplosionEffects_pal(char *, char *, int, float, float, int, int, int,
                          float, float, float, float, int, float, int, int, int, int, int);
extern void part_spawn_masked_debris_pal(char *, int, float *, float, float, float, float, int);
extern Vec4 g_zero_vector_l06 __attribute__((sda));

/* When hit, bursts into a flash and six flying fragments, then removes itself. */
void fragments_burst_on_hit_pal(Moby *obj)
{
    float fragmentVel[4];
    Impact *hit = moby_get_hit(obj, 0x4010000, 0);
    if (hit && hit->source->oclass != MOBY_CLASS_TRAIL_PROJECTILE_2) {
        PlayMobySound(0, 0, obj);
        SpawnExplosionEffects_pal(obj, obj->position, 0, 0.0f, 0.0f, 10, 3, 9,
                      4.0f, 2.0f, 9.0f, 0.0f, -1, 15.0f, 1, 1, -1, 0, 0x810001);
        vec_random_direction(fragmentVel, PAL_SPEED(PER_SEC(4)), 0.120000005f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd(fragmentVel, fragmentVel, &g_zero_vector_l06);
        part_spawn_masked_debris_pal(obj, 1, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, PAL_SPEED(PER_SEC(4)), 0.120000005f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd(fragmentVel, fragmentVel, &g_zero_vector_l06);
        part_spawn_masked_debris_pal(obj, 4, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, PAL_SPEED(PER_SEC(4)), 0.120000005f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd(fragmentVel, fragmentVel, &g_zero_vector_l06);
        part_spawn_masked_debris_pal(obj, 8, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, PAL_SPEED(PER_SEC(4)), 0.120000005f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd(fragmentVel, fragmentVel, &g_zero_vector_l06);
        part_spawn_masked_debris_pal(obj, 16, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, PAL_SPEED(PER_SEC(4)), 0.120000005f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd(fragmentVel, fragmentVel, &g_zero_vector_l06);
        part_spawn_masked_debris_pal(obj, 32, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        vec_random_direction(fragmentVel, PAL_SPEED(PER_SEC(4)), 0.120000005f);
        fragmentVel[2] = math_fabs(fragmentVel[2]) * 1.5f;
        FastVecAdd(fragmentVel, fragmentVel, &g_zero_vector_l06);
        part_spawn_masked_debris_pal(obj, 64, fragmentVel, 3.0f, 6.0f, 3.0f, 6.0f, 255);
        DeleteMoby(obj);
    }
    obj->hit_slot = MOBY_NO_HIT;
}

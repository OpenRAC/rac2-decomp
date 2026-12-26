#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"

#define POINT_COUNT 16

typedef struct { float min, max; } SpeedRange;

extern SpeedRange g_effect_burst_range;
extern unsigned char g_effect_descriptor_default[] MACRO_ADDR;

/* A random direction (not even: the pitch is random too), with a random length. */
extern int coll_scatter_points_in_shapes(void *moby, int limit, void *points, int mask, float density);
extern Moby *part_spawn_flying_fragment(void *source, int kind, void *position, void *rotation, int lifetime,
                                        int flags, void *velocity, void *spin, void *bounds, float speed);

/* Breaks a moby into flying fragments: count kinds from first on, one of each, and up to limit fragments of random
   kinds at random points inside its shapes. extra_velocity is added to each of them. */
void part_spawn_effect_burst(Moby *moby, int first, int count, int random_first, int random_count, int limit,
                             int unk_flag, void *extra_velocity)
{
    Vec4f velocity;
    SpeedRange speed = g_effect_burst_range;
    Vec4f points[POINT_COUNT]; /* limit must not be more than this */
    Vec4f rotation;
    int flags = unk_flag ? 2 : 0;
    int i, found;

    if ((first > 0) && (count > 0)) {
        for (i = 0; i < count; i++) {
            vec_random_direction(&velocity, speed.min, speed.max);
            velocity.z = math_fabs(velocity.z) * 1.5f;
            FastVecAdd(&velocity, &velocity, extra_velocity);
            part_spawn_flying_fragment(moby, first + i, moby->position, moby->rot, 0, flags, &velocity,
                                       g_effect_descriptor_default, g_effect_descriptor_default, 0.0f);
        }
    }
    if ((random_first > 0) && (random_count > 0)) {
        found = coll_scatter_points_in_shapes(moby, limit, points, 0xFFFF, 1000.0f);
        if (found) {
            for (i = 0; (i < limit) && (i < found); i++) {
                vec_random_direction(&velocity, speed.min, speed.max);
                velocity.z = math_fabs(velocity.z) * 1.5f;
                FastVecAdd(&velocity, &velocity, extra_velocity);
                vec_clear_128(&rotation);
                rotation.x = math_random_angle();
                rotation.y = math_random_angle();
                rotation.z = math_random_angle();
                part_spawn_flying_fragment(moby, random_first + math_random_int_below(random_count), &points[i],
                                           &rotation, 0, flags, &velocity, g_effect_descriptor_default,
                                           g_effect_descriptor_default, 0.0f);
            }
        }
    }
}

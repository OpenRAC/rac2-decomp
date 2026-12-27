#include "common.h"
#include "structs/moby.h"


extern float coll_get_ground_height_at_position(char *object, char *local);
extern void FastVecScale(char *local, int value, float scale);
extern float math_random_float_range(float low, float high);
extern void *part_spawn_bubble(char *object, char *local, float amount, float base);


/* Gives a nearby object a small random push each frame, unless a random check says to skip it (PAL copy). */
void projectile_apply_random_push_2_pal(Moby *moby)
{
    char local[16];
    float base;
    int value = (int)moby->pvars;

    if (math_random_int_below(4))
        return;
    base = coll_get_ground_height_at_position(moby->position, local);
    FastVecScale(local, value, 0.25f);
    part_spawn_bubble(moby->position, local, math_random_float_range(0.05f, 0.1f) * 210000.0f, base);
}

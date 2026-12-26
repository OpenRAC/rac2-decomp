#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/particles.h"


extern void func_00282D30_7(char *local, int value, float scale);
extern float func_002A7878_1(float low, float high);

/* Family 6eb4f363e5305bed: seed body at func_PAL_L00_0038A408. */
/* Sometimes spawns a bubble effect on the ground under the object. */
void part_l00_spawn_object_effect_burst_pal(Moby *object)
{
    char local[16];
    float base;
    int value = (int)object->pvars;

    if (math_random_int_below(4))
        return;
    base = coll_get_ground_height_at_position(object->position, local);
    func_00282D30_7(local, value, 0.25f);
    part_spawn_bubble(object->position, local, func_002A7878_1(0.05f, 0.1f) * 210000.0f, base);
}


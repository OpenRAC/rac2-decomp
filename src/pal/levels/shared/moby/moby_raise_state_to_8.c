#include "common.h"

#include "structs/moby.h"

/* Raise the byte field to eight when it is below. */
void moby_raise_state_to_8_l00(Moby *object) {
    if (object->state < 8) {
        object->state = 8;
    }
}


extern float coll_get_ground_height_at_position(char *object, char *local);
extern void FastVecScale(char *local, int value, float scale);
extern float math_random_float_range(float low, float high);
extern void *part_spawn_bubble(char *object, char *local, float amount, float base);


/* Sometimes spawns a bubble effect on the ground under the object. */
void part_spawn_object_effect_burst_2_l00_pal(Moby *object)
{
    char local[16];
    float base;
    int value = (int)object->pvars;

    if (math_random_int_below(4))
        return;
    base = coll_get_ground_height_at_position(object->position, local);
    FastVecScale(local, value, 0.25f);
    part_spawn_bubble(object->position, local, math_random_float_range(0.05f, 0.1f) * 210000.0f, base);
}

#include "common.h"
#include "moby_classes.h"
#include "units.h"
#include "pvars/bouncing_debris2.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
extern float g_debris_scale_min_l16 __attribute__((sda));
extern float g_debris_scale_max_l16 __attribute__((nosda));
extern float g_debris_angle_min_l16 __attribute__((sda));
extern float g_debris_angle_max_l16 __attribute__((nosda));
extern float g_debris_spin_min __attribute__((sda));
extern float g_debris_spin_max __attribute__((nosda));
extern int g_debris_life_min_l16 __attribute__((sda));
extern int g_debris_life_max_l16 __attribute__((nosda));
/* Creates a new object (moby class 2688) at the given spot with a random size, spin and lifetime. */
char *bouncing_debris_create(char *parent,char *position,char *rotation)
{
    Moby *object=CreateMoby(MOBY_CLASS_BOUNCING_DEBRIS);
    BouncingDebris2Vars *state;
    float factor;
    if (object != 0) {
        state=object->pvars;
        moby_init_child_from_parent(object,parent);
        factor=math_random_float_range(g_debris_scale_min_l16,g_debris_scale_max_l16);
        object->scale=object->pclass->scale*factor;
        vec_copy(object->position, position);
        vec_copy(object->rot, rotation);
        vec_random_direction((float *)state,PER_SEC(3),PER_SEC(7));
        vec_random_direction((float *)&state->pitch_speed,g_debris_angle_min_l16*DEG_PER_SEC(1),g_debris_angle_max_l16*DEG_PER_SEC(1));
        *(float *)((char *)state+0x20)=math_random_float_range(g_debris_spin_min,g_debris_spin_max)*0.00027777778f;
        state->timer_24=math_random_int_range(g_debris_life_min_l16,g_debris_life_max_l16);
    }
    return object;
}

#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/moby.h"
/* bouncing_debris_create_pal, the PAL copy of bouncing_debris_create: the same C, where scale math_random_int_range(g_debris_life_min_l16,g_debris_life_max_l16). */
#include "pvars/bouncing_debris2.h"
#include "structs/moby.h"
#include "structs/vector.h"
extern float g_debris_scale_min_l16 __attribute__((sda));
extern float g_debris_scale_max_l16 __attribute__((nosda));
extern float g_debris_angle_min_l16 __attribute__((sda));
extern float g_debris_angle_max_l16 __attribute__((nosda));
extern float g_debris_spin_min __attribute__((sda));
extern float g_debris_spin_max __attribute__((nosda));
extern int g_debris_life_min_l16 __attribute__((sda));
extern int g_debris_life_max_l16 __attribute__((nosda));
/* Spawns a bouncing debris piece from a parent moby with random scale, spin, angle and lifetime (PAL: 50 Hz lifetime). */
char *bouncing_debris_create_pal(char *parent,char *position,char *rotation)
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
        vec_random_direction((float *)state,0.060000002f,PAL_SPEED(PER_SEC(7)));
        vec_random_direction((float *)&state->pitch_speed,g_debris_angle_min_l16*PAL_SPEED(DEG_PER_SEC(1)),g_debris_angle_max_l16*PAL_SPEED(DEG_PER_SEC(1)));
        *(float *)((char *)state+0x20)=math_random_float_range(g_debris_spin_min,g_debris_spin_max)*0.00040000002f;
        state->timer_24=PAL_FRAMES(math_random_int_range(g_debris_life_min_l16,g_debris_life_max_l16));
    }
    return object;
}

#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "pvars/randomized_object.h"
#include "game/moby.h"

/* Measured object flags are a 16-bit field at +0x34. */
typedef struct InitObjectFlags { char pad[0x34]; unsigned short flags; } InitObjectFlags;
extern float g_limit_min_l11 __attribute__((sda));
extern float g_limit_max_l11 __attribute__((sda));
extern float g_duration_min_l11 __attribute__((sda));
extern float g_duration_max_l11 __attribute__((sda));


/* Starts a falling, tumbling drone: gives it a random spin, a launch velocity and gravity, and picks its timing from a blend value. */
void InitializeRandomizedObjectMotion(void *obj, void *velocity, float gravity, float blend)
{
    Moby *moby = obj;
    RandomizedObjectVars *pvars;
    float min_rotation;
    float max_rotation;
    float spin_rate;
    float limit;
    float duration;

    moby->update_dist = 255;
    moby->draw_dist = 255;
    moby->in_view = 1;
    pvars = moby->pvars;
    moby_set_state(moby, 3, 0);
    pvars->health = (float)pvars->max_health;
    moby->hit_slot = MOBY_NO_HIT;
    pvars->targetable = 1;
    vec_copy(pvars->velocity, velocity);
    min_rotation = 0.0f;
    max_rotation = PI;
    pvars->velocity[3] = gravity;
    pvars->bounces = 0;
    moby->rot[0] = math_random_float_range(min_rotation, max_rotation);
    moby->rot[1] = math_random_float_range(min_rotation, max_rotation);
    moby->rot[2] = math_random_float_range(min_rotation, max_rotation);
    spin_rate = math_random_float_range(20.0f, 40.0f);
    spin_rate = spin_rate * DEG(1);
    if (math_random_int_below(2) != 0)
        spin_rate = -spin_rate;
    pvars->spin_rate = spin_rate;
    moby->hit_slot = MOBY_NO_HIT;
    ((InitObjectFlags *)moby)->flags &= 0xFEFF;
    limit = g_limit_min_l11 + (g_limit_max_l11 - g_limit_min_l11) * blend;
    duration = g_duration_min_l11 + (g_duration_max_l11 - g_duration_min_l11) * blend;
    pvars->limit = limit;
    pvars->frames = FloatToInt(duration);
}

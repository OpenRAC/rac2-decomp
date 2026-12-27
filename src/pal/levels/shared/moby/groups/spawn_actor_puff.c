#include "common.h"
#include "structs/vector.h"
#include "pal_frames.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/projectile3.h"
#include "structs/moby.h"
extern float g_puff_random_min __attribute__((sda));
extern float g_puff_random_max;
extern int g_growing_puff_param_a __attribute__((sda));
extern int g_growing_puff_param_b __attribute__((nosda));
extern int g_puff_local_word0 __attribute__((nosda));
extern int g_puff_local_word1 __attribute__((nosda));
extern Vec4 g_zero_vector_l02;
extern void part_spawn_growing_puff_pal(void *, void *, float, u32, s32, s32);

/* Spawns one projectile puff at the object with a random size and lifetime (PAL: 5/6 lifetime). */
void spawn_actor_puff_pal(void *moby)
{
    Moby *moby_ref = moby;
    Projectile3Vars *vars;
    int params[2];
    float spawn_scale;
    float random_value;
    int life;

    vars = moby_ref->pvars;
    random_value = math_random_float_range(g_puff_random_min, g_puff_random_max);
    spawn_scale = random_value * 210000.0f;
    life = PAL_FRAMES(math_random_int_range(vars->count_min, vars->count_max));
    if (moby_ref->oclass == MOBY_CLASS_PROJECTILE_2) {
        params[0] = g_growing_puff_param_a;
        params[1] = g_growing_puff_param_b;
    } else {
        params[0] = g_puff_local_word0;
        params[1] = g_puff_local_word1;
    }
    part_spawn_growing_puff_pal(moby_ref->position, &g_zero_vector_l02, spawn_scale, g_growing_puff_param_a, g_growing_puff_param_b, life);
}

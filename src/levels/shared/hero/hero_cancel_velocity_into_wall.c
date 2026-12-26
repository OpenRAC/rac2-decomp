#include "common.h"
#include "units.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/math.h"
/* Projects the horizontal velocity onto a copied direction before reducing its Z component. */

/* When the hero runs into a wall, takes away the part of the hero speed that goes into it and slows the hero down a little. */
void hero_cancel_velocity_into_wall(void)
{
    float distance;
    float angle;
    float push_amount;
    float vector[4] __attribute__((aligned(16)));

    if (g_hero.air_frames == 0)
        return;
    if (!(g_hero.ground_distance < 0.15f))
        return;
    if (!(0.0f < g_hero.motion.displacement[2]))
        return;
    if (g_hero.wall_hit == 0)
        return;
    if (!(0.0f < g_hero.wall_contact_normal[2]))
        return;
    distance = vec_length_xy(g_hero.wall_contact_normal);
    angle = fast_arc_tan(g_hero.wall_contact_normal[2], distance);
    if (!(angle >= DEG(50)))
        return;
    qcopy(vector, g_hero.wall_contact_normal);
    vector[2] = 0.0f;
    sceVu0Normalize((int *)vector, (int *)vector);
    push_amount = -g_hero.motion.velocity[0] * vector[0] - g_hero.motion.velocity[1] * vector[1];
    if (push_amount > 0.0f) {
        FastVecScale((char *)vector, (char *)vector, push_amount);
        FastVecAdd(g_hero.motion.velocity, g_hero.motion.velocity, (char *)vector);
        g_hero.motion.velocity[2] -= PER_SEC(1.8f);
    }
}

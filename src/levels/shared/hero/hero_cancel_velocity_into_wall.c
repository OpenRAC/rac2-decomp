#include "common.h"
#include "structs/hero.h"
/* Projects the horizontal velocity onto a copied direction before reducing its Z component. */
extern float vec_length_xy(char *);
extern float fast_arc_tan(float, float);
extern void FastVecScale(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern void func_001290E0(int *, int *);

/* When the hero runs into a wall, takes away the part of the hero speed that goes into it and slows the hero down a little. */
void hero_cancel_velocity_into_wall(void)
{
    Hero *hero = &g_hero;
    float distance;
    float angle;
    float push_amount;
    float vector[4] __attribute__((aligned(16)));

    if (hero->air_frames == 0)
        return;
    if (!(hero->ground_distance < 0.15f))
        return;
    if (!(0.0f < hero->motion.displacement[2]))
        return;
    if (hero->wall_hit == 0)
        return;
    if (!(0.0f < hero->wall_contact_normal[2]))
        return;
    distance = vec_length_xy(hero->wall_contact_normal);
    angle = fast_arc_tan(hero->wall_contact_normal[2], distance);
    if (!(angle >= 0.8726646900177002f))
        return;
    qcopy(vector, hero->wall_contact_normal);
    vector[2] = 0.0f;
    func_001290E0((int *)vector, (int *)vector);
    push_amount = -hero->motion.velocity[0] * vector[0] - hero->motion.velocity[1] * vector[1];
    if (push_amount > 0.0f) {
        FastVecScale((char *)vector, (char *)vector, push_amount);
        FastVecAdd(hero->motion.velocity, hero->motion.velocity, (char *)vector);
        hero->motion.velocity[2] -= 0.030000001192092896f;
    }
}

#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
extern float vec_length_xy(char *);
extern float fast_arc_tan(float, float);
extern void FastVecScale(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern void func_001290E0(int *, int *);

/* When the hero runs into a wall, takes away the part of the hero speed that goes into it and slows the hero down a little. */
void hero_cancel_velocity_into_wall_pal(void)
{
    Hero *p = &g_hero;
    float distance;
    float angle;
    float value;
    float vector[4] __attribute__((aligned(16)));

    if (p->air_frames == 0)
        return;
    if (!(p->ground_distance < 0.15f))
        return;
    if (!(0.0f < p->motion.displacement[2]))
        return;
    if (p->wall_hit == 0)
        return;
    if (!(0.0f < p->wall_contact_normal[2]))
        return;
    distance = vec_length_xy(p->wall_contact_normal);
    angle = fast_arc_tan(p->wall_contact_normal[2], distance);
    if (!(angle >= 0.8726646900177002f))
        return;
    qcopy(vector, p->wall_contact_normal);
    vector[2] = 0.0f;
    func_001290E0((int *)vector, (int *)vector);
    value = -p->motion.velocity[0] * vector[0] - p->motion.velocity[1] * vector[1];
    if (value > 0.0f) {
        FastVecScale((char *)vector, (char *)vector, value);
        FastVecAdd(p->motion.velocity, p->motion.velocity, (char *)vector);
        p->motion.velocity[2] -= 0.0432f;
    }
}



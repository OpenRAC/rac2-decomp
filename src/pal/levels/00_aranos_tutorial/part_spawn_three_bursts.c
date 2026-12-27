#include "common.h"
#include "vector_math.h"
#include "structs/particle.h"

extern unsigned char *part_spawn_spinning_spark_pal(void *, float, float, float, int, void *, float, int, int);

/* Spawns three particle bursts at the object. The second burst updates the first
 * particle's header, as retail does. */
void part_spawn_three_bursts_pal(unsigned char *moby)
{
    float velocity[4], pos[4];
    float one = 1.0f;
    int spin;
    Particle *first;
    Particle *second;
    Particle *third;
    unsigned char *particle1, *particle2, *particle3;

    velocity[0] = 0.0f;
    velocity[1] = -0.5f;
    velocity[2] = 0.0f;
    velocity[3] = one;
    spin = math_random_int_below(16);
    if (math_random_int_below(2)) {
        spin = -spin;
    }
    qcopy(pos, moby + 0x10);
    first = part_spawn_spinning_spark_pal(pos, 0.1f, 1.0f, 0.9f, spin, velocity, 630000.0f, 0xDF204080, 0);
    if (first) {
        particle1 = first->data;
        first->timer = 21;
        first->draw_range = FloatToInt(4.0f) + 112;
        *(int *)(particle1 + 4) = 2;
        particle1[0xA] = 0xDF;
        particle1[0xB] = *(unsigned char *)&first->timer;
    }
    second = part_spawn_spinning_spark_pal(pos, 0.1f, 1.0f, 0.9f, spin, velocity, 630000.0f, 0xDF204080, 0);
    if (second) {
        particle2 = second->data;
        first->timer = 21;
        first->draw_range = FloatToInt(4.0f) + 112;
        *(int *)(particle2 + 4) = 2;
        particle2[0xA] = 0xDF;
        particle2[0xB] = *(unsigned char *)&first->timer;
    }
    third = part_spawn_spinning_spark_pal(pos, 0.05f, 1.0f, 0.97f, 16, velocity, 315000.0f, 0xDFFFFFFF, 0);
    if (third) {
        int v;
        particle3 = third->data;
        v = FloatToInt(4.0f);
        third->timer = 29;
        third->draw_range = v + 112;
        third->spin = math_random_int_below(255);
        *(int *)(particle3 + 4) = 2;
        particle3[0xA] = 0xDF;
        particle3[0xB] = *(unsigned char *)&first->timer;
    }
}

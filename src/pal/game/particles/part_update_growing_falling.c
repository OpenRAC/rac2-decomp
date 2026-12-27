#include "common.h"
#include "pal_units.h"

#include "structs/vector.h"
#include "structs/particle.h"
extern void FastVecAdd(char *a, char *b, char *c);
extern int FloatToInt(float f);

/* Particle that grows and falls faster each frame while its alpha follows the remaining life.
   (PAL: 50 Hz timings) */
void part_update_growing_falling_pal(Particle *particle)
{
    VecQuad velocity;
    char *state = particle->data;
    float size;
    float growth;
    float fall_speed;

    growth = *(float *)(state + 0x10) + 0.001f;
    fall_speed = *(float *)(state + 8) - PAL_ACCEL(0.003f);
    *(float *)(state + 0x10) = growth;
    *(float *)(state + 8) = fall_speed;
    size = *(float *)(state + 0x14) * growth * 210000.0f;
    velocity = *(VecQuad *)state;
    particle->size = size;
    FastVecAdd(particle->position, particle->position, (char *)&velocity);
    particle->color = (FloatToInt((float)particle->timer) << 24) | 0x00FFD2D2;
    particle->spin = particle->spin + *(unsigned char *)(state + 0x18);
    if (FastDecTimer((u8 *)particle + 10) != 0)
        part_kill(particle);
}

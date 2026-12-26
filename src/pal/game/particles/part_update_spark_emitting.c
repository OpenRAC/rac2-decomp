#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


/* part_update_spark_emitting_pal, the PAL copy of part_update_spark_emitting: the same C, where rename part_spawn_water_drop becomes part_spawn_water_drop_pal; wrap g_spark_pull_base + f0 (({e}) * 1.44f); rename func_00282CC0_17 becomes FastVecAdd. */
extern void part_kill(void *);
extern float g_spark_random_range __attribute__((sda));
extern float g_spark_pull_base __attribute__((sda));
extern void *part_spawn_ripple(char *, int, int, float, float);
extern void *part_spawn_water_drop_pal(char *, char *, int, int);

#ifndef RAC2_T_V4_G8
#define RAC2_T_V4_G8
#endif

/* Advances one object: the two motion floats grow and are stored back, the
   object's vector is copied out and its fourth word cleared, the colour and
   the counter byte are rebuilt, and the object is finally handed to the
   helper twice when the motion is below the limit. */
void part_update_spark_emitting_pal(char *self)
{
    Particle *part = self;
    char *state = self + 0x20;
    char *position = self + 0x10;
    VecQuad velocity;
    float temp;
    float pull;
    float new_fall;
    float new_growth;

    temp = math_random_float_range(-g_spark_random_range, g_spark_random_range);
    pull = ((g_spark_pull_base + temp) * 1.44f);
    new_growth = *(float *)(state + 0x10) + 0.0075f;
    new_fall = *(float *)(state + 8) - pull;
    temp = *(float *)(state + 0x14) * new_growth * 210000.0f;
    *(float *)(state + 0x10) = new_growth;
    *(float *)(state + 8) = new_fall;
    velocity = *(VecQuad *)part->data;
    part->size = temp;
    ((int *)&velocity)[3] = 0;
    IntToFloat(part->timer);
    part->color = 0x55503020;
    part->spin = part->spin + *(unsigned char *)(state + 0x1A);
    FastVecAdd(position, position, (char *)&velocity);
    if (part->position[2] <= *(float *)(state + 0x1C)) {
        if (math_random_int_below(6) == 1)
            part_spawn_ripple(position, 0, -1, 0.4f, 210000.0f * 0.15f);
    }
    if (math_random_int_below(6) == 1) {
        if (*(short *)(state + 0x18) >= 0x32)
            part_spawn_water_drop_pal(part->position, (char *)&velocity, 1, 0x11);
    }
    *(unsigned short *)(state + 0x18) = *(unsigned short *)(state + 0x18) + 1;
    if (FastDecTimer((short *)(&part->timer)) != 0)
        part_kill(part);
}

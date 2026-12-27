#include "common.h"
#include "vector_math.h"
#include "game/particles.h"

#include "structs/vector.h"
#include "structs/particles/burst_ember.h"
#include "structs/particles/spark_trail.h"

typedef struct {
    unsigned char b0, b1, b2, b3;
    int x4;
    unsigned char b8, b9;
    short hA;
    int xC;
    Vec4 v10, v20, v30;
} ParticleData;
extern unsigned char *g_part_tex_drifting, *g_part_tex_spark_trail_table;
extern unsigned char *g_part_tex_drifting;

/* Spawns a spark trail particle from head_pos along direction, living for life frames. */
Particle *part_spawn_trail_2_pal(void *origin, void *velocity, int life, float gravity)
{
    float step[4] __attribute__((aligned(16)));
    Particle *particle;
    int near;
    SparkMotion *motion;

    particle = part_alloc(PARTICLE_SPARK_TRAIL);
    if (particle != 0) {
        particle->color = 0x7FFFFFFF;
        *(s32 *)&particle->size = 0x7FFFFFFF; /* the colour of the tail */
        near = FloatToInt(2.0f);
        particle->draw_range = near + (2 << 4); /* PARTICLE_DRAW_RANGE(0.5f, 2) */
        particle->blend = PARTICLE_ADDS;
        particle->shape = 3; /* a line between two places (assumed) */
        particle->texture = *g_part_tex_spark_trail_table;
        motion = &((SparkTrail *)particle->data)->motion;
        qcopy_nc(motion, velocity);
        motion->gravity = gravity;
        qcopy_nc(particle->position, origin);
        vec_scale_to_length(step, motion, 0.9f);
        FastVecSub(((SparkTrail *)particle->data)->tail, origin, step);
        particle->timer = life;
        particle->position[3] = 0.05f;
        particle->spin = particle->timer - 0xC; /* how long it fades out */
        ((SparkTrail *)particle->data)->tail[3] = 2.0f;
    }
    return particle;
}

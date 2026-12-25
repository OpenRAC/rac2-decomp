#include "structs/particle.h"
#include "structs/particles/spark_trail.h"
#include "vector_math.h"

extern u8 *g_part_tex_spark_trail_table[];

/* Updates a spark that flies along, leaves a short streak behind it and fades out. */
void part_update_spark_trail(Particle *particle)
{
    f32 old_position[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    SparkMotion *motion = &((SparkTrail *)particle->data)->motion;
    f32 *position;
    f32 fraction;
    u32 alpha;

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    position = particle->position;
    particle->texture = g_part_tex_spark_trail_table[0][math_random_int_below(2)];
    qcopy(old_position, position);
    FastVecAdd(position, position, motion->velocity);
    FastVecSub(step, position, old_position);
    vec_scale_to_length(step, step, 0.9f);
    FastVecSub(((SparkTrail *)particle->data)->tail, position, step);
    ((SparkTrail *)particle->data)->tail[3] = 2.0f;
    motion->velocity[2] -= motion->gravity;
    /* This type keeps the length of its fade in spin, and the tail's colour in size. */
    if (particle->timer < particle->spin) {
        fraction = IntToFloat(particle->timer);
        fraction /= IntToFloat(particle->spin);
        alpha = FloatToInt(fraction * 127.0f) << 24;
        particle->color = alpha | (particle->color & PARTICLE_RGB);
        *(u32 *)&particle->size = alpha | (*(u32 *)&particle->size & PARTICLE_RGB);
    }
}

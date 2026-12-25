#include "structs/particle.h"
#include "structs/particles/trailing_spark.h"
#include "vector_math.h"

extern int func_001163B0(void); /* rand */
extern u8 *g_part_tex_trailing_spark;

/* Spawns a spark that changes from color to color_end and can leave a trail of smaller sparks. It returns the
   particle, or 0 when life is 0 or no particle is free. */
Particle *part_spawn_trailing_spark(void *position, void *velocity, int color, int color_end, int life, int has_trail,
                                    float size)
{
    Particle *particle;
    TrailingSpark *spark;
    int near;

    if (life == 0) {
        return 0;
    }
    particle = part_alloc(PARTICLE_TRAILING_SPARK);
    if (particle != 0) {
        qcopy(particle->position, position);
        particle->color = color;
        near = FloatToInt(4.0f);
        particle->shape = 0;
        particle->size = size;
        particle->blend = PARTICLE_ADDS;
        particle->draw_range = near + (10 << 4); /* PARTICLE_DRAW_RANGE(1.0f, 10) */
        particle->spin = func_001163B0();
        spark = (TrailingSpark *)particle->data;
        particle->texture = g_part_tex_trailing_spark[0];
        particle->timer = life;
        spark->life = life;
        spark->size = size;
        spark->color_start = color;
        spark->color_end = color_end;
        spark->has_trail = has_trail;
        qcopy(spark->velocity, velocity);
    }
    return particle;
}

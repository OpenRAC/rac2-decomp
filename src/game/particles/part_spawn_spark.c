/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/spark.h"
#include "vector_math.h"


extern int func_001163B0(void); /* rand */
extern u8 *g_part_tex_spark;

/* Spawns a spark that flies off, falls and changes from color to end_color. -1 for texture or blend takes the usual
   one. It returns 0 when life is 0 or no particle is free. */
Particle *part_spawn_spark(float size, VecQuad *position, VecQuad *velocity, int color, int end_color, int life,
                           int has_trail, int texture, int blend, int position_w)
{
    Particle *particle;

    if (life == 0) {
        return 0;
    }
    particle = part_alloc(PARTICLE_SPARK);
    if (particle != 0) {
        SparkMotion *motion;

        *(VecQuad *)particle->position = *position;
        particle->position[3] = IntToFloat(position_w);
        particle->color = color;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 10);
        if (blend != -1) {
            particle->blend = blend;
        } else {
            particle->blend = PARTICLE_ADDS;
        }
        particle->shape = 0;
        particle->size = size;
        particle->spin = func_001163B0();
        if (texture == -1) {
            particle->texture = g_part_tex_spark[0];
        } else {
            particle->texture = texture;
        }
        motion = (SparkMotion *)particle->data;
        particle->timer = life;
        motion->life = life;
        motion->start_size = size;
        motion->color_start = color;
        motion->color_end = end_color;
        motion->has_trail = has_trail;
        *(VecQuad *)motion->velocity = *velocity;
        motion->gravity = 0.004055556f;
    }
    return particle;
}

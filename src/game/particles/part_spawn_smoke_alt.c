/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/splitting_spark.h"
#include "vector_math.h"


extern int func_001163B0(void); /* rand */
extern u8 *g_part_tex_split_spark_low_table; /* 8 pictures */

#define SMOKE_LIFE 18 /* until it splits */

/* Spawns a puff of grey smoke like part_spawn_smoke, but one that hardly gains speed upwards. It returns the particle,
   or 0 when none is free. */
Particle *part_spawn_smoke_alt(VecQuad *position, VecQuad *velocity, u8 flags, Moby *owner)
{
    Particle *particle = part_alloc(PARTICLE_SPLIT_SPARK_LOW_GRAVITY);
    SplittingSpark *puff = (SplittingSpark *)particle->data;
    float turn;

    if (particle != 0) {
        *(VecQuad *)particle->position = *position;
        *(VecQuad *)puff->velocity = *velocity;
        particle->color = gfx_pack_color_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->shape = 0;
        particle->blend = PARTICLE_BLENDS;
        turn = math_random_float_range(0.0f, 1.0f);
        puff->turn = turn;
        particle->spin = (int)(turn * 256.0f);
        particle->texture = g_part_tex_split_spark_low_table[func_001163B0() & 7];
        puff->flags = flags;
        puff->age = 0;
        puff->dying_time = 0;
        if (flags < 5) {
            particle->size = math_random_float_range(7000.0f, 10000.0f);
            particle->timer = SMOKE_LIFE - func_001163B0() % 15;
        } else {
            particle->timer = SMOKE_LIFE;
            particle->size = 10000.0f;
        }
        puff->owner = owner;
    }
    return particle;
}

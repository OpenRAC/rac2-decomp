/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/splitting_spark.h"
#include "vector_math.h"


extern int func_001163B0(void); /* rand */
extern u8 *g_part_tex_smoke_table; /* 8 pictures */

#define SMOKE_LIFE 18 /* until it splits */

#define FULL_SIZE 937.5f /* for a scale of 1 */

/* Spawns a puff of grey smoke whose size goes with scale. With flags below 5 the size is also random and it splits
   sooner. far is how far away it is still drawn, in units. */
Particle *part_spawn_scaled_smoke(VecQuad *position, VecQuad *velocity, u8 flags, Moby *owner, u8 scale, int far)
{
    Particle *particle = part_alloc(PARTICLE_SPLITTING_SPARK);
    SplittingSpark *puff = (SplittingSpark *)particle->data;
    float turn;

    if (particle != 0) {
        *(VecQuad *)particle->position = *position;
        *(VecQuad *)puff->velocity = *velocity;
        particle->color = gfx_pack_color_floats(0.7f, 0.7f, 0.7f, 0.08f);
        particle->draw_range = (far >> 5 << 4) + FloatToInt(4.0f);
        particle->shape = 0;
        particle->blend = PARTICLE_BLENDS;
        /* BUG: an angle in radians, but turn is 1 for a whole turn. The update takes 1 off each frame until it fits. */
        turn = math_random_angle();
        puff->turn = turn;
        particle->spin = (int)(turn * 256.0f);
        particle->texture = g_part_tex_smoke_table[func_001163B0() & 7];
        puff->scale = scale;
        puff->flags = flags;
        puff->age = 0;
        puff->dying_time = 0;
        if (flags < 5) {
            particle->size = math_random_float_range(IntToFloat(puff->scale) * (FULL_SIZE * 0.7f),
                                                     IntToFloat(puff->scale) * FULL_SIZE);
            particle->timer = SMOKE_LIFE - func_001163B0() % 15;
        } else {
            particle->size = IntToFloat(puff->scale) * FULL_SIZE;
            particle->timer = SMOKE_LIFE;
        }
        puff->owner = owner;
    }
    return particle;
}

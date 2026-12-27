#include "common.h"
#include "structs/particle.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

extern unsigned char *g_distance_faded_particle_bytes[];

/* Creates a moving particle, with a higher alpha when it spawns within 80 units (measured in x
   and y) of the hero. Returns it, or 0 if no particle was free. */
Particle *SpawnDistanceFadedParticle(VecQuad *position, VecQuad *velocity, unsigned int size,
                                         float life, float a, int color, float b, int value, int flag)
{
    Particle *particle = part_alloc(PARTICLE_BOUNCING_SPLIT);

    if (particle) {
        float *out = particle->data;

        qcopy(particle->position, position);
        if (vec_distance_xy(g_hero.motion.pos, position) < 80.0f)
            particle->draw_range = FloatToInt(1.0f) + 48;
        else
            particle->draw_range = FloatToInt(1.0f) + 32;
        particle->blend = flag ? 0x48 : 0x44;
        particle->shape = 0;
        particle->texture = g_distance_faded_particle_bytes[0][1];
        particle->color = color;
        particle->size = life * 210000.0f;
        {
            float random = math_random_float_range(0.0f, 255.0f);

            particle->timer = size;
            particle->spin = (int)random;
        }
        qcopy(out, velocity);
        out[4] = a;
        out[5] = b;
        *(int *)(out + 6) = value;
    }
    return particle;
}

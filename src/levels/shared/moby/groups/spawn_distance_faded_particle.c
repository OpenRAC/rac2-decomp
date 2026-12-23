#include "include_asm.h"
#include "common.h"

typedef int Quad __attribute__((mode(TI)));

/* A spawned particle: header, position, then the payload its update reads. */
typedef struct {
    unsigned char b0, b1, b2, b3;
    int color;
    unsigned char seed, alpha;
    unsigned short size;
    float life;
    union { Quad q; float f[4]; } position;
    float payload[8];
} Particle;

extern Particle *part_alloc(int);
extern int FloatToInt(float);
extern float vec_distance_xy(void *, void *);
extern float math_random_float_range(float, float);
extern unsigned char *g_distance_faded_particle_bytes[];
extern char g_hero_position[];

/* Creates a moving particle, with a higher alpha when it spawns within 80 units (measured in x
   and y) of the hero. Returns it, or 0 if no particle was free. */
Particle *SpawnDistanceFadedParticle(Quad *position, Quad *velocity, unsigned int size,
                                         float life, float a, int color, float b, int value, int flag)
{
    Particle *particle = part_alloc(0x40);

    if (particle) {
        float *out = particle->payload;

        qcopy(&particle->position, position);
        if (vec_distance_xy(g_hero_position, position) < 80.0f)
            particle->alpha = FloatToInt(1.0f) + 48;
        else
            particle->alpha = FloatToInt(1.0f) + 32;
        particle->b3 = flag ? 0x48 : 0x44;
        particle->b1 = 0;
        particle->b2 = g_distance_faded_particle_bytes[0][1];
        particle->color = color;
        particle->life = life * 210000.0f;
        {
            float random = math_random_float_range(0.0f, 255.0f);

            particle->size = size;
            particle->seed = (int)random;
        }
        qcopy(out, velocity);
        out[4] = a;
        out[5] = b;
        *(int *)(out + 6) = value;
    }
    return particle;
}

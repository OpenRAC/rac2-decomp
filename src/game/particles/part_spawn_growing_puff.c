#include "structs/particle.h"
#include "vector_math.h"

/* Particle.data of PARTICLE_VECTOR. Its update function is still assembly, so the names are (assumed). */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    s32 color_start;
    s32 color_end;
    s16 life; /* what the timer started with */
    f32 size_rate; /* added to the size each frame */
} GrowingPuff;

extern u8 *g_part_tex_growing_puff_table[];
extern int func_001163B0(void); /* rand */

/* Spawns a puff of smoke that grows from a fifth of size to all of it over its life. */
void part_spawn_growing_puff(void *position, void *velocity, int color, int end_color, int life, float size)
{
    GrowingPuff *puff;
    Particle *particle;
    float duration;
    float growth;

    particle = part_alloc(PARTICLE_VECTOR);
    if (particle != 0) {
        puff = (GrowingPuff *)particle->data;
        particle->color = color;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        particle->shape = 0;
        particle->blend = PARTICLE_BLENDS;
        particle->size = size * 0.2f;
        particle->spin = func_001163B0();
        particle->texture = *g_part_tex_growing_puff_table[0];
        particle->timer = life;
        puff->life = life;
        duration = IntToFloat(life);
        growth = size - particle->size;
        puff->color_start = color;
        puff->color_end = end_color;
        puff->size_rate = growth / duration;
        qcopy(puff->velocity, velocity);
        qcopy(particle->position, position);
        puff->gravity = 0.00034444444f;
    }
}

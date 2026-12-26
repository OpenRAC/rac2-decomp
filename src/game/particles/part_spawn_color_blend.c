/* KEPT: the 16-byte assignments with the qcopy options (config/cflags.txt) keep the position copy above the 4.0f. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


/* Particle.data of PARTICLE_COLOR_BLEND. */
typedef struct {
    f32 velocity[4];
    s32 color_start;
    s32 color_end;
    s32 life; /* what the timer started with */
    f32 size_rate; /* added to the size each frame */
} ColorBlend;

extern u8 *g_color_blend_textures;

/* Spawns a particle that moves with a velocity and blends from color to end_color over its life, while its size
   grows from 0 to size. It does nothing when life is 0. */
void part_spawn_color_blend(void *position, void *velocity, int color, int end_color, int life, float size)
{
    Particle *particle;
    ColorBlend *blend;
    int near;
    float size_rate;

    if (life == 0) {
        return;
    }
    particle = part_alloc(PARTICLE_COLOR_BLEND);
    if (particle == 0) {
        return;
    }
    *(VecQuad *)particle->position = *(VecQuad *)position;
    particle->color = color;
    near = FloatToInt(4.0f);
    blend = (ColorBlend *)particle->data;
    particle->draw_range = near + (10 << 4); /* PARTICLE_DRAW_RANGE(1.0f, 10) */
    particle->blend = PARTICLE_ADDS;
    particle->shape = 0;
    *(s32 *)&particle->size = 0; /* KEPT: 0.0f is stored after the spin */
    particle->spin = 0;
    particle->texture = g_color_blend_textures[0];
    *(VecQuad *)blend->velocity = *(VecQuad *)velocity;
    particle->timer = life;
    blend->life = life;
    size_rate = size / IntToFloat(life);
    blend->color_end = end_color;
    blend->color_start = color;
    blend->size_rate = size_rate;
}

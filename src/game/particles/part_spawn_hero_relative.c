/* KEPT: a unit of its own, built with the grouped lq/sq copies. */
#include "structs/particle.h"
#include "structs/particles/size_fade.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));

/* The part of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x80];
    /* 0x80 */ f32 position[4];
} HeroState;

extern HeroState g_hero_state;
extern u8 *g_part_tex_ground_effect;

/* Creates a light that flies and fades out. With follows_hero 1 it keeps its place next to the hero. */
Particle *part_spawn_hero_relative(void *position, void *velocity, int color, u8 life, u8 spin, int follows_hero,
                                   float size)
{
    Particle *particle = part_alloc(PARTICLE_SIZE_FADE);
    FlyingGlow *glow;

    if (particle != 0) {
        glow = (FlyingGlow *)particle->data;
        *(TI128 *)particle->position = *(TI128 *)position;
        *(TI128 *)glow->velocity = *(TI128 *)velocity;
        glow->follows_hero = follows_hero;
        if (follows_hero == 1) {
            glow->hero_offset[0] = particle->position[0] - g_hero_state.position[0];
            glow->hero_offset[1] = particle->position[1] - g_hero_state.position[1];
            glow->hero_offset[2] = particle->position[2] - g_hero_state.position[2];
        }
        particle->color = color;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.25f, 2);
        particle->blend = PARTICLE_ADDS;
        particle->spin = spin;
        particle->shape = 0;
        particle->size = size * PARTICLE_SIZE_ONE;
        particle->texture = *g_part_tex_ground_effect;
        particle->timer = life;
    }
    return particle;
}

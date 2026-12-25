/* KEPT: a unit of its own, built with the grouped lq/sq copies. */
#include "structs/particle.h"
#include "structs/particles/smoke_wisp.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));

/* The parts of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x80];
    /* 0x80 */ f32 position[4];
    u8 unk_90[0x2A0];
    /* 0x330 */ f32 water_z; /* the surface of the water the hero is in */
    u8 unk_334[0x1F60];
    /* 0x2294 */ s32 state;
} HeroState;

#define HERO_STATE_48 48 /* the hero moves near the surface (assumed) */
#define SURFACE_AT_HERO -1.0f

extern u8 *g_part_tex_bubble;
extern HeroState g_hero_state;

/* Creates a bubble that rises to a surface. For SURFACE_AT_HERO that is the water the hero is in, or in one hero state
   a place a little above the hero. */
Particle *part_spawn_bubble(void *position, f32 *velocity, float size, float surface_z)
{
    Particle *particle = part_alloc(PARTICLE_SMOKE_WISP);
    Bubble *bubble = (Bubble *)particle->data;

    if (particle != 0) {
        particle->color = 0x88A0A0A0;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->shape = 0;
        particle->blend = PARTICLE_BLENDS;
        bubble->max_size = math_random_float_range(0.75f, 1.25f) * size;
        particle->size = 5250.0f;
        particle->spin = math_random_int_range(-10, 10) - 128;
        particle->texture = *g_part_tex_bubble;
        particle->timer = math_random_int_range(70, 140);
        if (surface_z == SURFACE_AT_HERO) {
            HeroState *hero = &g_hero_state;

            if (hero->state == HERO_STATE_48) {
                bubble->surface_z = hero->position[2] + 0.4f;
            } else {
                bubble->surface_z = hero->water_z;
            }
        } else {
            bubble->surface_z = surface_z;
        }
        bubble->angle = math_random_angle();
        bubble->turn_speed = math_random_float_range(0.029088825f /* 1.7 degrees */, 0.1163553f /* 6.7 degrees */);
        bubble->sway = math_random_float_range(0.008333334f, 0.023333334f);
        bubble->velocity[0] = velocity[0];
        bubble->velocity[1] = velocity[1];
        bubble->velocity[2] = velocity[2];
        *(TI128 *)particle->position = *(TI128 *)position;
    }
    return particle;
}

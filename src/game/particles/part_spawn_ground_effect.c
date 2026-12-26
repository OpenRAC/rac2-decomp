#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/size_alpha_tween.h"
#include "vector_math.h"


extern u8 *g_part_tex_ground_effect;

/* The turn it starts with. Another value: a random one. */
#define TURN_UPRIGHT 0
#define TURN_45_DEGREES 1

/* Creates a light a little above a point that goes from one size to another and falls. */
Particle *part_spawn_ground_effect(float end_size, float start_size, float gravity, void *position, int life, int color,
                                   int turn, int spin_speed, f32 *velocity, int carry)
{
    Particle *particle = part_alloc(PARTICLE_SIZE_ALPHA_TWEEN);

    if (particle) {
        SizeAlphaTween *tween = (SizeAlphaTween *)particle->data;

        *(VecQuad *)particle->position = *(VecQuad *)position;
        particle->position[2] += 0.05f;
        /* Not 0: it moves along with what the hero stands on (assumed). */
        particle->position[3] = IntToFloat(carry);
        particle->color = color;
        particle->blend = PARTICLE_ADDS;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.1f, 2);
        particle->shape = 0;
        particle->texture = *g_part_tex_ground_effect;
        particle->timer = life;
        particle->size = end_size * PARTICLE_SIZE_ONE;
        if (turn == TURN_UPRIGHT) {
            particle->spin = 0;
        } else if (turn == TURN_45_DEGREES) {
            particle->spin = 32;
        } else {
            particle->spin = math_random_int_below(255);
        }
        tween->end_size = particle->size;
        tween->life = life;
        tween->spin_speed = spin_speed;
        tween->start_size = start_size * PARTICLE_SIZE_ONE;
        tween->max_alpha = color >> 24;
        tween->gravity = gravity;
        {
            f32 *to = tween->velocity;

            to[0] = velocity[0];
            to[1] = velocity[1];
            to[2] = velocity[2];
        }
    }
    return particle;
}

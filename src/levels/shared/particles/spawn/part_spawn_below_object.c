#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

/* KEPT: the floats stand between the others; they go to registers of their own. */
extern Particle *SpawnSpinningSparkParticle(void *position, f32 jitter, f32 min_growth, f32 max_growth, s32 spin_speed,
                                            void *velocity, f32 size, u32 color, s32 position_w);

/* Spawns two brown puffs and a white one below a moby; they sink fast. */
void part_spawn_below_object(Moby *moby)
{
    f32 velocity[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    s32 spin_speed;
    Particle *first;

    velocity[0] = 0.0f;
    velocity[2] = -0.5f;
    velocity[3] = 1.0f;
    velocity[1] = 0.0f;
    spin_speed = math_random_int_below(16);
    if (math_random_int_below(2)) {
        spin_speed = -spin_speed;
    }
    qcopy(position, moby->position);
    position[2] -= 0.25f;
    first = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, spin_speed, velocity, PARTICLE_SIZE_ONE * 2.0f,
                                       0xDF204080, 0);
    if (first) {
        FadingPuff *puff = (FadingPuff *)first->data;

        first->timer = 10;
        first->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        puff->state = PUFF_FADES_OUT_FROM_MAX;
        puff->max_alpha = 0xDF;
        puff->max_timer = first->timer;
    }
    {
        Particle *second = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.9f, spin_speed, velocity,
                                                      PARTICLE_SIZE_ONE * 2.0f, 0xDF204080, 0);

        if (second) {
            FadingPuff *puff = (FadingPuff *)second->data;

            /* BUG: the timer and draw range of the first puff are set here again, not those of the second. The first
               one is not checked either: when no particle was free for it, this writes through 0. */
            first->timer = 10;
            first->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
            puff->state = PUFF_FADES_OUT_FROM_MAX;
            puff->max_alpha = 0xDF;
            puff->max_timer = first->timer;
        }
    }
    {
        Particle *white = SpawnSpinningSparkParticle(position, 0.05f, 1.0f, 0.97f, 16, velocity, PARTICLE_SIZE_ONE,
                                                     0xDFFFFFFF, 0);

        if (white) {
            FadingPuff *puff = (FadingPuff *)white->data;

            white->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
            white->timer = 5;
            white->spin = math_random_int_below(255);
            puff->state = PUFF_FADES_OUT_FROM_MAX;
            puff->max_alpha = 0xDF;
            /* BUG: the timer of the first puff, 10, not this one's 5, so it starts at half its alpha. */
            puff->max_timer = first->timer;
        }
    }
}

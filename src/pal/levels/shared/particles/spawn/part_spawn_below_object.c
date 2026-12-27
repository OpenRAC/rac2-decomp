#include "common.h"
#include "structs/particles/fading_puff.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "structs/particle.h"
#include "pal_frames.h"

extern u8 *SpawnSpinningSparkParticle_pal(void *, f32, f32, f32, s32, void *, f32, u32, s32);

/* Spawn two colored particles and one white particle below the object. */
void part_spawn_below_object_pal(Moby *moby)
{
    f32 velocity[4] __attribute__((aligned(16)));
    f32 pos[4] __attribute__((aligned(16)));
    s32 spin_speed;
    Particle *first;

    velocity[0] = 0.0f;
    velocity[2] = -0.5f;
    velocity[3] = 1.0f;
    velocity[1] = 0.0f;
    spin_speed = math_random_int_below(16);
    if (math_random_int_below(2)) spin_speed = -spin_speed;
    qcopy(pos, moby->position);
    pos[2] -= 0.25f;
    first = SpawnSpinningSparkParticle_pal(pos, 0.1f, 1.0f, 0.9f, spin_speed, velocity, 420000.0f, 0xdf204080, 0);
    if (first) {
        FadingPuff *puff = (FadingPuff *)first->data;

        first->timer = PAL_FRAMES(10);
        first->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        puff->state = PUFF_FADES_OUT_FROM_MAX;
        puff->max_alpha = 0xDF;
        puff->max_timer = first->timer;
    }
    {
        u8 *particle = SpawnSpinningSparkParticle_pal(pos, 0.1f, 1.0f, 0.9f, spin_speed, velocity, 420000.0f, 0xdf204080, 0);
        if (particle) {
            u8 *puff = particle + 0x20;
            /* Retail updates the first particle here as well. */
            first->timer = 8;
            first->draw_range = FloatToInt(4.0f) + 112;
            ((FadingPuff *)puff)->state = PUFF_FADES_OUT_FROM_MAX;
            puff[0xa] = 0xdf;
            puff[0xb] = ((u8 *)first)[0xa];
        }
    }
    {
        u8 *particle = SpawnSpinningSparkParticle_pal(pos, 0.05f, 1.0f, 0.97f, 16, velocity, 210000.0f, 0xdfffffff, 0);
        if (particle) {
            u8 *puff = particle + 0x20;
            particle[9] = FloatToInt(4.0f) + 112;
            *(s16 *)(particle + 0xa) = 4;
            particle[8] = math_random_int_below(255);
            ((FadingPuff *)puff)->state = PUFF_FADES_OUT_FROM_MAX;
            puff[0xa] = 0xdf;
            puff[0xb] = ((u8 *)first)[0xa];
        }
    }
}

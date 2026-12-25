/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "structs/particle.h"
#include "structs/particles/burst_ember.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

extern int func_001163B0(void); /* rand */
extern void vec_build_spherical_offset(void *out, float length, float yaw, float pitch);
extern u8 *g_part_tex_burst_ember_table; /* 8 pictures */

/* Spawns a fire that throws pieces and hurts what it touches, or one such piece (enum EmberMode). A piece flies off
   nearly straight up. */
Particle *part_spawn_debris_two_mode(Quad *position, u8 hit_frame, u8 mode, s16 burst_frames, u8 piece_count,
                                     u8 piece_life, int hit_kind, float hit_strength, float speed_factor)
{
    Particle *particle = part_alloc(PARTICLE_BURST_EMBER);
    BurstEmber *burst;
    float speed;
    float yaw;

    if (particle != 0) {
        *(Quad *)particle->position = *position;
        burst = (BurstEmber *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.0f, 7);
        particle->shape = 0;
        particle->blend = PARTICLE_BLENDS;
        particle->texture = g_part_tex_burst_ember_table[func_001163B0() & 7];
        particle->size = PARTICLE_SIZE_ONE * 0.1f;
        particle->spin = func_001163B0();
        burst->mode = mode;
        burst->piece_count = piece_count;
        burst->hit_kind = hit_kind;
        burst->hit_strength = hit_strength;
        burst->hit_frame = hit_frame;
        burst->burst_frames = burst_frames;
        burst->piece_life = piece_life;
        switch (burst->mode) {
        case EMBER_THROWS:
            particle->timer = burst_frames;
            particle->color = 0xFF808080;
            burst->phase = EMBER_THROWS;
            break;
        case EMBER_IS_PIECE:
            speed = math_random_float_range(3.0f, 9.0f) * speed_factor * 0.016666668f /* 1 / 60 */;
            yaw = math_random_angle();
            vec_build_spherical_offset(burst, speed, yaw,
                                       math_random_float_range(1.3439037f /* 77 degrees */, 1.7976893f /* 103 */));
            particle->size = PARTICLE_SIZE_ONE * 0.2f;
            burst->alpha = (func_001163B0() & 31) + 16;
            particle->color = (burst->alpha << 24) | 0x808080;
            particle->timer = piece_life;
            burst->phase = EMBER_IS_PIECE;
            break;
        }
    }
    return particle;
}

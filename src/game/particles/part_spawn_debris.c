/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "structs/particle.h"
#include "structs/particles/burst_effect.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

extern int func_001163B0(void); /* rand */
extern void vec_build_spherical_offset(void *out, float length, float yaw, float pitch);
extern u8 *g_part_tex_burst_ember_table; /* 8 pictures */

/* Spawns a burst that flashes and throws pieces, or one such piece (enum BurstMode). A piece flies off nearly
   straight up. */
Particle *part_spawn_debris(Quad *position, u8 mode, u8 flash_frames, u8 burst_frames, u8 piece_count, u8 piece_life,
                            int hit_kind, float hit_strength, float speed_factor)
{
    Particle *particle = part_alloc(PARTICLE_BURST_EFFECT);
    BurstEffect *burst;
    float speed;
    float yaw;

    if (particle != 0) {
        *(Quad *)particle->position = *position;
        burst = (BurstEffect *)particle->data;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.0f, 7);
        particle->shape = 0;
        particle->blend = PARTICLE_BLENDS;
        particle->texture = g_part_tex_burst_ember_table[func_001163B0() & 7];
        particle->size = PARTICLE_SIZE_ONE * 0.1f;
        particle->spin = func_001163B0();
        burst->mode = mode;
        burst->burst_frames = burst_frames;
        burst->piece_count = piece_count;
        burst->hit_kind = hit_kind;
        burst->hit_strength = hit_strength;
        burst->flash_frames = flash_frames;
        burst->piece_life = piece_life;
        switch (burst->mode) {
        case BURST_FLASHES_THEN_THROWS:
        case BURST_ONLY_FLASHES:
            particle->timer = flash_frames;
            particle->color = 0xFF808080;
            burst->phase = BURST_FLASH;
            break;
        case BURST_IS_PIECE:
            speed = math_random_float_range(3.0f, 9.0f) * speed_factor * 0.016666668f /* 1 / 60 */;
            yaw = math_random_angle();
            vec_build_spherical_offset(burst, speed, yaw,
                                       math_random_float_range(1.3439037f /* 77 degrees */, 1.7976893f /* 103 */));
            particle->size = PARTICLE_SIZE_ONE * 0.2f;
            burst->alpha = (func_001163B0() & 31) + 16;
            particle->color = (burst->alpha << 24) | 0x808080;
            particle->timer = piece_life;
            burst->phase = BURST_PIECE;
            break;
        }
    }
    return particle;
}

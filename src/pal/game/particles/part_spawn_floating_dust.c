#include "common.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"

/* part_spawn_floating_dust_pal, the PAL copy of part_spawn_floating_dust: the same C, where scale lifetime / 2; wrap particle PAL_FRAMES({e}); rewrap math_random_int_below(255); rewrap lifetime. */
extern u8 *g_part_tex_floating_dust;

/* Spawns a spinning spark particle at position with velocity that lasts lifetime frames
   (PAL: scaled to 50 Hz). */
unsigned char *part_spawn_floating_dust_pal(VecQuad *position, VecQuad *velocity, int lifetime) {
    Particle *particle = part_alloc(PARTICLE_FLOATING_DUST);
    unsigned char *motion;
    if (particle) {
        motion = particle->data;
        particle->draw_range = FloatToInt(2.0f) + 0x40;
        particle->blend = PARTICLE_BLENDS;
        particle->shape = 0;
        particle->texture = g_part_tex_floating_dust[0];
        particle->size = math_random_float_range(0.05f, 0.2f) * PARTICLE_SIZE_ONE;
        particle->spin = math_random_int_below(255);
        particle->timer = PAL_FRAMES(lifetime);
        *(VecQuad *)particle->position = *position;
        *(VecQuad *)motion = *velocity;
        *(float *)(motion + 0xC) = math_random_float_range(0.6f, 2.6f) * 0.00040000002f;
        *(float *)(motion + 0x18) = particle->size * 2.0f;
        *(short *)(motion + 0x16) = math_random_int_range(0, 3);
        *(short *)(motion + 0x14) = (((int)(lifetime / 2) * 5 + 2) / 6);
        *(float *)(motion + 0x1C) = math_random_angle();
    }
    return particle;
}

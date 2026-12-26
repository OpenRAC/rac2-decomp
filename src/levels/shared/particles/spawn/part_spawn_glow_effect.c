/* KEPT: the qcopy options (config/cflags.txt) keep both addresses of the 16-byte copy in registers. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"


extern u8 *g_part_tex_glow_effect_table;

/* Spawns a grey mark that lies flat, turned to an angle, for 120 frames before it fades. */
Particle *part_spawn_glow_effect(void *position, int picture, f32 angle)
{
    Particle *particle = part_alloc(PARTICLE_STEP_FADE_TIMER);

    if (particle != 0) {
        *(VecQuad *)particle->position = *(VecQuad *)position;
        particle->color = 0x5A404040;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.25f, 2);
        particle->blend = PARTICLE_BLENDS;
        particle->shape = 1; /* it lies flat (assumed) */
        particle->texture = g_part_tex_glow_effect_table[picture];
        particle->spin = FloatToInt(angle * 40.7436637878418f /* 256 to a turn */) - 32;
        particle->size = PARTICLE_SIZE_ONE * 0.5f;
        particle->timer = 120;
    }
    return particle;
}

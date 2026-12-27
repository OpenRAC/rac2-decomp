#include "common.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

extern u8 *g_part_tex_glow_effect_table;

/* Allocates the 0x46 record, copies the caller's sixteen-byte block into it and
   fills its flag bytes, its tag word and its two level-derived fields. */
Moby *part_spawn_glow_effect_pal(char *src1, int index, f32 angle)
{
    Particle *particle = part_alloc(PARTICLE_STEP_FADE_TIMER);

    if (particle != 0) {
        *(VecQuad *)particle->position = *(VecQuad *)src1;
        particle->color = 0x5A404040;
        particle->draw_range = FloatToInt(1.0f) + 0x20;
        particle->blend = PARTICLE_BLENDS;
        particle->shape = 1;
        particle->texture = *((unsigned char *)g_part_tex_glow_effect_table + index);
        particle->spin = FloatToInt(angle * 40.743664f) - 0x20;
        particle->size = 105000.0f;
        particle->timer = 0x64;
    }
    return particle;
}

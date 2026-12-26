#include "common.h"
#include "structs/particle.h"

extern int ref_002BA8A0_01(float value); /* FloatToInt */
extern u8 *g_part_tex_glow;

#define GLOW_LIFE 27 /* part_update_fading_texture counts on it */

/* Spawns a glow of the given alpha 0.2 above a position. The caller's position is raised too. */
void part_spawn_ground_splash(float *position, int alpha)
{
    Particle *particle = part_alloc(PARTICLE_FADING_TEXTURE);
    u8 texture;
    int near;

    if (particle == 0) {
        return;
    }
    position[2] = position[2] + 0.2f;
    qcopy(particle->position, position);
    particle->color = (alpha << 24) | 0x907070;
    near = ref_002BA8A0_01(2.0f);
    particle->draw_range = near + 0x40;
    particle->blend = PARTICLE_BLENDS;
    particle->shape = 0;
    texture = g_part_tex_glow[0];
    *(s32 *)particle->data = alpha;
    particle->size = PARTICLE_SIZE_ONE * 0.3f;
    particle->spin = 160;
    particle->timer = GLOW_LIFE;
    particle->texture = texture;
}

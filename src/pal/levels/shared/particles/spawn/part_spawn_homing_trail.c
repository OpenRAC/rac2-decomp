#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/particles.h"

typedef float Vector[4] __attribute__((aligned(16)));


/* A word read through $gp; USA v1.01 reads a halfword here. */
extern s32 g_homing_trail_value __attribute__((sda));

/* part_spawn_homing_trail_pal, the PAL copy of part_spawn_homing_trail: the same C, where the halfword read
   becomes a word read scaled to 50 Hz. */
void part_spawn_homing_trail_pal(u32 color, Vector point, Moby *moby)
{
    Vector target;
    Vector step;
    Vector offset;
    Particle *particle;

    vec_copy(target, point);
    particle = part_alloc(PARTICLE_TETHERED);
    if (particle == 0)
        return;
    FastVecSub(offset, target, moby->position);
    vec_copy(step, offset);
    FastVecScale(step, step, 0.25f);
    FastVecAdd(offset, moby->position, step);
    vec_copy(particle->position, offset);
    vec_copy(particle->data, target);
    particle->color = color;
    *(u32 *)&particle->size = color & 0xFFFFFF;
    particle->draw_range = FloatToInt(4.0f) + 0x70;
    particle->blend = PARTICLE_BLENDS;
    particle->shape = 2;
    particle->timer = (g_homing_trail_value * 5 + 2) / 6;
    *(u8 **)(&particle->data[16]) = (unsigned char *)moby;
}

#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"

typedef struct {
    u8 dir[12];
    f32 decay;
    u32 color;
    s32 flags;
    s16 frames;
    s16 pad1A;
    f32 fade;
} Puff;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u32 color;
    u8 f8;
    u8 f9;
    s16 frames;
    f32 size;
    f32 pos[4];
    Puff p;
} Effect;
extern u8 *g_part_tex_growing_puff_table[];

/* Spawns a growing puff of smoke that starts small and grows to the given size over the given frames. */
void part_spawn_growing_puff_pal(void *pos, void *dir, u32 color, s32 flags, s32 life, f32 size) {
    Puff *puff;
    Particle *particle;
    f32 duration;
    f32 growth;

    particle = part_alloc(PARTICLE_VECTOR);
    if (particle != 0) {
        puff = (Puff *)particle->data;
        particle->color = color;
        particle->draw_range = FloatToInt(4.0f) + 0x70;
        particle->shape = 0;
        particle->blend = PARTICLE_BLENDS;
        particle->size = size * 0.2f;
        particle->spin = rand();
        particle->texture = *g_part_tex_growing_puff_table[0];
        particle->timer = life;
        puff->frames = life;
        duration = IntToFloat(life);
        growth = size - particle->size;
        puff->color = color;
        puff->flags = flags;
        puff->fade = growth / duration;
        qcopy(puff, dir);
        qcopy(particle->position, pos);
        puff->decay = 0.00049600005f;
    }
}

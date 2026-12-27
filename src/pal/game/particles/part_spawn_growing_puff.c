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
void part_spawn_growing_puff_pal(void *pos, void *dir, u32 color, s32 flags, s32 frames, f32 size) {
    Puff *p;
    Particle *e;
    f32 len;
    f32 d;

    e = part_alloc(0x16);
    if (e != 0) {
        p = (Puff *)e->data;
        e->color = color;
        e->draw_range = FloatToInt(4.0f) + 0x70;
        e->shape = 0;
        e->blend = 0x44;
        e->size = size * 0.2f;
        e->spin = rand();
        e->texture = *g_part_tex_growing_puff_table[0];
        e->timer = frames;
        p->frames = frames;
        len = IntToFloat(frames);
        d = size - e->size;
        p->color = color;
        p->flags = flags;
        p->fade = d / len;
        qcopy(p, dir);
        qcopy(e->position, pos);
        p->decay = 0.00049600005f;
    }
}

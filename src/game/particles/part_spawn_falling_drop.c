/* KEPT: built with -G8 and the qcopy options (config/cflags.txt), for its small data and its 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/falling_drop.h"
#include "vector_math.h"


extern float g_frame_time_scale;
/* KEPT: an array, so that its address is not taken from small data. */
extern u8 *g_part_tex_falling_drop_table[];
extern char func_001163B0(void); /* rand */

/* Spawns a drop that falls to half a unit below its first height. It returns 0 when life is 0 or no particle is free,
   and more and more often when the game is short of frame time (assumed). */
Particle *part_spawn_falling_drop(float *position, void *velocity, int color, int end_color, int life, int kind,
                                  float size)
{
    Particle *particle;

    if (life == 0) {
        return 0;
    }
    if ((g_frame_time_scale > 0.9f) && (math_random_int_below(3) == 0)) {
        return 0;
    }
    if ((g_frame_time_scale > 0.95f) && (math_random_int_below(2) == 0)) {
        return 0;
    }
    if ((g_frame_time_scale > 1.0f) && (math_random_int_below(1) == 0)) {
        return 0;
    }
    particle = part_alloc(PARTICLE_FALLING_DROP);
    if (particle != 0) {
        WaterDrop *drop;
        u8 *textures;
        int draw_range;

        *(VecQuad *)particle->position = *(VecQuad *)position;
        particle->color = color;
        draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->shape = 0;
        particle->size = size;
        particle->blend = PARTICLE_BLENDS;
        particle->draw_range = draw_range;
        particle->spin = func_001163B0();
        drop = (WaterDrop *)particle->data;
        textures = g_part_tex_falling_drop_table[0];
        /* Kind 3 looks like kind 0. */
        particle->texture = *((kind != 3) ? textures + kind : textures);
        particle->timer = life;
        drop->life = life;
        drop->size = size;
        drop->color_start = color;
        drop->color_end = end_color;
        drop->kind = kind;
        *(VecQuad *)drop->velocity = *(VecQuad *)velocity;
        drop->floor_z = position[2] - 0.5f;
    }
    return particle;
}

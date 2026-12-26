#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/firework.h"
#include "vector_math.h"


extern float g_frame_time_scale;
extern float g_tick_time_scale __attribute__((sda));
extern u8 *g_firework_spark_textures[];
extern int func_001163B0(void); /* rand */

/* Spawns a firework shell, or a spark of one, that flies off in a random direction around a velocity. It returns 0
   when life is 0 or no particle is free, and more and more often when the game is short of frame time (assumed). */
Particle *part_spawn_firework_spark(void *position, void *velocity, int color, int end_color, int life, int style,
                                    int generation, int flags, float size, float burst_speed)
{
    Particle *particle;
    Firework *firework;
    float scatter[4] __attribute__((aligned(16)));
    float random_offset[4] __attribute__((aligned(16)));

    if (life == 0) {
        return 0;
    }
    if (((g_frame_time_scale > 0.85f) || (g_tick_time_scale > 0.85f)) && !math_random_int_below(3)) {
        return 0;
    }
    if (((g_frame_time_scale > 0.9f) || (g_tick_time_scale > 0.9f)) && !math_random_int_below(2)) {
        return 0;
    }
    if (((g_frame_time_scale > 1.0f) || (g_tick_time_scale > 1.0f)) && !math_random_int_below(1)) {
        return 0;
    }
    particle = part_alloc(PARTICLE_FIREWORK);
    if (particle != 0) {
        qcopy(particle->position, position);
        particle->color = color;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 10);
        /* One in five does not sparkle. */
        particle->blend = (math_random_int_below(100) < 20) ? PARTICLE_BLENDS : PARTICLE_ADDS;
        particle->shape = 0;
        particle->size = 0.0f;
        firework = (Firework *)particle->data;
        particle->spin = func_001163B0();
        particle->texture = g_firework_spark_textures[0][0];
        *(VecQuad *)random_offset = 0;
        random_offset[0] = math_random_float_range(-1.0f, 1.0f);
        random_offset[1] = math_random_float_range(-1.0f, 1.0f);
        random_offset[2] = math_random_float_range(-1.0f, 1.0f);
        *(VecQuad *)scatter = *(VecQuad *)random_offset;
        vec_scale_to_length(scatter, scatter, burst_speed);
        FastVecAdd(firework->velocity, velocity, scatter);
        firework->burst_speed = burst_speed * 0.75f;
        particle->timer = life;
        firework->life = life;
        firework->style = style;
        firework->size = size;
        firework->color = color;
        firework->end_color = end_color;
        firework->generation = generation;
        firework->flags = flags;
    }
    return particle;
}

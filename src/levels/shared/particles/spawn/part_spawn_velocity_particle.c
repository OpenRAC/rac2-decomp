/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "structs/particle.h"
#include "vector_math.h"

/* Particle.data of PARTICLE_COLOR_RAMP. */
typedef struct {
    f32 velocity[4];
    s32 timer; /* it counts down, not Particle.timer */
    s32 life; /* what the timer started with */
    s32 max_alpha;
} ColorRamp;

extern u8 *g_velocity_particle_color; /* the picture */
extern int func_001163B0(void); /* rand */

/* Spawns a particle that flies with a velocity and fades out over its life. */
Particle *part_spawn_velocity_particle(void *position, void *velocity, int color, int life, float size)
{
    Particle *particle = part_alloc(PARTICLE_COLOR_RAMP);
    ColorRamp *ramp;

    if (particle) {
        ramp = (ColorRamp *)particle->data;
        qcopy(particle->position, position);
        particle->spin = func_001163B0();
        particle->color = color;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->blend = PARTICLE_ADDS;
        *(float *)&particle->size = size; /* KEPT: the cast; without it the next store moves up */
        particle->shape = 0;
        particle->texture = g_velocity_particle_color[0];
        ramp->max_alpha = ((s8 *)&particle->color)[3];
        qcopy(ramp->velocity, velocity);
        ramp->timer = life;
        ramp->life = life;
    }
    return particle;
}

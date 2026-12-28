/* Particles that fly and fall: a turning piece, a ring in a box, one that breaks on the floor and one that gives off
   sparks. */
#include "common.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/spinning_fall.h"
#include "structs/particles/spark_emitting.h"
#include "vector_math.h"
#include "game/particles.h"

extern void *part_spawn_water_drop_pal(char *, char *, int, int);

/* FastVecAdd */

extern u8 *g_part_tex_spinning_fall_table[];
extern float g_falling_spin_param __attribute__((sda));



/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 size_rate; /* added to the size each frame */
    f32 *surface_z; /* it stays at this height, or 0 */
} BoundedFade;

/* It is taken away outside of this box. */
#define BOX_MIN 2.0f
#define BOX_MAX 1021.0f

extern float g_bounded_fade_offset __attribute__((sda));



/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    f32 floor_z;
    f32 gravity; /* works from the end of the timer on */
    s32 end_color; /* of the sparks it breaks into */
} BouncingSplit;

extern int g_bounce_split_chance __attribute__((sda));
extern void *part_spawn_spark(void *position, void *velocity, int color, int end_color, float size, int life, int has_trail, int texture, int blend, int position_w);



#define PARTICLE_SIZE_ONE 210000.0f

extern float g_spark_random_range __attribute__((sda));
extern float g_spark_pull_base __attribute__((sda));

/* Updates a falling particle that grows. After a while it gives off sparks now and then, and below its surface it
   leaves rings that drift. */
void part_update_spark_emitting_pal(Particle *particle)
{
    SparkEmitting *emitter = (SparkEmitting *)particle->data;
    f32 *position = particle->position;
    VecQuad velocity;
    float size;
    float gravity;
    float velocity_z;
    float scale;

    size = math_random_float_range(-g_spark_random_range, g_spark_random_range);
    gravity = PAL_ACCEL(g_spark_pull_base + size);
    scale = emitter->scale + 0.0075f;
    velocity_z = emitter->velocity[2] - gravity;
    size = emitter->full_size * scale * PARTICLE_SIZE_ONE;
    emitter->scale = scale;
    emitter->velocity[2] = velocity_z;
    velocity = *(VecQuad *)particle->data;
    particle->size = size;
    ((s32 *)&velocity)[3] = 0;
    IntToFloat(particle->timer);
    particle->color = 0x55503020;
    particle->spin += emitter->spin_speed;
    FastVecAdd(position, position, &velocity);
    if (particle->position[2] <= emitter->surface_z) {
        if (math_random_int_below(6) == 1) {
            part_spawn_ripple(position, 0, -1, 0.4f, PARTICLE_SIZE_ONE * 0.15f);
        }
    }
    if (math_random_int_below(6) == 1) {
        if (emitter->age >= 50) {
            part_spawn_water_drop_pal(particle->position, &velocity, 1, PAL_FRAMES(20));
        }
    }
    emitter->age++;
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}

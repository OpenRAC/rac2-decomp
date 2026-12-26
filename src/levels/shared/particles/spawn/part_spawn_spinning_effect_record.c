/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/spark_emitting.h"
#include "vector_math.h"


extern u8 *g_particle_record_byte_ptr; /* the picture */

/* Spawns a piece that falls and grows, gives off sparks after a while and leaves rings on the surface at surface_z. It
   starts at half its size, which is a part of PARTICLE_SIZE_ONE. */
void part_spawn_spinning_effect_record(void *position, void *velocity, u32 life, f32 full_size, f32 surface_z)
{
    Particle *particle = part_alloc(PARTICLE_SPARK_EMITTING);
    SparkEmitting *emitter;
    VecQuad velocity_copy;

    if (particle != 0) {
        *(VecQuad *)particle->position = *(VecQuad *)position;
        emitter = (SparkEmitting *)particle->data;
        particle->color = 0x50502010;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.5f, 4);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 0;
        particle->texture = *g_particle_record_byte_ptr;
        particle->size = full_size * (PARTICLE_SIZE_ONE * 0.5f);
        particle->spin = math_random_int_below(255);
        particle->timer = life;
        velocity_copy = *(VecQuad *)velocity;
        *(VecQuad *)emitter->velocity = velocity_copy;
        emitter->velocity[3] = IntToFloat((s16)life);
        emitter->scale = 0.5f;
        emitter->full_size = full_size;
        emitter->age = 0;
        emitter->surface_z = surface_z;
        emitter->spin_speed = math_random_int_below(6) - 3;
    }
}

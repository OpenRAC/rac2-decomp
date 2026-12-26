/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/attached_spark_emitter.h"
#include "vector_math.h"


extern u8 *g_part_tex_owned_spark_table; /* a tail piece, the others */

/* Spawns a light that goes around an owner, or a piece of the tail it leaves (ORBIT_SPARK_*). A tail piece fades out
   over its life. offset can be 0. It returns the particle, or 0 when none is free. */
Particle *part_spawn_orbit_spark(Moby *owner, VecQuad *position, int life, int kind, int color, float *offset,
                                 float yaw, float angle)
{
    Particle *particle = part_alloc(PARTICLE_ATTACHED_SPARK_EMITTER);
    OrbitSpark *spark = (OrbitSpark *)particle->data;

    if (particle != 0) {
        *(VecQuad *)particle->position = *position;
        spark->owner = owner;
        spark->yaw = yaw;
        spark->angle = angle;
        particle->color = color | 0x409B9B00;
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->shape = 0;
        particle->blend = PARTICLE_ADDS;
        particle->size = PARTICLE_SIZE_ONE * 0.25f;
        particle->spin = math_random_int_below(255);
        spark->kind = kind;
        spark->number = 0;
        if (kind == ORBIT_SPARK_TAIL) {
            particle->texture = g_part_tex_owned_spark_table[0];
        } else {
            particle->texture = g_part_tex_owned_spark_table[1];
        }
        if (kind == ORBIT_SPARK_TAIL) {
            spark->alpha_step = FloatToInt(127.0f / IntToFloat(life));
        }
        if (offset != 0) {
            spark->offset[0] = offset[0];
            spark->offset[1] = offset[1];
            spark->offset[2] = offset[2];
        }
        particle->timer = life;
    }
    return particle;
}

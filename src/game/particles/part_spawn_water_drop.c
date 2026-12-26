#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/particles/water_drop.h"
#include "vector_math.h"

extern u8 *g_part_tex_spark_table[];

/* Creates a drop that flies with a velocity and falls. After its frames, or below its start (DROP_SPLATS: below height
   0), it fades out. */
Particle *part_spawn_water_drop(void *position, void *velocity, s32 mode, s32 frames)
{
    Particle *particle;
    WaterDrop *drop;

    particle = part_alloc(PARTICLE_WATER_DROP);
    if (particle != 0) {
        qcopy(particle->position, position);
        drop = (WaterDrop *)particle->data;
        particle->color = 0x80808080;
        particle->draw_range = PARTICLE_DRAW_RANGE(0.5f, 1);
        particle->shape = 0;
        particle->blend = PARTICLE_BLENDS;
        particle->size = math_random_float_range(10500.0f, 16800.0f);
        particle->texture = *g_part_tex_spark_table[0];
        qcopy(drop->velocity, velocity);
        drop->frames = frames;
        drop->mode = mode;
        drop->floor_z = particle->position[2];
        if (mode == DROP_SPLATS) {
            drop->floor_z = 0;
        }
        drop->gravity = math_random_float_range(PER_SEC_SQ(10.5f), 0.005f);
    }
    return particle;
}

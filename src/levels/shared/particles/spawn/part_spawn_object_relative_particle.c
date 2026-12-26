/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/particles/owner_following_spark.h"
#include "vector_math.h"


extern int func_001163B0(void); /* rand */
extern void matrix_from_basis_rows(void *out, void *rows);
extern u8 *ref_L00_0033C0D0_00; /* the picture; this is the linker's name for it */

/* Spawns a spark that moves with its owner: it keeps its offset as the owner sees it. With adds it makes what is
   behind it brighter. */
Particle *part_spawn_object_relative_particle(Moby *owner, void *position, float *velocity, SparkDef *def, int adds)
{
    float offset[4];
    VecQuad matrix[4];
    Particle *particle = part_alloc(PARTICLE_OWNER_FOLLOWING_SPARK);

    if (particle) {
        OwnerSpark *spark;

        particle->draw_range = PARTICLE_DRAW_RANGE(0.01f, 10);
        particle->blend = adds ? PARTICLE_ADDS : PARTICLE_BLENDS;
        particle->shape = 0;
        spark = (OwnerSpark *)particle->data;
        particle->texture = *ref_L00_0033C0D0_00;
        particle->spin = func_001163B0();
        particle->size = 0;
        qcopy(particle->position, position);
        spark->velocity[0] = velocity[0];
        spark->velocity[1] = velocity[1];
        spark->velocity[2] = velocity[2];
        FastVecSub(offset, position, owner->position);
        /* KEPT: qzero_nc, so that the address of the first row is made again for the call. */
        qzero_nc(matrix);
        qzero_nc(&matrix[1]);
        qzero_nc(&matrix[2]);
        qzero_nc(&matrix[3]);
        matrix_from_basis_rows(matrix, owner->rot_rows);
        transform_vector(offset, offset, matrix);
        spark->offset[0] = offset[0];
        spark->offset[1] = offset[1];
        spark->offset[2] = offset[2];
        spark->owner = owner;
        spark->def = def;
        particle->timer = def->life;
        particle->color = def->color_start;
    }
    return particle;
}

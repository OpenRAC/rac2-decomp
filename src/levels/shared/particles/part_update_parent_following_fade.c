#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/particles/owner_following_spark.h"
#include "vector_math.h"

extern int math_lerp_int_fraction(int from, int to, float amount);
extern int g_hero_mode_state[] __attribute__((sda)); /* 0: normal play (assumed) */

/* Updates a spark that slows down, grows and changes colour. In normal play it moves with its owner and goes when
   the owner does; else it drifts freely. */
void part_update_parent_following_fade(Particle *particle)
{
    float velocity[3], offset[3], rotated[3];
    OwnerSpark *spark = (OwnerSpark *)particle->data;
    SparkDef *def = spark->def;

    particle->size = IntToFloat(def->size_gain * (def->life - particle->timer) /
                             def->life + def->size_start) * 1000.0f;
    velocity[0] = spark->velocity[0];
    velocity[1] = spark->velocity[1];
    velocity[2] = spark->velocity[2];
    FastVecScale(velocity, velocity, 0.98f);
    spark->velocity[0] = velocity[0];
    spark->velocity[1] = velocity[1];
    spark->velocity[2] = velocity[2];
    if (!g_hero_mode_state[0]) {
        Moby *owner = spark->owner;

        if (owner && (owner->state != MOBY_FREE) && (owner->state != MOBY_DELETED)) {
            offset[0] = spark->offset[0];
            offset[1] = spark->offset[1];
            offset[2] = spark->offset[2];
            FastVecAdd(offset, offset, velocity);
            spark->offset[0] = offset[0];
            spark->offset[1] = offset[1];
            spark->offset[2] = offset[2];
            matrix_mul_vec3(rotated, offset, spark->owner->rot_rows);
            FastVecAdd(particle->position, spark->owner->position, rotated);
        } else {
            part_kill(particle);
            return;
        }
    } else {
        FastVecAdd(particle->position, particle->position, velocity);
    }
    particle->spin++;
    particle->color = math_lerp_int_fraction(def->color_end, def->color_start,
                                (float)particle->timer / IntToFloat(def->life));
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
    }
}

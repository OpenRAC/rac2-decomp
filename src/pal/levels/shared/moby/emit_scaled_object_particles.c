#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/moby.h"
typedef struct {
    unsigned char pad_0[4];
    int mode;
    unsigned char pad_8[2];
    unsigned char alpha;
    unsigned char alpha_copy;
} ParticlePayload;
extern float g_effect_descriptor_default[] __attribute__((sda));
extern Particle *part_spawn_spinning_spark_pal(void *, float, float, float, int, void *, float, unsigned int, int);

/* Emits two particle groups scaled by the object's transformed basis length. */
void emit_scaled_object_particles_pal(Moby *object)
{
    float matrix[16], point[4], velocity[4];
    float weight, radius, energy;
    short type = object->oclass;

    if ((type != 0x2EE && type != 0xCE0) || object == 0)
        return;

    moby_transform_joint_point(object, 0, matrix);
    weight = FastVecLength(matrix) * 0.9746588468551636f;
    if (weight > 1.0f)
        weight = 1.0f;
    energy = weight * 44000.0f + 6000.0f;
    radius = weight * 0.02f + 0.01f;
    vec_scale_to_length(velocity, matrix + 8, weight * -0.025f + -0.025f);

    /* Larger smoke puffs with random spin. */
    {
        int i;
        short duration;
        int mode;
        unsigned char alpha;

        duration = 5;
        mode = 2;
        alpha = 0x50;
        FastVecAdd(point, matrix + 12, velocity);
        i = 1;
        do {
            Particle *particle;
            int spin;

            spin = math_random_int_below(16);
            if (math_random_int_below(2))
                spin = -spin;
            particle = part_spawn_spinning_spark_pal(point, radius, 1.0f, 0.75f, spin, g_effect_descriptor_default, energy, 0x503030FF, 0);
            if (particle != 0) {
                ParticlePayload *payload = &particle->data;

                particle->timer = duration;
                payload->mode = mode;
                payload->alpha = alpha;
                payload->alpha_copy = (*(unsigned char *)((char *)particle + 0xA));
            }
            i--;
        } while (i >= 0);
    }

    energy = weight * 25000.0f + 5000.0f;
    radius = weight * 0.015000000596046448f + 0.01f;
    vec_scale_to_length(velocity, matrix + 8, weight * -0.015000000596046448f + -0.01f);

    /* Smaller, short-lived sparks. */
    {
        short duration;
        int mode;
        unsigned char alpha;

        duration = 2;
        mode = 2;
        alpha = 0x7F;
        FastVecAdd(point, matrix + 12, velocity);
        {
            int j;

            j = 4;
            do {
                Particle *particle;

                particle = part_spawn_spinning_spark_pal(point, radius, 1.0f, 1.0f, 16, g_effect_descriptor_default, energy, 0x7FFFFFFF, 0);
                if (particle != 0) {
                    ParticlePayload *payload = &particle->data;

                    particle->timer = duration;
                    particle->spin = math_random_int_below(255);
                    payload->mode = mode;
                    payload->alpha = alpha;
                    payload->alpha_copy = (*(unsigned char *)((char *)particle + 0xA));
                }
                j--;
            } while (j >= 0);
        }
    }
}


#include "structs/particle.h"
#include "vector_math.h"

/* Particle.data of PARTICLE_GLOW_PULSE. */
typedef struct {
    f32 unk_00;
    f32 alpha; /* 0 to 1 */
    f32 turn; /* 1 is a whole turn */
    f32 alpha_direction; /* its sign changes when it is bright enough */
    f32 velocity[4];
} GlowPulse;

extern int func_001163B0(void); /* rand */
extern void copy_matrix_rotation(void *out, void *matrix);
extern u8 *g_spark_effect_byte; /* the picture */

/* Spawns a small glow of a random warm colour near a position. With a matrix it flies along the first axis of it at
   speed, without one to any side; it always sinks a little. */
void part_spawn_spark_effect(void *position, void *matrix, float speed)
{
    float local[4], offset[4], velocity[4], rotation[16];
    Particle *particle = part_alloc(PARTICLE_GLOW_PULSE);
    int red, green, blue;
    GlowPulse *glow;

    if (particle) {
        glow = (GlowPulse *)particle->data;
        offset[0] = math_random_float_range(-0.03f, 0.03f);
        offset[1] = math_random_float_range(-0.03f, 0.03f);
        offset[2] = 0;
        if (matrix) {
            copy_matrix_rotation(rotation, matrix);
            transform_vector(local, offset, rotation);
            FastVecAdd(particle->position, local, position);
        } else {
            FastVecAdd(particle->position, offset, position);
        }
        particle->position[2] -= 0.05f;
        /* There is never more green than red, or more blue than green, before the base is added. */
        red = func_001163B0() % 96;
        if (!red) {
            red = 1;
        }
        green = (func_001163B0() % red) % 64;
        if (!green) {
            green = 1;
        }
        blue = (func_001163B0() % green) % 48;
        particle->color = (red + 143) | ((green + 143) << 8) | ((blue + 111) << 16);
        particle->draw_range = PARTICLE_DRAW_RANGE(1.0f, 4);
        particle->blend = PARTICLE_ADDS;
        particle->shape = 0;
        particle->spin = 0;
        particle->texture = *g_spark_effect_byte;
        glow->alpha = math_random_float_range(0.0f, 0.0223456f) + 0.00001f;
        particle->size = math_random_float_range(10080.0f, 19950.0f);
        glow->turn = 0.0f;
        particle->timer = 252;
        glow->alpha_direction = 1.0f;
        qzero_nc(velocity);
        if (matrix) {
            velocity[0] = speed;
            velocity[2] = -0.0025f;
            matrix_mul_vec3(glow->velocity, velocity, matrix);
        } else {
            glow->velocity[0] = math_random_float_range(-speed, speed);
            glow->velocity[1] = math_random_float_range(-speed, speed);
            glow->velocity[2] = -0.0025f;
        }
    }
}

#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

extern char g_camera_l00_position[];
extern char g_default_vector[] MACRO_ADDR; /* 0, 0, 0 (assumed) */
/* Some names say something else than what the values are. */
extern float g_spark_burst_speed __attribute__((sda)); /* the size of a glow */
extern int g_spark_burst_color __attribute__((sda));
extern int g_spark_burst_angle_count __attribute__((sda)); /* its life in frames */
extern float g_spark_burst_depth __attribute__((sda)); /* how far away it starts */
extern float g_spark_second_speed __attribute__((sda)); /* the size of a cloud */
extern int g_spark_second_color __attribute__((sda));
extern int g_spark_second_alpha __attribute__((sda));

/* Turns vector around axis. */
extern Particle *SpawnSpinningSparkParticle(void *position, float jitter, float size_factor_min,
                                            float size_factor_max, float size, int spin_speed, void *velocity,
                                            int color, int carry);

/* Spawns a glow that starts somewhere on a circle around the line from the moby to the camera and flies into the moby.
   One call in three also spawns a cloud that hangs half a unit behind the moby. */
void part_spawn_spark_burst_away_from_camera(Moby *moby)
{
    union {
        Quad q;
        float f[4];
    } up_offset;
    float to_camera[4], offset[4], position[4], velocity[4];
    int life;
    int spin_speed;
    float speed;
    Particle *particle;

    up_offset.q = 0;
    up_offset.f[2] = g_spark_burst_depth;
    FastVecSub(to_camera, g_camera_l00_position, moby->position);
    math_apply_axis_rotation_to_quat(offset, &up_offset, to_camera, math_random_angle());
    FastVecAdd(position, moby->position, offset);
    spin_speed = math_random_int_below(16);
    if (math_random_int_below(2)) {
        spin_speed = -spin_speed;
    }
    life = g_spark_burst_angle_count;
    speed = g_spark_burst_depth / IntToFloat(life);
    vec_scale_to_length(velocity, offset, -speed);
    particle = SpawnSpinningSparkParticle(position, 0.5f, 1.0f, 0.99f, g_spark_burst_speed * PARTICLE_SIZE_ONE,
                                          spin_speed, velocity, g_spark_burst_color, 0);
    if (particle) {
        FadingPuff *puff = (FadingPuff *)particle->data;

        particle->timer = life;
        puff->state = PUFF_FADES_IN_TO_MAX;
        puff->max_alpha = 127;
        puff->max_timer = particle->timer;
    }
    if (math_random_int_below(3) == 0) {
        vec_scale_to_length(to_camera, to_camera, -0.5f);
        FastVecAdd(position, moby->position, to_camera);
        particle = SpawnSpinningSparkParticle(position, 0.1f, 1.0f, 0.8f, g_spark_second_speed * PARTICLE_SIZE_ONE,
                                              spin_speed, g_default_vector,
                                              (g_spark_second_color & PARTICLE_RGB) | (g_spark_second_alpha << 24),
                                              0);
        if (particle) {
            FadingPuff *puff = (FadingPuff *)particle->data;

            particle->timer = 60;
            particle->blend = PARTICLE_BLENDS;
            puff->state = PUFF_FADES_IN_TO_MAX;
            puff->max_alpha = g_spark_second_alpha;
            puff->max_timer = particle->timer;
        }
    }
}

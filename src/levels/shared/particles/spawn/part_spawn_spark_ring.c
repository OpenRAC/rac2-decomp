/* KEPT: built with -g (config/cflags.txt), for the nop that its line label puts before the divide. */
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/particles/fading_puff.h"
#include "vector_math.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union {
    Quadword bits;
    float f[4];
} Vec4;

extern float g_spark_ring_axis_z __attribute__((sda)); /* the radius the ring is turned from */
extern int g_spark_ring_spark_count __attribute__((sda));
extern u16 g_spark_ring_effect_id __attribute__((sda)); /* how long a puff lives, not an id */
extern float g_spark_ring_speed __attribute__((sda)); /* units per second */
extern float g_spark_ring_size __attribute__((sda));
extern int g_spark_ring_spin_param __attribute__((sda)); /* the colour, not a spin */
extern u8 g_spark_ring_alpha __attribute__((sda));
extern float g_spark_ring_scale __attribute__((sda)); /* how much a puff grows each frame, at most */
extern float g_camera_l00_position[];

/* out = vector turned around axis. */
/* KEPT: the floats stand between the others; they go to registers of their own. */
extern Particle *SpawnSpinningSparkParticle(void *position, float jitter, float min_growth, float max_growth,
                                            float size, int spin_speed, void *velocity, int color, int position_w);

/* Throws a ring of puffs out from a moby, spread evenly around the line to the camera, so that the ring faces the
   camera. */
void part_l00_spawn_spark_ring(Moby *moby)
{
    Vec4 radius;
    Vec4 to_camera;
    Vec4 direction;
    Vec4 velocity;
    float angle_step;
    int i;

    radius.bits = 0;
    radius.f[2] = g_spark_ring_axis_z;
    FastVecSub(&to_camera, g_camera_l00_position, moby->position);
    angle_step = 6.2831855f / IntToFloat(g_spark_ring_spark_count);
    for (i = 0; i < g_spark_ring_spark_count; i++) {
        Particle *particle;
        int spin_speed;

        math_apply_axis_rotation_to_quat(&direction, &radius, &to_camera, (float)i * angle_step);
        vec_scale_to_length(&velocity, &direction, g_spark_ring_speed * (1.0f / 60.0f));
        spin_speed = math_random_int_below(16);
        if (math_random_int_below(2) != 0) {
            spin_speed = -spin_speed;
        }
        particle = SpawnSpinningSparkParticle(moby->position, 0.5f, 1.0f, g_spark_ring_scale,
                                              g_spark_ring_size * PARTICLE_SIZE_ONE, spin_speed, &velocity,
                                              g_spark_ring_spin_param, 0);
        if (particle != 0) {
            FadingPuff *puff = (FadingPuff *)particle->data;

            particle->timer = g_spark_ring_effect_id;
            puff->state = PUFF_FADES_OUT_FROM_MAX;
            puff->max_alpha = g_spark_ring_alpha;
            puff->max_timer = particle->timer;
        }
    }
}

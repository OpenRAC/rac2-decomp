#include "structs/particle.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[4];
    s32 color_start;
    s32 color_end;
    s16 life; /* what the timer started with */
    s16 has_trail; /* it drops smaller sparks */
    f32 size; /* at the start */
} TrailingSpark;

extern int moby_forward_two_values_and_amount(int from, int to, float amount);
extern void *part_spawn_trailing_spark(void *position, void *velocity, int color, int color_end, int life,
                                       int has_trail, float size);
extern int g_game_time __attribute__((sda));

/* Updates a spark that falls, shrinks and changes colour until its time is up. One with a trail drops a smaller spark
   every second frame. */
void part_update_trailing_spark(Particle *particle)
{
    TrailingSpark *spark = (TrailingSpark *)particle->data;
    float inverse_life;
    float speed;
    float unused_position[4] __attribute__((aligned(16)));
    float trail_velocity[4] __attribute__((aligned(16)));
    float random[4] __attribute__((aligned(16)));

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    inverse_life = 1.0f / IntToFloat(spark->life);
    particle->size = IntToFloat(particle->timer) * spark->size * inverse_life;
    particle->color = moby_forward_two_values_and_amount(spark->color_end, spark->color_start,
                                                         IntToFloat(particle->timer) * inverse_life);
    FastVecAdd(particle->position, particle->position, spark->velocity);
    spark->velocity[2] -= 0.001f;
    /* KEPT: nothing reads this copy, but the game makes it. */
    qcopy(unused_position, particle->position);
    if ((spark->has_trail != 0) && (g_game_time & 1)) {
        /* KEPT: qzero here, and qcopy for the copy below, give other code. */
        *(Quad *)random = 0;
        random[0] = math_random_float_range(-1.0f, 1.0f);
        random[1] = math_random_float_range(-1.0f, 1.0f);
        random[2] = math_random_float_range(-1.0f, 1.0f);
        *(Quad *)trail_velocity = *(Quad *)random;
        speed = FastVecLength(spark->velocity);
        vec_scale_to_length(trail_velocity, trail_velocity, speed * math_random_float_range(0.21f, 0.25f));
        FastVecAdd(trail_velocity, trail_velocity, spark->velocity);
        FastVecScale(trail_velocity, trail_velocity, math_random_float_range(0.75f, 0.95f));
        part_spawn_trailing_spark(particle->position, trail_velocity, particle->color, spark->color_end,
                                  math_random_int_range(15, 20), 0, particle->size);
    } else {
        FastVecScale(spark->velocity, spark->velocity, 0.96f);
    }
}

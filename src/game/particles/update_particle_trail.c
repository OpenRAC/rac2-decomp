#include "structs/particle.h"
#include "vector_math.h"

typedef unsigned int U128 __attribute__((mode(TI)));
typedef union { U128 q; float f[4]; } Vector;

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    s32 start_color;
    s32 end_color;
    s16 life; /* what the timer started with */
    s16 has_trail; /* it throws off sparks */
} SparkTrail;

/* FastTweenColor */
extern int moby_forward_two_values_and_amount(int from, int to, float amount);
extern void vec_transform_or_copy(void *out, void *vector);
extern int g_game_time[] __attribute__((sda));
extern void *part_spawn_spark(void *position, void *velocity, int color, int end_color, int life, int has_trail,
                              int texture, int blend, int position_w, float size);

/* Updates a spark that falls and changes its colour. One with a trail throws off a smaller spark in every second frame;
   in the others, and without a trail, it slows down. */
void UpdateParticleTrail(Particle *particle) {
    Vector unused_position, velocity, random;
    SparkTrail *trail = (SparkTrail *)particle->data;
    float life_left, speed;
    int life;

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    life_left = IntToFloat(particle->timer);
    life_left /= IntToFloat(trail->life);
    particle->color = moby_forward_two_values_and_amount(trail->end_color, trail->start_color, life_left);
    FastVecAdd(particle->position, particle->position, trail->velocity);
    trail->velocity[2] -= trail->gravity;
    qcopy(&unused_position, particle->position);
    /* Not 0: from its second frame on it moves along with what the hero stands on (assumed). */
    if (particle->position[3] != 0.0f) {
        if (particle->position[3] == 2.0f) {
            vec_transform_or_copy(particle->position, particle->position);
        }
        particle->position[3] = 2.0f;
    }
    if (trail->has_trail && (g_game_time[0] & 1)) {
        random.q = 0;
        random.f[0] = math_random_float_range(-1.0f, 1.0f);
        random.f[1] = math_random_float_range(-1.0f, 1.0f);
        random.f[2] = math_random_float_range(-1.0f, 1.0f);
        velocity.q = random.q;
        speed = FastVecLength(trail->velocity);
        vec_scale_to_length(&velocity, &velocity, speed * math_random_float_range(0.15f, 0.25f));
        FastVecAdd(&velocity, &velocity, trail->velocity);
        FastVecScale(&velocity, &velocity, math_random_float_range(0.75f, 0.95f));
        life = math_random_int_range(15, 30);
        part_spawn_spark(particle->position, &velocity, particle->color, trail->end_color, life, 0, particle->texture,
                         particle->blend, FloatToInt(particle->position[3]), particle->size);
    } else {
        FastVecScale(trail->velocity, trail->velocity, 0.96f);
    }
}

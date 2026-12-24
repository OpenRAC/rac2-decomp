#include "structs/particle.h"
#include "vector_math.h"

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[3];
    f32 gravity;
    s32 color_start;
    s32 color_end;
    s16 life; /* what the timer started with */
    s16 has_trail; /* it throws off small sparks */
    f32 start_size;
} SparkMotion;

typedef int Quad __attribute__((mode(TI)));

extern int g_game_time SDATA(D_001B1688);
extern int g_ground_check_inhibit;

extern int moby_forward_two_values_and_amount(int, int, float);
extern void *part_spawn_spark(void *position, void *velocity, int color, int color_end, float size, int life,
                              int has_trail, int texture, int blend, int unk_weight);
extern void cam_compute_view_direction(void *, void *, int);
extern void vec_transform_or_copy(void *out, void *vector);

/* Updates a spark: it falls, shrinks and changes its colour. A spark with a trail throws off smaller ones in every
   second frame. */
void part_update_spark(Particle *particle)
{
    SparkMotion *motion = (SparkMotion *)particle->data;
    float *position;
    float *child;
    float size;
    float speed;
    float life;
    float unused[4] __attribute__((aligned(16)));
    float gravity[4] __attribute__((aligned(16)));
    float child_velocity[4] __attribute__((aligned(16)));
    float random_dir[4] __attribute__((aligned(16)));
    int child_life;

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    size = IntToFloat(particle->timer);
    life = IntToFloat(motion->life);
    particle->size = size * motion->start_size / life;
    particle->color = moby_forward_two_values_and_amount(motion->color_end, motion->color_start,
                                                         IntToFloat(particle->timer) / IntToFloat(motion->life));
    FastVecAdd(particle->position, particle->position, motion->velocity);
    position = particle->position;
    if (g_ground_check_inhibit) {
        cam_compute_view_direction(position, gravity, 0);
        FastVecScale(gravity, gravity, motion->gravity);
        FastVecAdd(motion->velocity, motion->velocity, gravity);
    } else {
        motion->velocity[2] -= motion->gravity;
    }
    qcopy(unused, position); /* KEPT: nothing reads the copy, but the game makes it. */
    if (particle->position[3] != 0.0f) {
        if (particle->position[3] == 2.0f) {
            vec_transform_or_copy(position, position);
        }
        particle->position[3] = 2.0f;
    }
    if (motion->has_trail && (g_game_time & 1)) {
        *(Quad *)random_dir = 0;
        random_dir[0] = math_random_float_range(-1.0f, 1.0f);
        random_dir[1] = math_random_float_range(-1.0f, 1.0f);
        random_dir[2] = math_random_float_range(-1.0f, 1.0f);
        *(Quad *)child_velocity = *(Quad *)random_dir;
        speed = FastVecLength(motion->velocity);
        child = child_velocity;
        speed *= math_random_float_range(0.15f, 0.25f);
        vec_scale_to_length(child, child, speed);
        FastVecAdd(child, child, motion->velocity);
        FastVecScale(child, child, math_random_float_range(0.75f, 0.95f));
        child_life = math_random_int_range(15, 30);
        part_spawn_spark(position, child, particle->color, motion->color_end, particle->size, child_life, 0,
                         particle->texture, particle->blend, FloatToInt(particle->position[3]));
    } else {
        FastVecScale(motion->velocity, motion->velocity, 0.96f);
    }
}

#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/spark.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/particles.h"

extern int g_level_frame_count SDATA(D_001B1688);
extern int g_spherical_world;
extern void *part_spawn_spark(void *position, void *velocity, int color, int color_end, float size, int life,
                              int has_trail, int texture, int blend, int unk_weight);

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
    particle->color = color_tween(motion->color_end, motion->color_start,
                                                         IntToFloat(particle->timer) / IntToFloat(motion->life));
    FastVecAdd(particle->position, particle->position, motion->velocity);
    position = particle->position;
    if (g_spherical_world) {
        gravity_get_up_direction(position, gravity, 0);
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
    if (motion->has_trail && (g_level_frame_count & 1)) {
        *(VecQuad *)random_dir = 0;
        random_dir[0] = math_random_float_range(-1.0f, 1.0f);
        random_dir[1] = math_random_float_range(-1.0f, 1.0f);
        random_dir[2] = math_random_float_range(-1.0f, 1.0f);
        vec_copy(child_velocity, random_dir);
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

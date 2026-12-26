#include "common.h"
#include "structs/particle.h"
#include "structs/vector.h"
#include "structs/particles/spark.h"
#include "vector_math.h"


/* Particle.position[3]: not 0, the particle moves along with what the hero stands on (assumed), from its second frame
   on. */
#define CARRIED_FROM_NOW 2.0f

extern int math_lerp_int_fraction(int from, int to, float amount);
extern void vec_transform_or_copy(void *out, void *position);
extern Particle *part_spawn_spark(void *position, void *velocity, int color, int end_color, int life, int has_trail,
                                  int texture, int blend, float size, int position_w);
extern int g_frame_l00_counter MACRO_ADDR;

/* Moves a falling spark and blends its colour over its life. One with a trail throws off a smaller spark every other
   frame; without one it slows down. */
void part_update_spark_shedder(Particle *particle)
{
    float old_position[4], trail_velocity[4], direction[4];
    SparkMotion *spark = (SparkMotion *)particle->data;
    float *position;
    float *place;
    float life_ratio, speed;
    int trail_life;

    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    place = particle->position;
    life_ratio = IntToFloat(particle->timer);
    life_ratio = life_ratio / IntToFloat(spark->life);
    particle->color = math_lerp_int_fraction(spark->color_end, spark->color_start, life_ratio);
    FastVecAdd(place, place, spark);
    spark->velocity[2] -= spark->gravity;
    qcopy(old_position, place); /* nothing reads it */
    position = place;
    if (particle->position[3] != 0.0f) {
        if (particle->position[3] == CARRIED_FROM_NOW) {
            vec_transform_or_copy(position, position);
        }
        particle->position[3] = CARRIED_FROM_NOW;
    }
    if (spark->has_trail && (g_frame_l00_counter & 1)) {
        *(VecQuad *)direction = 0;
        direction[0] = math_random_float_range(-1.0f, 1.0f);
        direction[1] = math_random_float_range(-1.0f, 1.0f);
        direction[2] = math_random_float_range(-1.0f, 1.0f);
        *(VecQuad *)trail_velocity = *(VecQuad *)direction;
        speed = FastVecLength(spark);
        vec_scale_to_length(trail_velocity, trail_velocity, speed * math_random_float_range(0.15f, 0.25f));
        FastVecAdd(trail_velocity, trail_velocity, spark);
        FastVecScale(trail_velocity, trail_velocity, math_random_float_range(0.75f, 0.95f));
        trail_life = math_random_int_range(15, 30);
        part_spawn_spark(position, trail_velocity, particle->color, spark->color_end, trail_life, 0, particle->texture,
                         particle->blend, particle->size, FloatToInt(particle->position[3]));
    } else {
        FastVecScale(spark, spark, 0.96f);
    }
}

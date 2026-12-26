#include "structs/particle.h"
#include "names.h"
#include "structs/moby.h"
#include "structs/particles/spark.h"
#include "vector_math.h"

typedef int TI128 __attribute__((mode(TI)));
typedef union {
    TI128 q;
    float f[4];
} Vec;

#define ORANGE 0x407FFF
#define FAINT 64
#define BRIGHT 96

extern int func_001163B0(void); /* rand */
extern Particle *part_spawn_cloud(void *position, void *velocity, int life, int alpha, unsigned int rgb,
                                  int spin_speed, float size, float size_step, float velocity_scale, float up_speed,
                                  float carry);
extern Particle *part_spawn_spark(void *position, void *velocity, unsigned int color, int end_color, int life,
                                  int has_trail, int texture, int blend, int position_w, float size);
extern Vec g_hero_state_block; /* the hero's up direction */
extern u8 *g_part_tex_l00_by_type[]; /* the pictures of each particle type */

/* KEPT: through a pointer: only then does retail's conditional move come out, with 64 loaded inside the loop. */
static inline void pick_alpha(int *alpha)
{
    if (func_001163B0() & 2) {
        *alpha = FAINT;
    } else {
        *alpha = BRIGHT;
    }
}

/* Leaves a trail of small shrinking orange clouds from one point to another, ten for each unit the moby moves in a
   frame. Now and then also throws a spark back from the moby. */
void part_spawn_spark_trail_between_points(Moby *moby, Vec *from, Vec *to)
{
    Vec start, end, velocity, point, step, spark_velocity;
    Vec *start_pointer = &start, *end_pointer = &end;
    f32 *moby_velocity = moby->pvars;
    Particle *particle;
    u8 **textures;
    float length, count_float, size_step, down_speed;
    int count, alpha, life, spin_speed;

    start_pointer->q = from->q;
    end_pointer->q = to->q;
    length = FastVecLength(moby_velocity);
    count = FloatToInt(length * 10.0f);
    qcopy(&point, end_pointer);
    FastVecSub(&step, start_pointer, end_pointer);
    count_float = IntToFloat(count);
    vec_scale_to_length(&step, &step, length / count_float);
    textures = g_part_tex_l00_by_type;
    if (count > 0) {
        do {
            spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 3.0f));
            down_speed = -(math_random_float_range(0.1f, 0.2f) * 0.016666668f /* 1 / 60 */);
            FastVecScale(&velocity, &g_hero_state_block, down_speed);
            life = math_random_int_range(30, 45);
            size_step = -math_random_float_range(500.0f, 1000.0f);
            pick_alpha(&alpha);
            particle = part_spawn_cloud(&point, &velocity, life, alpha, ORANGE, spin_speed, 0.2f * PARTICLE_SIZE_ONE,
                                        size_step, 1.0f, 0.0f, 0.0f);
            FastVecAdd(&point, &point, &step);
            if (particle) {
                particle->texture = textures[PARTICLE_FADING_PUFF][0];
                if (alpha == FAINT) {
                    particle->blend = PARTICLE_ADDS;
                } else {
                    particle->blend = PARTICLE_BLENDS;
                }
            }
        } while (--count);
    }
    if (math_random_int_below(4) == 0) {
        Particle *spark;

        FastVecScale(&spark_velocity, moby_velocity, -0.033333335f);
        vec_add_random_offset(&spark_velocity, 0.016666668f);
        spark_velocity.f[2] += 0.025000002f;
        life = math_random_int_range(30, 45);
        spark = part_spawn_spark(moby->position, &spark_velocity, 0x7F000000 | ORANGE, 255, life, 0, -1, -1, 0,
                                 31500.002f);
        if (spark) {
            ((SparkMotion *)spark->data)->gravity = 0.0016666667f;
            spark->texture = **(g_part_tex_l00_by_type + PARTICLE_SIZE_ALPHA_TWEEN);
        }
    }
}

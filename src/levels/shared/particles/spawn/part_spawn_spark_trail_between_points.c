#include "common.h"
#include "units.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/particles/spark.h"
#include "vector_math.h"
#include "game/math.h"

extern struct Particle *part_spawn_cloud(struct Moby *position, void *velocity, int life, int alpha, int rgb,
    int spin_speed, float size, float size_step, float velocity_scale, float up_speed, float carry);


#define ORANGE 0x407FFF
#define FAINT 64
#define BRIGHT 96

extern Particle *part_spawn_spark(void *position, void *velocity, unsigned int color, int end_color, float size, int life, int has_trail, int texture, int blend, int position_w);
extern u8 *g_particle_texture_table_l00[]; /* the pictures of each particle type */

/* KEPT: through a pointer: only then does retail's conditional move come out, with 64 loaded inside the loop. */
static inline void pick_alpha(int *alpha)
{
    if (rand() & 2) {
        *alpha = FAINT;
    } else {
        *alpha = BRIGHT;
    }
}

/* Leaves a trail of small shrinking orange clouds from one point to another, ten for each unit the moby moves in a
   frame. Now and then also throws a spark back from the moby. */
void part_spawn_spark_trail_between_points(Moby *moby, Vec4 *from, Vec4 *to)
{
    Vec4 start, end, velocity, point, step, spark_velocity;
    Vec4 *start_pointer = &start, *end_pointer = &end;
    f32 *moby_velocity = moby->pvars;
    Particle *particle;
    u8 **textures;
    float length, count_float, size_step, down_speed;
    int count, alpha, life, spin_speed;

    start_pointer->q = (VecQuad)from->q;
    end_pointer->q = (VecQuad)to->q;
    length = FastVecLength(moby_velocity);
    count = FloatToInt(length * 10.0f);
    qcopy(&point, end_pointer);
    FastVecSub(&step, start_pointer, end_pointer);
    count_float = IntToFloat(count);
    vec_scale_to_length(&step, &step, length / count_float);
    textures = g_particle_texture_table_l00;
    if (count > 0) {
        do {
            spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 3.0f));
            down_speed = -(math_random_float_range(0.1f, 0.2f) * PER_SEC(1) /* 1 / 60 */);
            FastVecScale(&velocity, g_hero.gravity_dir, down_speed);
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

        FastVecScale(&spark_velocity, moby_velocity, -PER_SEC(2));
        vec_add_random_offset(&spark_velocity, PER_SEC(1));
        spark_velocity.f[2] += PER_SEC(1.5f);
        life = math_random_int_range(30, 45);
        spark = part_spawn_spark(moby->position, &spark_velocity, 0x7F000000 | ORANGE, 255, 31500.002f, life, 0, -1, -1, 0);
        if (spark) {
            ((SparkMotion *)spark->data)->gravity = PER_SEC_SQ(6);
            spark->texture = **(g_particle_texture_table_l00 + PARTICLE_SIZE_ALPHA_TWEEN);
        }
    }
}

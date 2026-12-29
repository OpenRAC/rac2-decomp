#include "common.h"
#include "structs/particle.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
#include "game/math.h"
/* part_spawn_spark_trail_between_points_pal, the PAL copy of part_spawn_spark_trail_between_points: the same C, with the
   per-frame float rates and the puff's life range at 50 Hz, and the particle's
   life scaled as it is passed. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern char *part_spawn_cloud_pal(void *pos, void *vel, int life, int alpha, unsigned int colour, int n,
                           float a, float b, float c, float d, float e);
extern char *part_spawn_spark_pal(void *pos, void *vel, unsigned int colour, int a, int life, int b, int c,
                           int d, int e, float f);
extern u8 *g_particle_texture_table_l00[];

static inline void pickSegmentAlpha(int *alpha)
{
    if (rand() & 2)
        *alpha = 64;
    else
        *alpha = 96;
}

/* Spawns particles at steps of a tenth of a unit along the segment from a to b,
   each with a random size, drift, life and one of two alphas; one time in four
   it also spawns a slow puff at the object. */
void part_spawn_spark_trail_between_points_pal(Moby *moby, Vec4 *from, Vec4 *to)
{
    Vec4 start, end, velocity, point, step, extra;
    Vec4 *start_pointer = &start, *end_pointer = &end;
    f32 *moby_velocity = moby->pvars;
    Particle *particle;
    char *effect_defs;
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
    effect_defs = g_particle_texture_table_l00;
    if (count > 0) do {
        spin_speed = FloatToInt(math_random_signed_float_range(1.0f, 3.0f));
        down_speed = -(math_random_float_range(0.1f, 0.2f) * PAL_SPEED(PER_SEC(1)));
        FastVecScale(&velocity, g_hero.gravity_dir, down_speed);
        life = math_random_int_range(30, 45);
        size_step = -math_random_float_range(500.0f, 1000.0f);
        pickSegmentAlpha(&alpha);
        particle = part_spawn_cloud_pal(&point, &velocity, PAL_FRAMES(life), alpha, 0x407fff, spin_speed, 42000.0f, size_step, 1.0f, 0.0f, 0.0f);
        FastVecAdd(&point, &point, &step);
        if (particle) {
            particle->texture = **(unsigned char **)(effect_defs + 0x5C);
            if (alpha == 64)
                particle->blend = PARTICLE_ADDS;
            else
                particle->blend = PARTICLE_BLENDS;
        }
    } while (--count);
    if (math_random_int_below(4) == 0) {
        Particle *spark;

        FastVecScale(&extra, moby_velocity, -PAL_SPEED(PER_SEC(2)));
        vec_add_random_offset(&extra, PAL_SPEED(PER_SEC(1)));
        extra.f[2] += 0.030000001f;
        life = math_random_int_range(25, 37);
        spark = part_spawn_spark_pal(moby->position, &extra, 0x7f407fff, 255, life, 0, -1, -1, 0, 31500.002f);
        if (spark) {
            *(float *)&spark->data[12] = 0.0024f;
            spark->texture = **(g_particle_texture_table_l00 + PARTICLE_SIZE_ALPHA_TWEEN);
        }
    }
}

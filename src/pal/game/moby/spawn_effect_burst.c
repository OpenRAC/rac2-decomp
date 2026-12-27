#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
/* spawn_effect_burst_pal, the PAL copy of SpawnEffectBurst: the same C, where 15 becomes 12 (the 50 Hz scale of a
 * count), the spread is multiplied by 1.2 (6/5, per-frame speed at 50 Hz), and 0.3f is written in the product. */
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/particles.h"

extern float g_beam_particle_speed __attribute__((sda));

extern void *part_spawn_ground_effect(void *, float, float, s32, s32, s32, s32, void *, float, s32);

/* Sprays a burst of small coloured spark particles from just in front of the object (PAL copy). */
void spawn_effect_burst_pal(Moby *moby, int count)
{
    Vec4 origin;
    Vec4 spark_vel;
    int i;

    origin.q = 0;
    origin.f[1] = -0.9f;
    matrix_mul_vec3(&origin, &origin, moby->rot_rows[0]);
    FastVecAdd(&origin, &origin, moby->position);
    for (i = 0; i < count; i++) {
        int spin;
        int colour;
        float size;
        float life;
        vec_random_direction(&spark_vel, 0.0f, g_beam_particle_speed * 1.2f);
        spark_vel.f[0] = math_fabs(spark_vel.f[0]);
        matrix_mul_vec3(&spark_vel, &spark_vel, g_hero.basis);
        spin = math_random_int_range(-8, 8);
        size = math_random_float_range(0.2f, 0.6f);
        life = size * 0.3f;
        colour = beam_get_glow_color() | 0x7F000000;
        part_spawn_ground_effect(&origin, life, size, 12, colour, 0, spin, &spark_vel, 0.0f, 0);
        colour = 0x307F7F7F;
        part_spawn_ground_effect(&origin, size * 0.15f, size * 0.5f, 12, colour, 0, -spin, &spark_vel, 0.0f, 0);
    }
}

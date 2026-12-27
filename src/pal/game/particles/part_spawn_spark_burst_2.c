#include "common.h"
#include "structs/vector.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/particles.h"

extern Vec4 g_zero_vector __attribute__((sda));
extern unsigned char *g_particle_texture_table[];
extern VecQuad hero_copy_vector_to_out(int, VecQuad *);
extern VecQuad hero_copy_vector_to_out(int, VecQuad *);

/* Spawns eight pairs of coloured puffs around a point halfway along direction (PAL: same as USA v1.01). */
void part_spawn_spark_burst_2_pal(VecQuad *position, void *direction)
{
    Vec4 center;
    float offset[4];
    float place[3];
    float size = 84000.0f;
    int i;
    int spin_speed;
    Particle *particle;

    qcopy(&center, position);
    FastVecScale(offset, direction, 0.5f);
    FastVecAdd(&center, &center, offset);
    i = 8;
    do {
        i--;
        place[0] = center.f[0] + math_random_signed_float_range(0.0f, 0.1f);
        place[1] = center.f[1] + math_random_signed_float_range(0.0f, 0.1f);
        place[2] = center.f[2] + math_random_signed_float_range(0.0f, 0.1f);
        spin_speed = math_random_int_below(0xFF);
        particle = part_spawn_gravity_fade(place, &g_zero_vector, 8, 0x407FFF, spin_speed, 0x7F, 0, size, size, 0.0f, 1);
        if (particle != 0)
            particle->texture = g_particle_texture_table[92][5];
        particle = part_spawn_gravity_fade(place, &g_zero_vector, 8, 0x406080, spin_speed, 0x7F, 0, size, size, 0.0f, 1);
        if (particle != 0)
            particle->texture = g_particle_texture_table[53][0];
    } while (i >= 0);
}

extern u8 *part_spawn_cloud_pal(f32 *pos, f32 *sym, s32 a2, s32 a3, u32 color, s32 alpha, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16);
extern u8 *g_part_tex_flash_puffs_table;

/* Spawns two flash puffs and one coloured puff near pos, sized by scale. */
void part_spawn_flash_puffs_pal(f32 *position, f32 scale)
{
    f32 place[3];
    f32 size = scale * 6300.0f;
    Particle *flash;
    s32 i;
    for (i = 1; i >= 0; i--) {
    place[0] = position[0] + math_random_signed_float_range(0.0f, 0.04f);
    place[1] = position[1] + math_random_signed_float_range(0.0f, 0.04f);
    place[2] = position[2] + math_random_signed_float_range(0.0f, 0.04f);
    part_spawn_cloud_pal(place, (float *)&g_zero_vector, 12, 0x5F, 0x7F7F7F, FloatToInt(math_random_signed_float_range(1.0f, 3.0f)), size, 500.0f, 1.0f, 0.0f, 0.0f);
    }
    flash = part_spawn_cloud_pal(place, (float *)&g_zero_vector, 12, 0x7F, 0x407FFF, FloatToInt(math_random_signed_float_range(1.0f, -1.0f)), size * 0.8f, 500.0f, 1.0f, 0.0f, 0.0f);
    if (flash != 0) {
        flash->texture = g_part_tex_flash_puffs_table[5];
    }
}

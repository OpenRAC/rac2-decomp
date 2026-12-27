#include "common.h"
#include "pal_frames.h"
#include "vector_math.h"
/* spawn_opposed_particles_pal, the PAL copy of SpawnOpposedParticles: the same C, where scale (u32)a3; wrap (u32)a1 PAL_FRAMES({e}). */
#include "structs/vector.h"

extern void *part_spawn_ground_effect(void *, u32, void *, f32, f32, u32, s32, void *, f32, s32);
extern Vec4 g_zero_vector_l02 __attribute__((sda));

/* Spawn one particle and, when both secondary parameters are set, its opposite. */
void spawn_opposed_particles_pal(void *position, void *ticks_a, void *color_a, void *ticks_b, void *color_b)
{
    VecQuad pos_copy;
    float size;
    int spin_sign;

    pos_copy = *(VecQuad *)position;
    size = math_random_float_range(2.0f, 4.0f);
    spin_sign = math_random_int_below(2);
    if (spin_sign == 0)
        spin_sign--;
    part_spawn_ground_effect(&pos_copy, PAL_FRAMES((u32)ticks_a), color_a, size * 0.3f, size, 0, spin_sign, &g_zero_vector_l02, 0.0f, 0);
    if (ticks_b != 0 && color_b != 0)
        part_spawn_ground_effect(&pos_copy, PAL_FRAMES((u32)ticks_b), color_b, size * 0.04f, size * 0.4f, 1, -spin_sign, &g_zero_vector_l02, 0.0f, 0);
}

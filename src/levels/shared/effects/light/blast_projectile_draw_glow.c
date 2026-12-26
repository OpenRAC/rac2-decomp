#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

extern int g_blast_ground_effect_type_a __attribute__((sda));
extern int g_blast_ground_effect_type_b __attribute__((sda));
extern int g_blast_glow_param_a __attribute__((sda));
extern int g_blast_glow_param_b __attribute__((sda));
extern f32 g_blast_glow_size_scale __attribute__((sda));
extern f32 g_blast_glow_size_factor __attribute__((sda));
extern void ref_L12_004081F8_00(u8 *, int, f32, int, int, f32, f32, int, u8 *);

/* The gfx_draw_two_layered_sprites pair of glow layers with the sizes scaled by the level's factors. */
/* Draws the two glow layers around a blast projectile. */
void blast_projectile_draw_glow(Moby *moby) {
    ref_L12_004081F8_00(moby->position, g_blast_ground_effect_type_a, g_blast_glow_size_scale * moby->scale,
                        math_random_int_range(0x5F, 0x6F), g_blast_glow_param_a, math_random_angle(),
                        1.0f, 2, moby);
    {
        f32 size = g_blast_glow_size_scale * moby->scale * g_blast_glow_size_factor;

        ref_L12_004081F8_00(moby->position, g_blast_ground_effect_type_b, size,
                            math_random_int_range(0x6F, 0x7F), g_blast_glow_param_b,
                            math_random_angle(), 1.0f, 2, moby);
    }
}

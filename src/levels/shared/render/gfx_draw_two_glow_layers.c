#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

extern int g_snivelak_glow_texture_a __attribute__((sda));
extern int g_snivelak_glow_texture_b __attribute__((sda));
extern int g_glow_layer_texture_a __attribute__((sda));
extern int g_glow_layer_texture_b __attribute__((sda));
extern f32 g_glow_size_scale __attribute__((sda));
extern f32 g_glow_size_factor __attribute__((sda));
extern void gfx_draw_beam_quads_glows(u8 *, int, f32, int, f32, f32, int, int, u8 *);

/* The level-16 copy of blast_projectile_draw_glow: the gfx_draw_two_layered_sprites pair of glow layers with the sizes scaled by the level's factors. */
/* Draws two glow layers at the object's position with random brightness. */
void gfx_draw_two_glow_layers(Moby *object) {
    gfx_draw_beam_quads_glows(object->position, g_snivelak_glow_texture_a, g_glow_size_scale * object->scale, math_random_int_range(0x5F, 0x6F), math_random_angle(), 1.0f, g_glow_layer_texture_a, 2, object);
    {
        f32 size = g_glow_size_scale * object->scale * g_glow_size_factor;

        gfx_draw_beam_quads_glows(object->position, g_snivelak_glow_texture_b, size, math_random_int_range(0x6F, 0x7F), math_random_angle(), 1.0f, g_glow_layer_texture_b, 2, object);
    }
}

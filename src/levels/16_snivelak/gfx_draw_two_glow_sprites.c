#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

extern void gfx_draw_beam_quads_glows_alt(void *, int, float, int, float, float, int, int, void *);
extern float g_dust_puff_scale_l16 __attribute__((sda));
extern float g_dust_puff_scale_mul_l16 __attribute__((sda));
extern int g_dust_puff_beam_flags_l16 __attribute__((sda));
extern int g_dust_puff_beam_flags_alt_l16 __attribute__((sda));
extern int g_dust_puff_effect_main_l16 __attribute__((sda));
extern int g_dust_puff_effect_side_l16 __attribute__((sda));
/* Draws two glowing sprites at the object, one bigger than the other. */
void gfx_draw_two_glow_sprites(Moby *object) {
    int value;
    int value2;
    float scale;
    float scale2;
    float random;
    scale = g_dust_puff_scale_l16;
    scale *= object->scale;
    value = math_random_int_range(95, 111);
    random = math_random_angle();
    gfx_draw_beam_quads_glows_alt(object->position, g_dust_puff_effect_main_l16, scale, value, random, 1.0f, g_dust_puff_beam_flags_l16, 2, object);
    scale2 = g_dust_puff_scale_l16;
    scale2 *= object->scale;
    scale2 *= g_dust_puff_scale_mul_l16;
    value2 = math_random_int_range(111, 127);
    random = math_random_angle();
    gfx_draw_beam_quads_glows_alt(object->position, g_dust_puff_effect_side_l16, scale2, value2, random, 1.0f, g_dust_puff_beam_flags_alt_l16, 2, object);
}

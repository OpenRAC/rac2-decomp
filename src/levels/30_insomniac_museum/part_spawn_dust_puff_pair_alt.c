#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
extern void gfx_draw_beam_quads_glows_alt(void *, int, float, int, float, float, int, int, void *);
extern float g_dust_puff_scale_a __attribute__((sda));
extern float g_dust_puff_scale_b __attribute__((sda));
extern int g_dust_puff_param_a __attribute__((sda));
extern int g_dust_puff_param_b __attribute__((sda));
extern int g_dust_puff_color_a __attribute__((sda));
extern int g_dust_puff_color_b __attribute__((sda));

/* Spawns two puffs of dust at the object's position, each with a random size. */
void part_spawn_dust_puff_pair_alt(Moby *obj) {
    gfx_draw_beam_quads_glows_alt(obj->position, g_dust_puff_param_a, g_dust_puff_scale_a * obj->scale, math_random_int_range(0x5F, 0x6F), math_random_angle(), 1.0f, g_dust_puff_color_a, 2, obj);
    gfx_draw_beam_quads_glows_alt(obj->position, g_dust_puff_param_b, g_dust_puff_scale_a * obj->scale * g_dust_puff_scale_b, math_random_int_range(0x6F, 0x7F), math_random_angle(), 1.0f, g_dust_puff_color_b, 2, obj);
}

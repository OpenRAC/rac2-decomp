#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"

/* The four words the two passes hand to DrawLayeredBeam, all read through $gp. */
extern int g_effect_texture_a __attribute__((sda));

extern int g_effect_texture_b __attribute__((sda));

extern int g_ground_effect_texture_a __attribute__((sda));

extern int g_ground_effect_texture_b __attribute__((sda));


extern void DrawLayeredBeam(u8 *, int, f32, int, int, f32, f32, int, u8 *);

/* Draws the object's two sprites: each pass rolls a fresh value for its frame range and hands
   the object's position, the rolled value, the two $gp words and the drawer's depth/size
   arguments on. */
/* Draws the two layered sprites of a moving effect object, each with a random frame. */
void gfx_draw_two_layered_sprites(Moby *object) {
    DrawLayeredBeam(object->position, g_ground_effect_texture_a, object->scale,
                      math_random_int_range(0x5F, 0x6F), g_effect_texture_a, math_random_angle(),
                      1.0f, 2, object);
    {
        f32 half = object->scale * 0.5f;

        DrawLayeredBeam(object->position, g_ground_effect_texture_b, half,
                          math_random_int_range(0x6F, 0x7F), g_effect_texture_b,
                          math_random_angle(), 1.0f, 2, object);
    }
}

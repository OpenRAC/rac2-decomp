#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RingEffectVars {
    /* 0x00 */ u8 pad_00[0x80];
    /* 0x80 */ s32 unk_80;
} RingEffectVars;

extern int g_ring_effect_sprite SDATA(D_L11_001B1DB4);
extern int g_ring_effect_color_l11 SDATA(D_L11_001B1DB8);
extern float g_ring_effect_size SDATA(D_L11_001B1DBC);

/* Draws a pair of glowing sprites at each point of the ring effect, one large and one smaller. */
void joba_ring_effect_draw_sprites(Moby *object)
{
    RingEffectVars *state = object->pvars;
    float *point;
    int i;
    float size, heading;
    for (i = 0; i < state->unk_80; i++) {
        point = (float *)((unsigned char *)state + i * 16);
        heading = math_random_angle();
        gfx_draw_billboard_quad(point, g_ring_effect_sprite, g_ring_effect_color_l11, 1,
                       g_ring_effect_size, 0.08f, heading);
        size = g_ring_effect_size * 0.4f;
        heading = math_random_angle();
        gfx_draw_billboard_quad(point, g_ring_effect_sprite, 0x80808080, 1, size, 0.08f, heading);
    }
}

#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/render.h"

/* lock_on_draw_sprites_pal, the PAL copy of lock_on_draw_sprites: the same C, where the angle step 0.125f
   becomes 0.15f and the callee gfx_draw_owner_effect_slots is the PAL copy gfx_draw_owner_effect_slots_pal. */
extern float g_lock_on_sprite_angle __attribute__((sda));
extern char g_emitter_origin[] __attribute__((sda));
extern void gfx_draw_owner_effect_slots_pal(void *);

/* Draws the lock-on launcher's sprites: the effect slots and three pulsing billboards at the emitter (PAL: faster pulse). */
void lock_on_draw_sprites_pal(void *owner)
{
    float angle = FastAddRotations(g_lock_on_sprite_angle, PAL_SPEED(0.125f));
    float pulse;
    float green_size;
    float white_size;
    float glow_size;
    int green;
    int white;
    int glow;

    g_lock_on_sprite_angle = angle;
    pulse = FastCos(angle);
    pulse = (pulse + 1.0f) * 0.5f;
    white_size = pulse * 0.0625f + 0.0625f;
    glow_size = pulse * 0.19999999f + 0.15f;
    green_size = pulse * 0.125f + 0.125f;

    green = FastTweenColor(0x2F007F00, 0x3F007F00, pulse);
    white = FastTweenColor(0x2F7F7F7F, 0x5F7F7F7F, pulse);
    glow = FastTweenColor(0x10003F00, 0x10003F00, pulse);

    gfx_draw_owner_effect_slots_pal(owner);
    gfx_draw_billboard_quad(g_emitter_origin, 0x31, green, 1, green_size, 0.125f, 0.0f);
    gfx_draw_billboard_quad(g_emitter_origin, 0x31, white, 1, white_size, 0.124f, 0.0f);
    gfx_draw_billboard_quad(g_emitter_origin, 0x0B, glow, 1, glow_size, 0.123f, 0.0f);
}

/* Adapted from RAC1 spawn_color_swapped_explosion_burst at 8bbc6b38,
 * src/overlays/shared/moby_ground_collision.c (GPL-3.0). RAC2 callee returns,
 * argument widths, palette locations and flash-template fields are verified
 * independently; no donor assembler aliases or false void returns retained. */
#include "pvars/animated_point_light.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/render.h"


typedef struct {
    float f[4];
} BurstVector __attribute__((aligned(16)));

#define PALETTE_COUNT 6

typedef struct {
    int colors[PALETTE_COUNT];
} BurstPalette;

extern BurstPalette g_burst_palette_a[], g_burst_palette_b[];
extern LightTemplate g_burst_flash_template[] __attribute__((aligned(16)));

/* Exchanges the red, green and blue of a colour; 1 is one of the orders (assumed). */
/* KEPT: the order of these arguments is part of the bytes. */
extern Particle *part_spawn_firework_spark(void *position, void *velocity, int color, int end_color, float size, int life, int style, float burst_speed, int generation, int flags);
extern Moby *part_spawn_shockwave_ring(void *parent, void *position, void *unk_vector, int duration, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha, float scale);

/* Makes a small explosion of three firework shells, with two shockwave rings if there is a parent and a flash of light
   if flash_radius is not 0. A radius below 0 takes the usual 13. */
void part_l00_spawn_explosion_burst(Moby *parent, void *position, float scale, float flash_radius)
{
    BurstVector zero;
    BurstPalette start_palette, end_palette;
    int rgb[3];
    int i;
    float speed, size, ring_scale;

    vec_clear_128(&zero);
    for (i = 2; i >= 0; i--) {
        int color, end_color, life, style;

        speed = math_random_float_range(8.0f, 10.0f) * 0.016666668f;
        size = scale * 500000.0f;
        start_palette = g_burst_palette_a[0];
        end_palette = g_burst_palette_b[0];
        color = gfx_swap_packed_color_channels(start_palette.colors[math_random_int_below(PALETTE_COUNT)], 1);
        end_color = gfx_swap_packed_color_channels(end_palette.colors[math_random_int_below(PALETTE_COUNT)], 1);
        life = math_random_int_range(15, 20);
        style = math_random_int_range(25, 30);
        part_spawn_firework_spark(position, &zero, color, end_color, size, life, style, speed * scale, 0, 0);
    }
    if (parent) {
        rgb[0] = 127;
        rgb[1] = 64;
        rgb[2] = 0;
        swap_color_channel_words(rgb, rgb + 1, rgb + 2, 1);
        ring_scale = scale * 4.0f;
        /* KEPT: reads the low byte of each colour from memory. */
        part_spawn_shockwave_ring(parent, position, &zero, 20, *(unsigned char *)&rgb[0], *(unsigned char *)&rgb[1], *(unsigned char *)&rgb[2], 48, ring_scale);
        rgb[0] = 96;
        rgb[1] = 32;
        rgb[2] = 0;
        swap_color_channel_words(rgb, rgb + 1, rgb + 2, 1);
        ring_scale = scale * 3.0f;
        part_spawn_shockwave_ring(parent, position, &zero, 29, *(unsigned char *)&rgb[0], *(unsigned char *)&rgb[1], *(unsigned char *)&rgb[2], 32, ring_scale);
    }
    if (flash_radius != 0.0f) {
        if (flash_radius > 0.0f) {
            g_burst_flash_template[0].maximum_radius = flash_radius;
            g_burst_flash_template[0].minimum_radius = flash_radius;
            g_burst_flash_template[0].initial_radius = flash_radius;
        } else {
            g_burst_flash_template[0].maximum_radius = 13.0f;
            g_burst_flash_template[0].minimum_radius = 13.0f;
            g_burst_flash_template[0].initial_radius = 13.0f;
        }
        moby_spawn_template_effect(g_burst_flash_template, position, 0, 0);
    }
}

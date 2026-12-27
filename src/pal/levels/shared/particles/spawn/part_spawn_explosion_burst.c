#include "common.h"
#include "globals/burst_colors_a.h"
#include "pal_units.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "globals/burst_palette_a.h"
#include "structs/moby.h"

#define PALETTE_COUNT 6
typedef struct {
    float f[4];
} BurstVector __attribute__((aligned(16)));

typedef struct {
    float offset[4];
    unsigned char colors[16];
    float radius[3], intensity, falloff;
    int value34, value38;
    unsigned char options[4];
    unsigned short timers[4];
    unsigned char flags48, flags49;
} BurstFlashTemplate;
extern BurstColorsA g_burst_colors_a_l00[], g_burst_colors_b_l00[];
extern BurstFlashTemplate g_burst_flash_template[] __attribute__((aligned(16)));
extern char *part_spawn_firework_spark(void *, void *, int, int, float, int, int, int, int, float);
extern char *part_spawn_shockwave_ring_pal(char *, char *, char *, float, int,
                          unsigned char, unsigned char, unsigned char, unsigned char);

/* Spawns a burst of firework sparks and, when there is a parent, two glows, then an optional flash (PAL). */
void part_spawn_explosion_burst_l00_pal(Moby *parent, void *position, float scale, float flash_radius)
{
    BurstVector zero;
    BurstColorsA start_palette, end_palette;
    int rgb[3];
    int i;
    float speed, size, ring_scale;

    vec_clear_128(&zero);
    for (i = 2; i >= 0; i--) {
        int firstColor, secondColor, life, fadeLife;
        speed = math_random_float_range(8.0f, 10.0f) * PAL_SPEED(PER_SEC(1));
        size = scale * 500000.0f;
        start_palette = g_burst_colors_a_l00[0];
        end_palette = g_burst_colors_b_l00[0];
        firstColor = gfx_swap_packed_color_channels(start_palette.colors[math_random_int_below(6)], 1);
        secondColor = gfx_swap_packed_color_channels(end_palette.colors[math_random_int_below(6)], 1);
        life = math_random_int_range(12, 17);
        fadeLife = math_random_int_range(21, 25);
        part_spawn_firework_spark(position, &zero, firstColor, secondColor,
                      size, life, fadeLife, 0, 0, speed * scale);
    }
    if (parent) {
        rgb[0] = 127;
        rgb[1] = 64;
        rgb[2] = 0;
        swap_color_channel_words(rgb, rgb + 1, rgb + 2, 1);
        ring_scale = scale * 4.0f;
        part_spawn_shockwave_ring_pal(parent, position, (char *)&zero, ring_scale, 17,
                      rgb[0], rgb[1],
                      rgb[2], 48);
        rgb[0] = 96; rgb[1] = 32; rgb[2] = 0;
        swap_color_channel_words(rgb, rgb + 1, rgb + 2, 1);
        ring_scale = scale * 3.0f;
        part_spawn_shockwave_ring_pal(parent, position, (char *)&zero, ring_scale, 24,
                      rgb[0], rgb[1],
                      rgb[2], 32);
    }
    if (flash_radius != 0.0f) {
        if (flash_radius > 0.0f) {
            g_burst_flash_template[0].radius[1] = flash_radius;
            g_burst_flash_template[0].radius[2] = flash_radius;
            g_burst_flash_template[0].radius[0] = flash_radius;
        } else {
            g_burst_flash_template[0].radius[1] = 13.0f;
            g_burst_flash_template[0].radius[2] = 13.0f;
            g_burst_flash_template[0].radius[0] = 13.0f;
        }
        moby_spawn_template_effect(g_burst_flash_template, position, 0, 0);
    }
}

#include "common.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/moby.h"

#include "structs/hero.h"
#define NULL 0
extern s8 g_trail_sparkle_points[];
extern f32 g_trail_sparkle_size __attribute__((sda));
extern f32 g_trail_sparkle_red_size __attribute__((sda));
extern void *part_spawn_ground_effect(void *, s32, s32, s32, s32, void *, s32, f32, f32, f32);

/* Spawns a blue and a red sparkle at each of the 50 trail points and pushes each point back along the hero target
   facing (PAL: 50 points). */
void part_init_trail_sparkle_pairs_pal(void) {
    s8 zero[16];
    s8 drift[16];
    s32 index;
    s32 color_alpha;
    s8 *point;
    Particle *sprite;
    f32 red_size;

    index = 0;
    vec_clear_128(zero);
    do {
        color_alpha = math_random_int_range(0, 0x6F) << 24;
        point = g_trail_sparkle_points + index * 16;
        sprite = part_spawn_ground_effect(point, 0xA, color_alpha | 0x7F2020, 0, 1, zero, 0, g_trail_sparkle_size * 0.5f, g_trail_sparkle_size, 0.0f);
        if (sprite != NULL) {
            sprite->draw_range = (s8)(FloatToInt(4.0f) + 0x70);
        }
        red_size = g_trail_sparkle_red_size;
        sprite = part_spawn_ground_effect(point, 0xA, color_alpha | 0xFF4040, 1, 1, zero, 0, red_size * 0.5f, red_size, 0.0f);
        if (sprite != NULL) {
            sprite->draw_range = (s8)(FloatToInt(4.0f) + 0x70);
        }
        index += 1;
        moby_get_facing_direction((s32)g_hero.moby + 0x10, drift);
        vec_scale_to_length(drift, drift, -0.004f);
        FastVecAdd(point, point, drift);
    } while (index < 0x32);
}

#include "common.h"
#include "pal_frames.h"
#include "structs/moby.h"
#include "vector_math.h"

/* part_spawn_shard_pal, the PAL copy of part_spawn_shard: the same C, where rename part_spawn_growing_puff becomes part_spawn_growing_puff_pal; scale math_random_int_range(0x14, 0x50). */

extern float g_shard_speed_min __attribute__((sda));

extern float g_shard_speed_max;

extern int g_shard_puff_color_a __attribute__((sda));

extern int g_shard_puff_color_b __attribute__((nosda));

extern int g_shard_color __attribute__((nosda));

extern int g_shard_color_a __attribute__((nosda));

extern int g_shard_color_b __attribute__((nosda));

extern char g_effect_color_table[];


extern void part_spawn_growing_puff_pal(char *, char *, int, int, int, float);

/* Spawns a small particle at the moby with random speed and lifetime (PAL: 50 Hz lifetime). */
void part_spawn_shard_pal(char *shard_arg) {
    Moby *moby = shard_arg;
    float speed;
    int lifetime;
    int colors[2];

    speed = math_random_float_range(g_shard_speed_min, g_shard_speed_max) * 210000.0f;
    lifetime = PAL_FRAMES(math_random_int_range(0x14, 0x50));
    if (moby->oclass == 0xB5A) {
        colors[0] = g_shard_puff_color_a;
        colors[1] = g_shard_color;
    } else {
        colors[0] = g_shard_color_a;
        colors[1] = g_shard_color_b;
    }
    part_spawn_growing_puff_pal(moby->position, g_effect_color_table, g_shard_puff_color_a, g_shard_puff_color_b, lifetime, speed);
}

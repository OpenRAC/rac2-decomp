/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 RC2 decomp contributions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"
#ifndef NULL
#define NULL 0
#endif

#define SPARKLE_PAIR_COUNT 50

/* The part of the hero that this file reads. */
typedef struct {
    u8 unk_00[0x2290];
    /* 0x2290 */ Moby *moby;
} HeroState;

extern f32 g_trail_sparkle_points[][4];
extern HeroState g_hero_state;
extern f32 g_trail_sparkle_size __attribute__((sda));
extern f32 g_trail_sparkle_red_size __attribute__((sda));
extern Particle *part_spawn_ground_effect(void *position, s32 timer, s32 color, s32 spin_mode, s32 spin_step,
                                          void *velocity, s32 position_w, f32 size, f32 end_size, f32 unk_data_18);
extern void moby_get_facing_direction(void *position, void *out);

/* Spawns two sprites, a dull red one and a bright one, at each of the 50 points of a trail. The points also move back,
   away from where the hero faces. */
void part_init_trail_sparkle_pairs(void) {
    s8 zero_velocity[16];
    s8 drift[16];
    s32 index;
    s32 alpha;
    f32 *point;
    Particle *sprite;
    HeroState *hero;
    f32 red_size;

    index = 0;
    vec_clear_128(zero_velocity);
    do {
        alpha = math_random_int_range(0, 111) << 24;
        point = g_trail_sparkle_points[index];
        sprite = part_spawn_ground_effect(point, 12, alpha | 0x7F2020, 0, 1, zero_velocity, 0, g_trail_sparkle_size * 0.5f, g_trail_sparkle_size, 0.0f);
        if (sprite != NULL) {
            sprite->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
        red_size = g_trail_sparkle_red_size;
        sprite = part_spawn_ground_effect(point, 12, alpha | 0xFF4040, 1, 1, zero_velocity, 0, red_size * 0.5f, red_size, 0.0f);
        if (sprite != NULL) {
            sprite->draw_range = PARTICLE_DRAW_RANGE(1.0f, 7);
        }
        index += 1;
        hero = &g_hero_state;
        moby_get_facing_direction(hero->moby->position, drift);
        vec_scale_to_length(drift, drift, -0.00277777785f);
        FastVecAdd(point, point, drift);
    } while (index < SPARKLE_PAIR_COUNT);
}

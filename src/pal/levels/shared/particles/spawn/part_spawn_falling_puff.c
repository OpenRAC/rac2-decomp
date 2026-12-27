#include "common.h"
#include "structs/moby.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "vector_math.h"
/* part_spawn_falling_puff_pal, the PAL copy of part_spawn_falling_puff: the same C, where scale math_random_int_range(g_puff_life_min_a, g_puff_life_max_a); scale math_random_int_range(g_puff_life_min_b, g_puff_life_max_b). */


/* It returns the particle it spawns. Declared so, its call sets $v0, which ends the read of the
   random byte there: the argument moves then keep retail's order, and the loop's count comes
   back in $v1. */
extern void *part_spawn_hero_relative(void *, void *, int, int, int, int, float);


/* The burst's tuning words, one declaration per word: a word retail reads through $gp is `sda`
   (its .extern comes before this function); a word it reads bare (`lui`/`lw` in the destination,
   or `$at` for a float) is a plain extern, whose .extern only comes at the end of the file. The
   fall-speed range at g_puff_fall_speed_range is one plain 8-byte object: cc1 counts the load of its
   second word (a symbol plus an offset) as two instructions, so that load stays out of the delay
   slot of math_random_float_range's call and the first word's load fills it, in the $gp form the assembler
   gives a slot. */
extern f32 g_puff_fall_speed_range[2];
extern f32 g_puff_size_a __attribute__((sda));
extern f32 g_puff_size_b;
extern s32 g_puff_color_a __attribute__((sda));
extern s32 g_puff_color_b;
extern s32 g_puff_life_min_a __attribute__((sda));
extern s32 g_puff_life_max_a;
extern s32 g_puff_life_min_b;
extern s32 g_puff_life_max_b;
extern s32 g_puff_extra_count __attribute__((sda));

/* Spawns a particle at the object's position (+0x10) with the first colour and size, then
   g_puff_extra_count more, each at a point from vec_random_direction added to that position and falling at
   a random speed from the range at g_puff_fall_speed_range (per frame at 60 Hz), with the second colour
   and size. Each kind byte is random in a range (g_puff_life_min_a then g_puff_life_min_b), the next
   byte random up to 0xFF. The velocity goes to the first spawn before vec_clear_128 clears it. */
void part_spawn_falling_puff_pal(Moby *moby)
{
    f32 velocity[4];
    f32 pos[4];
    s32 i;

    part_spawn_hero_relative(moby->position, velocity, g_puff_color_a, (u8)(PAL_FRAMES(math_random_int_range(g_puff_life_min_a, g_puff_life_max_a))),
                  (u8)math_random_int_below(0xFF), 0, g_puff_size_a);
    vec_clear_128(velocity);
    for (i = 0; i < g_puff_extra_count; i++) {
        vec_random_direction(pos, 0.0f, 0.5f);
        FastVecAdd(pos, pos, moby->position);
        velocity[2] = -(math_random_float_range(g_puff_fall_speed_range[0], g_puff_fall_speed_range[1]) * PAL_SPEED(0.016666668f));
        part_spawn_hero_relative(pos, velocity, g_puff_color_b, (u8)(PAL_FRAMES(math_random_int_range(g_puff_life_min_b, g_puff_life_max_b))),
                      (u8)math_random_int_below(0xFF), 0, g_puff_size_b);
    }
}

/* The three float pairs the level passes on, at $gp + 0x2830, + 0x2838 and + 0x2840;
   their addresses differ from level to level, so they carry no address. */
/* The state byte at 0x20 picks the path: 0 clears the moby list of class 1, 1 asks the
   spawner and marks the object, 2 replaces the moby and runs the level's setup. */

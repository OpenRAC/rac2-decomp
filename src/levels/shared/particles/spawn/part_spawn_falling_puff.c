#include "structs/moby.h"
#include "vector_math.h"

/* KEPT: it is declared to return the particle: that ends the read of the random byte in $v0 before the arguments are
   set, as in retail. */
extern void *part_spawn_hero_relative(void *position, void *velocity, int color, int life, int spin,
                                      int follows_hero, float size);

/* KEPT: a word that retail reads through $gp is `sda`, and one that it reads by its address is a plain extern. The
   fall speeds are one object of 8 bytes, which keeps the load of the second one out of a delay slot. */
extern f32 g_puff_fall_speed_range[2]; /* in units a second */
extern f32 g_puff_color_a __attribute__((sda)); /* the size of the first puff, not a colour */
extern f32 g_puff_color_b; /* the size of the others */
extern s32 g_puff_kind_a __attribute__((sda)); /* the colour of the first puff */
extern s32 g_puff_kind_b; /* the colour of the others */
/* The shortest and longest life, in frames, of the first puff and of the others. */
extern s32 g_puff_size_min_a __attribute__((sda));
extern s32 g_puff_size_max_a;
extern s32 g_puff_size_min_b;
extern s32 g_puff_size_max_b;
extern s32 g_puff_extra_count __attribute__((sda));

/* Spawns a puff at a moby, and more around it that fall at random speeds. */
void part_spawn_falling_puff(Moby *moby)
{
    f32 velocity[4];
    f32 position[4];
    s32 i;

    /* BUG: the first puff gets a velocity that is not set yet. */
    part_spawn_hero_relative(moby->position, velocity, g_puff_kind_a,
                             (u8)math_random_int_range(g_puff_size_min_a, g_puff_size_max_a),
                             (u8)math_random_int_below(0xFF), 0, g_puff_color_a);
    vec_clear_128(velocity);
    for (i = 0; i < g_puff_extra_count; i++) {
        vec_random_direction(position, 0.0f, 0.5f);
        FastVecAdd(position, position, moby->position);
        velocity[2] = -(math_random_float_range(g_puff_fall_speed_range[0], g_puff_fall_speed_range[1])
                        * 0.016666668f /* 1 / 60 */);
        part_spawn_hero_relative(position, velocity, g_puff_kind_b,
                                 (u8)math_random_int_range(g_puff_size_min_b, g_puff_size_max_b),
                                 (u8)math_random_int_below(0xFF), 0, g_puff_color_b);
    }
}

/* The own data of the moby below. */
typedef struct {
    /* 0x00 */ s32 is_blocked; /* not 0: a hit does nothing */
} BreakableVars;

/* Moby.state of the moby below. */
enum BreakableState {
    BREAKABLE_STARTS = 0,
    BREAKABLE_WAITS = 1, /* for a hit */
    BREAKABLE_BREAKS = 2
};

extern void moby_set_state(Moby *moby, u8 state, s32 behavior);
/* The hit that waits for a moby, when it has one of the flags; else 0. */
extern void *part_find_owned_effect_slot(Moby *moby, int flag_mask, int keep_hit);
extern int PlayMobySound(int sound, int flags, Moby *moby);
extern void part_explode_object_into_pieces(void *moby, void *speeds, void *sizes, void *lifetimes, int kinds,
                                            int sound, int skip, int flags, int mask, u8 alpha, int callback);
extern void moby_mark_spawned(void *moby); /* deletes the moby */

extern f32 g_l07_spawner_piece_lifetime_range[2] __attribute__((sda));
extern f32 g_l07_spawner_piece_size_range[2] __attribute__((sda));
extern f32 g_l07_spawner_piece_velocity_range[2] __attribute__((sda));

/* Updates a moby that breaks (class 4769): it waits for a hit, then flies into pieces and is deleted. */
void effect_l07_spawner_update(Moby *moby_arg)
{
    Moby *moby = moby_arg;
    BreakableVars *vars = moby->pvars;

    switch (moby->state) {
    case BREAKABLE_STARTS:
        moby_set_state(moby, BREAKABLE_WAITS, -1);
        break;
    case BREAKABLE_WAITS:
        if (part_find_owned_effect_slot(moby, 0x04010000, 0) == 0) {
            goto done;
        }
        if (vars->is_blocked != 0) {
            goto done;
        }
        moby_set_state(moby, BREAKABLE_BREAKS, -1);
done:
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case BREAKABLE_BREAKS:
        PlayMobySound(0, 0, moby);
        part_explode_object_into_pieces(moby, g_l07_spawner_piece_velocity_range, g_l07_spawner_piece_size_range,
                                        g_l07_spawner_piece_lifetime_range, 0xFFFF, 0, -1, 0, 0xFFFF, 0xFF, 0);
        moby_mark_spawned(moby);
        break;
    }
}

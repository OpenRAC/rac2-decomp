#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

extern Particle *part_spawn_hero_relative(void *position, void *velocity, unsigned int color, int life, int spin,
                                          int follows_hero, float size);
extern int g_goal_score_particle_count SDATA(D_L00_001AEE68);
extern float g_goal_score_speed_min SDATA(D_L00_001AEE70); /* units per second */
extern unsigned int g_goal_score_particle_type SDATA(D_L00_001AEE6C); /* a colour, not a type */
extern float g_goal_score_speed_max;
extern float g_goal_score_spawn_float; /* the size */
/* How long a spark lives, in frames. */
extern int g_goal_score_state_min;
extern int g_goal_score_state_max;

/* Spawns a burst of sparks around a position when a goal is scored. */
void part_spawn_goal_score(void *unused, void *center)
{
    float position[4], velocity[4];
    int i;

    for (i = 0; i < g_goal_score_particle_count; i++) {
        float per_frame = 1.0f / 60.0f;
        int life, spin;

        vec_random_direction(position, 0.0f, 0.0333f);
        FastVecAdd(position, position, center);
        vec_random_direction(velocity, g_goal_score_speed_min * per_frame, g_goal_score_speed_max * per_frame);
        life = (u8)math_random_int_range(g_goal_score_state_min, g_goal_score_state_max);
        spin = (u8)math_random_int_below(255);
        part_spawn_hero_relative(position, velocity, g_goal_score_particle_type, life, spin, 0,
                                 g_goal_score_spawn_float);
    }
}

/* How long the two sparks live, in frames. */
extern int g_goal_hit_state_min SDATA(D_L00_001AEE38);
extern int g_goal_hit_state_max;
extern int g_goal_hit_state_alt_min;
extern int g_goal_hit_state_alt_max;
extern float g_goal_hit_speed_min SDATA(D_L00_001AEE10); /* units per second */
extern float g_goal_hit_speed_max;
/* Their sizes. */
extern float g_goal_hit_float_a SDATA(D_L00_001AEE20);
extern float g_goal_hit_float_b;
extern unsigned int g_goal_hit_particle_table[4] SDATA(D_L00_001AEE28); /* two colours for each value of unk_BC */

/* Spawns two sparks at a position in the colours of a moby, which unk_BC picks. The first one moves with the
   velocity at the start of the moby's pvars, the second one in a random direction. */
void part_spawn_goal_hit(Moby *moby, void *position)
{
    char velocity[16];
    unsigned int *colors = g_goal_hit_particle_table;
    void *moby_velocity = moby->pvars;
    int life = (u8)math_random_int_range(g_goal_hit_state_min, g_goal_hit_state_max);
    unsigned int *color = colors + moby->unk_BC * 2;
    int spin = (u8)math_random_int_below(255);

    part_spawn_hero_relative(position, moby_velocity, color[0], life, spin, 0, g_goal_hit_float_a);
    vec_random_direction(velocity, g_goal_hit_speed_min * (1.0f / 60.0f), g_goal_hit_speed_max * (1.0f / 60.0f));
    {
        int second_life = (u8)math_random_int_range(g_goal_hit_state_alt_min, g_goal_hit_state_alt_max);
        /* KEPT: the offset by hand, for the or: colors[unk_BC * 2 + 1]. */
        unsigned int *second_color = (unsigned int *)((char *)colors + ((moby->unk_BC << 3) | 4));
        int second_spin = (u8)math_random_int_below(255);

        part_spawn_hero_relative(position, velocity, second_color[0], second_life, second_spin, 0, g_goal_hit_float_b);
    }
}

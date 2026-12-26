#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/flight_motion.h"

/* follower_clamp_range_spawn_sparks in its own unit, so that its call to scene_get_state_word (C in math_split_time_into_parts.c)
   is a plain external call. */

typedef struct { float lim; char pad[0x2c]; float v[4]; char pad2[0x40]; } Rec128;
/* Retail loads this pointer with the assembler's lui/lw macro (lui into the destination). */
extern Rec128 *g_follower_tuning_table[] __attribute__((sda));
extern int g_moby_motion_state_words[];
/* The three floats come before the last int ($f14 is set before $t2 at every call). */
extern void *part_spawn_ground_effect(void *, unsigned int, float, float, unsigned int, unsigned int, s32, float *, float, s32);
extern unsigned int scene_get_state_word(void);

/* Keeps a follower object inside its allowed range of its target. When its counter
   reaches 7 it resets the counter and throws out a burst of 20 sparks. */
void follower_clamp_range_spawn_sparks(Moby *owner)
{
    FlightMotion *vars;
    float offset[4] __attribute__((aligned(16)));
    float sparkVel[4] __attribute__((aligned(16)));
    float radius;
    float dist;
    float maxDist;
    int i;
    Rec128 *tuning;
    float *tuneVec;

    vars = moby_get_motion_data(owner);
    if (vars != 0 && !scene_get_state_word() && follower_get_state(owner) != 2) {
        tuning = &g_follower_tuning_table[0][g_moby_motion_state_words[0]];
        tuneVec = tuning->v;
        FastVecSub(offset, owner->position, tuneVec);
        dist = FastVecLength(offset);
        radius = owner->bsphere[3] * 0.00097656f;
        dist = dist + radius;
        maxDist = tuning->lim;
        if (maxDist < dist) {
            vec_scale_to_length(offset, offset, maxDist - radius);
            FastVecAdd(owner->position, offset, tuneVec);
        }
        if (vars->wall_hits >= 7) {
            reflect_vector(vars->velocity, vars->velocity, vars->hit_normal);
            vars->wall_hits = 0;
            for (i = 0x13; i >= 0; i--) {
                float randA = math_random_angle();
                float randB = math_random_angle();
                vec_build_spherical_offset(sparkVel, 0.16666667f, randA, randB);
                part_spawn_ground_effect(owner->position, 0x3C, 0.2f, 1.25f, 0x4000FF7F, 0, 2, sparkVel, 0.0f, 0);
            }
        }
    }
}

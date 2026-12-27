#include "common.h"
#include "pal_units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/flight_motion.h"
#include "game/math.h"
#include "globals/follower_tuning_entry.h"

extern FollowerTuningEntry *g_spheres[] __attribute__((sda));
extern int g_level_challenge_state[];
extern void *part_spawn_ground_effect(void *, unsigned int, unsigned int, unsigned int, s32, float *, float, float, float, s32);

/* Keeps a follower object inside its allowed range of its target. When its counter reaches 7 it resets the counter and throws out a burst of 20 sparks. */
void follower_clamp_range_spawn_sparks_pal(Moby *owner)
{
    FlightMotion *vars;
    float offset[4] __attribute__((aligned(16)));
    float w[4] __attribute__((aligned(16)));
    float radius;
    float dist;
    float maxDist;
    int i;
    FollowerTuningEntry *tuning;
    float *tuneVec;

    vars = moby_get_motion_data(owner);
    if (vars != 0 && !scene_get_state_word() && follower_get_state(owner) != 2) {
        tuning = &g_spheres[0][g_level_challenge_state[0]];
        tuneVec = tuning->unk_030;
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
                float a = math_random_angle();
                float b = math_random_angle();
                vec_build_spherical_offset(w, PAL_SPEED(PER_SEC(10)), a, b);
                part_spawn_ground_effect(owner->position, 0x32, 0x4000FF7F, 0, 2, w, 0.2f, 1.25f, 0.0f, 0);
            }
        }
    }
}

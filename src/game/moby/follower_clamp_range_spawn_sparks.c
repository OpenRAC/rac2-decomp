#include "common.h"
#include "structs/cuboid.h"
#include "structs/space_mission.h"
#include "units.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/flight_motion.h"
#include "game/math.h"
#include "globals/follower_tuning_entry.h"

/* Retail loads this pointer with the assembler's lui/lw macro (lui into the destination). */
extern Cuboid *g_spheres[] __attribute__((sda));
extern SpaceMissionState g_space_mission_state;
/* The three floats come before the last int ($f14 is set before $t2 at every call). */
extern void *part_spawn_ground_effect(void *, unsigned int, float, float, unsigned int, unsigned int, s32, float *, float, s32);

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
    Cuboid *tuning;
    float *tuneVec;

    vars = moby_get_flight_motion(owner);
    if (vars != 0 && !scene_get_state_word() && follower_get_state(owner) != 2) {
        tuning = &g_spheres[0][g_space_mission_state.arena_sphere];
        tuneVec = tuning->position;
        FastVecSub(offset, owner->position, tuneVec);
        dist = FastVecLength(offset);
        radius = owner->bsphere[3] * 0.00097656f;
        dist = dist + radius;
        maxDist = tuning->axes[0][0];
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
                vec_build_spherical_offset(sparkVel, PER_SEC(10), randA, randB);
                part_spawn_ground_effect(owner->position, 0x3C, 0.2f, 1.25f, 0x4000FF7F, 0, 2, sparkVel, 0.0f, 0);
            }
        }
    }
}

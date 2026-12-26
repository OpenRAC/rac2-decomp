#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "structs/flight_motion.h"

typedef float AlignedVec4[4] __attribute__((aligned(16)));

extern float g_follower_pull_speed __attribute__((sda));
extern float g_follower_max_scale __attribute__((sda));
extern float g_follower_height_scale __attribute__((sda));

extern void follower_load_tuning_for_state(char *);

/* One step of a follower: it is pulled towards its target and kept at its ride
   height, with the speed clamped, then moved. */
/* Moves a follower toward its target and keeps it at a good height, with a speed limit. */
void follower_move_toward_target(Moby *owner)
{
    FlightMotion *vars = moby_get_motion_data(owner);
    char *vel;
    char *pull;
    char *pos;
    AlignedVec4 temp;
    float height_err, scale, speed;

    if (vars == 0)
        return;
    follower_load_tuning_for_state(owner);
    vel = vars->acceleration;
    pull = vars->to_goal;
    pos = vars->velocity;
    vec_clear_128(vel);
    FastVecSub(pull, vars->goal, owner->position);
    vec_scale_to_length(temp, pull, g_follower_pull_speed);
    FastVecAdd(vel, temp, vel);
    qcopy(temp, pos);
    height_err = (vars->speed - g_follower_height_scale * 0.5f) / g_follower_height_scale;
    scale = math_fabs(height_err);
    if (scale < g_follower_pull_speed)
        scale = g_follower_pull_speed;
    if (g_follower_max_scale < scale)
        scale = g_follower_max_scale;
    if (0.0f < height_err)
        scale = -scale;
    vec_scale_to_length(temp, temp, scale);
    FastVecAdd(vel, temp, vel);
    speed = FastVecLength(vel);
    scale = g_follower_pull_speed * g_follower_height_scale;
    if (scale < speed)
        vec_scale_to_length(vel, vel, scale);
    qcopy(vars->last_velocity, pos);
    FastVecAdd(pos, vel, pos);
}

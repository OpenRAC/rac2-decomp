#include "common.h"
#include "units.h"
#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"

extern float MobySpringTurn(void *, float, void *, float, float, float);

/* Steps the follower's weight toward its goal and blends the state vectors; returns 1 on arrival. */
int actor_move_toward_goal(Moby *moby, float accel, float maxSpeed, float targetYaw, float blend)
{
    float distance;
    float speed;
    NotakPathGunnerVars *vars = moby->pvars;
    int done = 0;
    float maxStep = maxSpeed * PER_SEC(1);
    float brakeRatio;
    char *velocity;
    float toGoal[4];
    float accelStep = accel * PER_SEC_SQ(1);

    FastVecSub(toGoal, vars->goal, moby->position);
    distance = FastVecLength(toGoal);
    speed = FastVecLength(vars->movement);
    brakeRatio = speed / accelStep;
    if (g_sound_state.voices[vars->sound].moby != moby || g_sound_state.voices[vars->sound].state == 0)
        vars->sound = PlayMobySound(0, 4, moby);
    if (distance < speed * brakeRatio) {
        speed -= accelStep;
        done = 1;
    } else {
        speed += accelStep * math_ease_out_quad((maxStep - speed) / maxStep);
    }
    vec_scale_to_length(toGoal, toGoal, speed);
    velocity = vars->movement;
    FastVecScale(velocity, velocity, blend);
    FastVecScale(toGoal, toGoal, 1.0f - blend);
    FastVecAdd(velocity, velocity, toGoal);
    moby_move_and_collide(moby, velocity, 0, 0.0f, 1.5f, 0.0f);
    MobySpringTurn(moby, targetYaw, &vars->turn_velocity, DEG_PER_SEC(2), DEG_PER_SEC(6), PER_SEC(DEG(120)));
    return done;
}

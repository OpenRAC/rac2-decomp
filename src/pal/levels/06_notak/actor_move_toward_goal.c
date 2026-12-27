#include "common.h"
#include "pal_units.h"
#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"

extern float MobySpringTurn(void *, float, float, float, float, void *);

/* Steps the follower's weight toward its goal and blends the state vectors; returns 1 on arrival. */
int actor_move_toward_goal_pal(Moby *object, float accel, float max_speed, float turn_yaw, float blend)
{
    float distance;
    float speed;
    NotakPathGunnerVars *vars = object->pvars;
    int done = 0;
    float maxStep = max_speed * PAL_SPEED(PER_SEC(1));
    float brakeRatio;
    char *velocity;
    float toGoal[4];
    float accelStep = accel * PAL_ACCEL(PER_SEC_SQ(1));

    FastVecSub(toGoal, vars->goal, object->position);
    distance = FastVecLength(toGoal);
    speed = FastVecLength(vars->movement);
    brakeRatio = speed / accelStep;
    if (g_sound_state.voices[vars->sound].moby != object || g_sound_state.voices[vars->sound].state == 0)
        vars->sound = PlayMobySound(0, 4, object);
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
    moby_move_and_collide(object, velocity, 0, 0.0f, 1.5f, 0.0f);
    MobySpringTurn(object, turn_yaw, PAL_ACCEL(DEG_PER_SEC(2)), PAL_ACCEL(DEG_PER_SEC(6)), 0.04188791f, &vars->turn_velocity);
    return done;
}

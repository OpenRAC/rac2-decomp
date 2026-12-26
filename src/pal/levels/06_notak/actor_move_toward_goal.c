#include "common.h"
#include "pal_units.h"
#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"

extern float MobySpringTurn(void *, float, float, float, float, void *);
extern char g_effect_target_records[];

/* Steps the follower's weight toward its goal and blends the state vectors; returns 1 on arrival. */
int actor_move_toward_goal_pal(Moby *object, float accel, float max_speed, float turn_yaw, float damping)
{
    char *record;
    float distance;
    float speed_now;
    NotakPathGunnerVars *state = object->pvars;
    int done = 0;
    float top_speed = max_speed * PAL_SPEED(PER_SEC(1));
    float stop_ratio;
    char *velocity_vec;
    float to_goal[4];
    float accel_step = accel * PAL_ACCEL(PER_SEC_SQ(1));

    FastVecSub(to_goal, state->goal, object->position);
    distance = FastVecLength(to_goal);
    speed_now = FastVecLength(state->movement);
    record = g_effect_target_records + state->sound * 0x70;
    stop_ratio = speed_now / accel_step;
    if (*(char **)(record + 0x88) != object || *(unsigned char *)(record + 0x74) == 0)
        state->sound = PlayMobySound(0, 4, object);
    if (distance < speed_now * stop_ratio) {
        speed_now -= accel_step;
        done = 1;
    } else {
        speed_now += accel_step * math_ease_out_quad((top_speed - speed_now) / top_speed);
    }
    vec_scale_to_length(to_goal, to_goal, speed_now);
    velocity_vec = state->movement;
    FastVecScale(velocity_vec, velocity_vec, damping);
    FastVecScale(to_goal, to_goal, 1.0f - damping);
    FastVecAdd(velocity_vec, velocity_vec, to_goal);
    moby_move_and_collide(object, velocity_vec, 0, 0.0f, 1.5f, 0.0f);
    MobySpringTurn(object, turn_yaw, PAL_ACCEL(DEG_PER_SEC(2)), PAL_ACCEL(DEG_PER_SEC(6)), 0.04188791f, &state->turn_velocity);
    return done;
}

#include "common.h"
#include "pal_units.h"
#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

extern float MobySpringTurn(char *, float, char *, float, float, float);

/* Moves the actor toward its goal using the given side-to-side and forward limits, and turns it to face the yaw; returns 1 when both directions have slowed to a stop (PAL: 50 Hz timings). */
int actor_move_local_axes_pal(Moby *obj, char *unused, char *mat, char *inv,
                        float yaw, float blend, float pos_speed, float pos_accel,
                        float neg_speed, float neg_accel, float side_speed, float side_accel,
                        float vertical_blend, float vertical_limit)
{
    float delta[4], vel[4];
    NotakPathGunnerVars *state = obj->pvars;
    float accel = 0.0f, speed, value, dist, limit;
    float y_accel, y_speed, y_value, y_dist;
    int done = 0;
    FastVecSub((char *)delta, state->goal, obj->position);
    transform_vector(delta, delta, inv);
    transform_vector(vel, state->movement, inv);
    if (delta[0] > 0.0f) {
        speed = pos_speed * PAL_SPEED(PER_SEC(1));
        accel = pos_accel * PAL_ACCEL(PER_SEC_SQ(1));
    } else {
        speed = neg_speed * PAL_SPEED(PER_SEC(1));
        accel = neg_accel * PAL_ACCEL(PER_SEC_SQ(1));
    }
    dist = math_fabs(delta[0]);
    value = math_fabs(vel[0]);
    if (dist < value * (value / accel)) {
        value -= accel;
        done = 1;
    } else {
        value += accel * math_ease_out_quad((speed - value) / speed);
    }
    if (delta[0] < 0.0f) delta[0] = -value;
    else delta[0] = value;
    vel[0] = vel[0] * blend + (delta[0] *= 1.0f - blend);
    y_speed = side_speed * PAL_SPEED(PER_SEC(1));
    y_accel = side_accel * PAL_ACCEL(PER_SEC_SQ(1));
    y_dist = math_fabs(delta[1]);
    y_value = math_fabs(vel[1]);
    if (y_dist < y_value * (y_value / y_accel)) {
        y_value -= y_accel;
        done++;
    } else {
        y_value += y_accel * math_ease_out_quad((y_speed - y_value) / y_speed);
    }
    if (delta[1] < 0.0f) delta[1] = -y_value;
    else delta[1] = y_value;
    vel[1] = vel[1] * blend + (delta[1] *= 1.0f - blend);
    matrix_mul_vec3(state->movement, vel, mat);
    matrix_mul_vec3(delta, delta, mat);
    limit = vertical_limit * PAL_SPEED(PER_SEC(1));
    if (delta[2] > limit) delta[2] = limit;
    else if (delta[2] < -limit) delta[2] = -limit;
    state->movement[2] += (delta[2] - state->movement[2]) * vertical_blend;
    delta[2] = 0;
    moby_move_and_collide(obj, state->movement, 0, delta[2], 1.5f, delta[2]);
    MobySpringTurn(obj, yaw, &state->turn_velocity, PAL_ACCEL(DEG_PER_SEC(2)), PAL_ACCEL(DEG_PER_SEC(6)), 0.04188791f);
    return done == 2;
}

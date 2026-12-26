#include "common.h"
#include "units.h"
#include "pvars/notak_path_gunner.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"

/* The integer and FP argument banks keep their own order in the EE ABI. */
extern float MobySpringTurn(char *, float, char *, float, float, float);
/* Moves the actor toward its goal using the given side-to-side and forward limits, and turns it to face the yaw; returns 1 when both directions have slowed to a stop. */
int actor_move_local_axes(Moby *moby, char *unused, char *mat, char *inv,
                        float yaw, float blend, float posSpeed, float posAccel,
                        float negSpeed, float negAccel, float sideSpeed, float sideAccel,
                        float verticalBlend, float verticalLimit)
{
    float delta[4], vel[4];
    NotakPathGunnerVars *vars = moby->pvars;
    float accel = 0.0f, speed, value, dist, limit;
    float yAccel, ySpeed, yValue, yDist;
    int done = 0;
    FastVecSub((char *)delta, vars->goal, moby->position);
    transform_vector(delta, delta, inv);
    transform_vector(vel, vars->movement, inv);
    if (delta[0] > 0.0f) {
        speed = posSpeed * PER_SEC(1);
        accel = posAccel * PER_SEC_SQ(1);
    } else {
        speed = negSpeed * PER_SEC(1);
        accel = negAccel * PER_SEC_SQ(1);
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
    ySpeed = sideSpeed * PER_SEC(1);
    yAccel = sideAccel * PER_SEC_SQ(1);
    yDist = math_fabs(delta[1]);
    yValue = math_fabs(vel[1]);
    if (yDist < yValue * (yValue / yAccel)) {
        yValue -= yAccel;
        done++;
    } else {
        yValue += yAccel * math_ease_out_quad((ySpeed - yValue) / ySpeed);
    }
    if (delta[1] < 0.0f) delta[1] = -yValue;
    else delta[1] = yValue;
    vel[1] = vel[1] * blend + (delta[1] *= 1.0f - blend);
    matrix_mul_vec3(vars->movement, vel, mat);
    matrix_mul_vec3(delta, delta, mat);
    limit = verticalLimit * PER_SEC(1);
    if (delta[2] > limit) delta[2] = limit;
    else if (delta[2] < -limit) delta[2] = -limit;
    vars->movement[2] += (delta[2] - vars->movement[2]) * verticalBlend;
    delta[2] = 0;
    moby_move_and_collide(moby, vars->movement, 0, delta[2], 1.5f, delta[2]);
    MobySpringTurn(moby, yaw, &vars->turn_velocity, DEG_PER_SEC(2), DEG_PER_SEC(6), PER_SEC(DEG(120)));
    return done == 2;
}

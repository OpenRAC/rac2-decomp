#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"


#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void clamp_vector_length(void *,void *,float);
extern float math_ease_out_quad(float);
extern float math_turn_angle_toward_target(float,float,float,void *,float,float);

/* Moves the moby toward its target point, braking as it gets close, and turns it; returns 1 while braking (PAL: 50 Hz scaled). */
int moby_move_to_target_braking_pal(Moby *moby,float accel,float speed,float turn,float blend,float angle) {
    float old[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    DesertDuneMonsterVars *vars=moby->pvars;
    float distance, velocity, limit, timer;
    int braking=0;
    vec_copy(old, moby->position);
    speed *= PAL_SPEED(PER_SEC(1));
    accel *= PAL_ACCEL(PER_SEC_SQ(1));
    FastVecSub(dir,vars->wander_point,moby->position);
    distance=FastVecLength(dir);
    velocity=FastVecLength(vars->movement);
    if (distance < velocity*(velocity/accel)) {velocity-=accel; braking=1;}
    else velocity += accel*math_ease_out_quad((speed-velocity)/speed);
    vec_scale_to_length(dir,dir,velocity);
    FastVecScale(vars->movement,vars->movement,blend);
    FastVecScale(dir,dir,1.0f-blend);
    FastVecAdd(vars->movement,vars->movement,dir);
    FastVecAdd(vars->movement,vars->movement,vars->push);
    moby->position[2]+=2.0f;
    timer=IntToFloat(vars->burrow_frames);
    { float divisor=IntToFloat(100); timer *= 6.0f; limit=timer/divisor; }
    if(limit>6.0f)limit=6.0f;
    moby_move_and_collide(moby,vars->movement,0,0.0f,limit,0.0f);
    moby->position[2]-=2.0f;
    FastVecSub(vars->movement,vars->movement,vars->push);
    vars->speed_208=math_turn_angle_toward_target(vars->speed_208,turn,PAL_ACCEL(DEG_PER_SEC(2)),&vars->turn_velocity,PAL_ACCEL(DEG_PER_SEC(6)),0.04188791f);
    moby->rot[1]=math_turn_angle_toward_target(moby->rot[1],angle,PAL_SPEED(DEG_PER_SEC(2)),&vars->pitch_velocity,PAL_ACCEL(DEG_PER_SEC(6)),0.04188791f);
    FastVecScale(vars->push,vars->push,0.95f);
    FastVecSub(dir,moby->position,old);
    clamp_vector_length(dir,dir,PAL_SPEED(PER_SEC(8)));
    FastVecAdd(moby->position,old,dir);
    return braking;
}

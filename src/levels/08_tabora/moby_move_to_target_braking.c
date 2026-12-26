#include "common.h"
#include "units.h"
#include "pvars/desert_dune_monster.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"


extern void clamp_vector_length(void *,void *,float);
extern float math_ease_out_quad(float);
extern float math_turn_angle_toward_target(void *, float, float, float, float, float);
/* Moves the object toward its target point, speeding up and then slowing down to stop there.
   Returns 1 while it is braking. */
int moby_move_to_target_braking(Moby *moby,float accel,float speed,float turn,float blend,float angle) {
    float old[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    DesertDuneMonsterVars *vars=moby->pvars;
    float distance, velocity, limit, timer;
    int braking=0;
    vec_copy(old, moby->position);
    speed *= PER_SEC(1);
    accel *= PER_SEC_SQ(1);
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
    { float divisor=IntToFloat(120); timer *= 6.0f; limit=timer/divisor; }
    if(limit>6.0f)limit=6.0f;
    moby_move_and_collide(moby,vars->movement,0,0.0f,limit,0.0f);
    moby->position[2]-=2.0f;
    FastVecSub(vars->movement,vars->movement,vars->push);
    vars->speed_208=math_turn_angle_toward_target(&vars->turn_velocity, vars->speed_208, turn, DEG_PER_SEC(2), DEG_PER_SEC(6), PER_SEC(DEG(120)));
    moby->rot[1]=math_turn_angle_toward_target(&vars->pitch_velocity, moby->rot[1], angle, DEG_PER_SEC_SQ(100), DEG_PER_SEC(6), PER_SEC(DEG(120)));
    FastVecScale(vars->push,vars->push,0.95f);
    FastVecSub(dir,moby->position,old);
    clamp_vector_length(dir,dir,PER_SEC(8));
    FastVecAdd(moby->position,old,dir);
    return braking;
}

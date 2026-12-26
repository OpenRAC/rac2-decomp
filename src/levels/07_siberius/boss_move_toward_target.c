#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/moby.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_boss.h"

extern void flyer_steer(u8 *);
extern float math_approach_target_with_direction_mode(void *, f32, void *, f32, f32, f32, s32);
/* Level-07 copy of math_step_value_toward_target, which returns float (result unused here). */
extern f32 g_boss_rate_normal __attribute__((sda));
extern f32 g_boss_speed_normal __attribute__((sda));
extern f32 g_boss_rate_alt __attribute__((sda));
extern f32 g_boss_speed_alt __attribute__((sda));
extern f32 g_boss_angle_scale __attribute__((sda));
extern f32 g_boss_l07_turn_rate __attribute__((sda));
extern f32 g_boss_turn_speed __attribute__((sda));
extern f32 g_boss_bank_scale __attribute__((sda));
/* Moves the boss toward its target point, either riding its platform or facing the player, with limited speed. It also tilts the boss as it moves. */
void boss_move_toward_target(Moby *obj,f32 limit)
{
 f32 target[4],delta[4],move[4],accel[4];
 SiberiusBossVars *vars=obj->pvars;
 u8 *platform_root;
 f32 rate,speed,distance,step_length,angle,bank,turnRate,turnSpeed;
 f32 *yaw;
 flyer_steer(obj);
 if(!obj->behavior) {
  matrix_mul_vec3(target,vars->move_goal,vars->target->rot_rows);
  FastVecAdd(target,target,vars->target->position);
  platform_root=moby_get_ride((void *)vars->target);
  if(limit>=0.0f) {
   qcopy(delta,platform_root+0x10);
   vec_clamp_length(delta,limit);
   FastVecAdd(obj->position,obj->position,delta);
  } else FastVecAdd(obj->position,obj->position,platform_root+0x10);
  obj->rot[2]=FastAddRotations(vars->target->rot[2],3.1415927f);
 } else {
  qcopy(target,vars->move_goal);
  yaw=&obj->rot[2];
  angle=fast_arc_tan(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
  math_approach_target_with_direction_mode(yaw, angle, &vars->yaw_velocity, 0.0034906589426100254f, 0.0034906589426100254f, 0.20943955f, 0);
 }
 FastVecSub(delta,target,obj->position);
 rate=(obj->behavior?g_boss_rate_alt:g_boss_rate_normal)*0.00027777778f;
 speed=(obj->behavior?g_boss_speed_alt:g_boss_speed_normal)*(1.0f/60.0f);
 distance=FastVecLength(delta);
 step_length=square_root(distance*rate*0.5f);
 if(limit>=0.0f && limit<speed) speed=limit;
 if(speed<step_length) step_length=speed;
 if(step_length<distance) vec_scale_to_length(move,delta,step_length);
 else qcopy(move,delta);
 FastVecSub(accel,move,vars->up);
 vec_clamp_length(accel,rate);
 FastVecAdd(vars->up,vars->up,accel);
 FastVecAdd(obj->position,obj->position,vars->up);
 angle=FastVecDot(obj->rot_rows[1],vars->up)*g_boss_angle_scale;
 if(angle>1.5707965f) angle=1.5707965f;
 else if(angle< -1.5707965f) angle= -1.5707965f;
 turnRate=g_boss_l07_turn_rate;
 turnSpeed=g_boss_turn_speed;
 turnRate*=0.0000048481375f;
 turnSpeed*=0.000290888245f;
 math_step_value_toward_target(obj->rot,(f32 *)(&vars->rot_velocity),angle,turnRate,turnRate,turnSpeed);
 bank=obj->rot[0]*g_boss_bank_scale;
 if(obj->next_seq>=8) vars->joint1_turn.goal[0]=bank;
 else vars->joint1_turn.goal[1]=bank;
}

#include "common.h"
#include "structs/moby_blocks.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
/* boss_move_toward_target_pal, the PAL copy of boss_move_toward_target: the same C, where flyer_steer
   becomes flyer_steer_pal; 0.003490659f becomes 0.005026549f; 0.20943955f becomes
   0.25132746f; 0.00027777778f becomes 0.00040000002f; 1.0f / 60.0f becomes 0.020000001f;
   4.8481375e-6f becomes 6.981318e - 06f; 0.00029088825f becomes 0.0003490659f. */

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/siberius_boss.h"

extern void flyer_steer_pal(u8 *);
extern float math_approach_target_with_direction_mode(void *,void *,f32,f32,f32,f32,s32);
extern f32 g_boss_rate_normal __attribute__((sda));
extern f32 g_boss_speed_normal __attribute__((sda));
extern f32 g_boss_rate_alt __attribute__((sda));
extern f32 g_boss_speed_alt __attribute__((sda));
extern f32 g_boss_angle_scale __attribute__((sda));
extern f32 g_boss_turn_rate_l07 __attribute__((sda));
extern f32 g_boss_turn_speed __attribute__((sda));
extern f32 g_boss_bank_scale __attribute__((sda));
/* Moves the boss toward its target point, either riding its platform or facing the player, with limited speed. It also tilts the boss as it moves. */
void boss_move_toward_target_pal(Moby *obj,f32 limit)
{
 f32 target[4],delta[4],move[4],accel[4];
 SiberiusBossVars *vars=obj->pvars;
 MobyRide *platform_root;
 f32 rate,speed,distance,step_length,angle,bank,turnRate,turnSpeed;
 f32 *yaw;
 flyer_steer_pal(obj);
 if(!obj->behavior) {
  matrix_mul_vec3(target,vars->move_goal,vars->target->rot_rows);
  FastVecAdd(target,target,vars->target->position);
  platform_root=moby_get_ride(vars->target);
  if(limit>=0.0f) {
   qcopy(delta,platform_root->step);
   vec_clamp_length(delta,limit);
   FastVecAdd(obj->position,obj->position,delta);
  } else FastVecAdd(obj->position,obj->position,platform_root->step);
  obj->rot[2]=FastAddRotations(vars->target->rot[2],PI);
 } else {
  qcopy(target,vars->move_goal);
  yaw=&obj->rot[2];
  angle=fast_arc_tan(g_hero.motion.pos[0]-obj->position[0],g_hero.motion.pos[1]-obj->position[1]);
  math_approach_target_with_direction_mode(yaw,&vars->yaw_velocity,angle,PAL_ACCEL(DEG(0.2f)),PAL_ACCEL(DEG(0.2f)),PAL_SPEED(PER_SEC(DEG(720))),0);
 }
 FastVecSub(delta,target,obj->position);
 rate=(obj->behavior?g_boss_rate_alt:g_boss_rate_normal)*PAL_ACCEL(PER_SEC_SQ(1));
 speed=(obj->behavior?g_boss_speed_alt:g_boss_speed_normal)*(0.020000001f);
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
 if(angle>DEG(90)) angle=DEG(90);
 else if(angle< -DEG(90)) angle= -DEG(90);
 turnRate=g_boss_turn_rate_l07;
 turnSpeed=g_boss_turn_speed;
 turnRate*=PAL_ACCEL(DEG_PER_SEC_SQ(1));
 turnSpeed*=PAL_SPEED(DEG_PER_SEC(1));
 math_step_value_toward_target(obj->rot,(f32 *)(&vars->rot_velocity),angle,turnRate,turnRate,turnSpeed);
 bank=obj->rot[0]*g_boss_bank_scale;
 if(obj->next_seq>=8) vars->joint1_turn.goal[0]=bank;
 else vars->joint1_turn.goal[1]=bank;
}
